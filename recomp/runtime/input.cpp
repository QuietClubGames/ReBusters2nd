// Player controls: the host's keyboard and controllers (read and mapped by the front end, see
// frontend/fe_input.cpp and controls.ini) or an input script, combined into the active-low port bytes the
// I/O board firmware reads.
#include "input.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>
#include "hw.h"
#include "savestate.h"
#include "netplay.h"
#include "frontend/frontend.h"

namespace {

InputFrame g_frame = {{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}, {0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xFF, 0xFF}};

// Where each player aims, 0..1 across / down the arcade picture. Moved by the mouse (absolute) or by the
// direction controls (keys, d-pad, stick: relative, AIM_SPEED of the screen per second at full tilt).
struct Aim { float x = 0.5f, y = 0.5f; };
Aim g_aim[GUN_PLAYERS];
constexpr float AIM_SPEED = 1.1f;
// Sticks (fe_read_sticks): the speed grows with the square of the tilt, so small pushes make fine corrections, up
// to STICK_SPEED screens per second; held at full tilt it builds to STICK_BOOST times that over STICK_RAMP s.
// Keys and the d-pad start at KEY_START of AIM_SPEED for a precise tap and reach KEY_TOP of it over KEY_RAMP s.
constexpr float STICK_SPEED = 1.25f, STICK_BOOST = 1.5f, STICK_RAMP = 0.5f;
constexpr float KEY_START = 0.6f, KEY_TOP = 1.25f, KEY_RAMP = 0.4f;
float g_hold_keys[GUN_PLAYERS], g_hold_stick[GUN_PLAYERS];   // seconds held (not saved: only feel)

// One frame of moving a sight: kdx / kdy the direction controls (-1, 0, 1), sx / sy a stick (-1..1).
void step_aim(Aim& a, float kdx, float kdy, float sx, float sy, float& hold_keys, float& hold_stick, float stick_pct) {
    const float dt = 1.0f / 59.43f;
    if (kdx != 0 || kdy != 0) {
        float k = hold_keys / KEY_RAMP;
        if (k > 1) k = 1;
        const float sp = AIM_SPEED * (KEY_START + (KEY_TOP - KEY_START) * k) * dt;
        a.x += kdx * sp;
        a.y += kdy * sp;
        hold_keys += dt;
    } else {
        hold_keys = 0;
    }
    const float m = sqrtf(sx * sx + sy * sy);
    if (m > 0) {
        if (m > 0.95f) hold_stick += dt; else hold_stick = 0;
        float k = hold_stick / STICK_RAMP;
        if (k > 1) k = 1;
        const float sp = STICK_SPEED * stick_pct * m * m * (1.0f + (STICK_BOOST - 1.0f) * k) * dt;
        a.x += sx / m * sp;
        a.y += sy / m * sp;
    } else {
        hold_stick = 0;
    }
    if (a.x < 0) a.x = 0;
    if (a.x > 1) a.x = 1;
    if (a.y < 0) a.y = 0;
    if (a.y > 1) a.y = 1;
}

// Aim (0..1 on screen) -> the gun's ADC value. Measured with the game's own sight (sprite #128, NOTES.md
// "Gun aim"): each ADC step moves it 2 pixels, both axes reversed; the sight's centre is at
//   x = 256 + (128 - adc_x) * 2,   y = 192 + (128 - adc_y) * 2     on the 512x448 picture.
// So the guns reach the whole width (adc 255..0 = x 2..512) and, vertically, adc 224..0 covers the
// screen (the cabinet's guns could point a little above it). These are the game's settings with a fresh
// save memory; the Test menu's gun adjustment, if any, would change them.
uint8_t aim_to_adc(int axis, float v) {
    const float px = axis == 0 ? v * 512.0f : v * 448.0f;
    float adc = axis == 0 ? 128.0f - (px - 256.0f) * 0.5f : 128.0f - (px - 192.0f) * 0.5f;
    if (adc < 0) adc = 0;
    if (adc > 255) adc = 255;
    return (uint8_t)(adc + 0.5f);
}

// Per player (the front end's names, kept from the fighting games): the direction controls move the aim,
// B1 = trigger, B2 = pump, B3 = bomb (B4 unused).
enum Btn { UP, DOWN, LEFT, RIGHT, B1, B2, B3, B4, START, COIN, NUM_BTN };


// Coins are pulses on real cabinets (MAME PORT_IMPULSE): report a press for a few frames
// on the key-down edge only, so holding the key doesn't insert many coins.
struct CoinPulse { bool was_down = false; int frames_left = 0; };
CoinPulse g_coin[GUN_PLAYERS];
bool coin_pulse(CoinPulse& c, bool down) {
    if (down && !c.was_down) c.frames_left = 3;
    c.was_down = down;
    if (c.frames_left > 0) { c.frames_left--; return true; }
    return false;
}

// ---- scripted input (for automated tests) ----
// "--input-script 600=coin1;610=;700=p1start;710=;900=p1right,p1b1"
// From each frame number on, exactly the listed controls are held (empty = nothing).
struct ScriptStep { uint32_t frame; std::vector<std::string> held; };
std::vector<ScriptStep> g_script;
bool g_use_script = false;

bool script_held(const char* name) {
    const uint32_t f = hw_frame_number();
    const ScriptStep* cur = nullptr;
    for (auto& s : g_script) if (s.frame <= f) cur = &s;
    if (!cur) return false;
    for (auto& h : cur->held) if (h == name) return true;
    return false;
}

// "p1x:NN" / "p1y:NN" in a script step: that gun's raw ADC value (decimal) from that frame on.
// Returns -1 if the current step doesn't set it.
int script_value(const char* name) {
    const uint32_t f = hw_frame_number();
    const ScriptStep* cur = nullptr;
    for (auto& s : g_script) if (s.frame <= f) cur = &s;
    if (!cur) return -1;
    const size_t n = strlen(name);
    for (auto& h : cur->held)
        if (h.size() > n + 1 && h.compare(0, n, name) == 0 && h[n] == ':') return atoi(h.c_str() + n + 1);
    return -1;
}

} // namespace

void input_set_script(const char* script) {
    g_use_script = true;
    std::string s = script;
    if (!s.empty() && s[0] == '@') {   // "@file": read the script from a file (long scripts)
        FILE* f = fopen(s.c_str() + 1, "rb");
        if (!f) { fprintf(stderr, "[input] can't read script file %s\n", s.c_str() + 1); s.clear(); }
        else {
            s.clear();
            char buf[4096];
            size_t n;
            while ((n = fread(buf, 1, sizeof(buf), f)) > 0) s.append(buf, n);
            fclose(f);
            while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        }
    }
    size_t pos = 0;
    while (pos <= s.size()) {
        size_t end = s.find(';', pos);
        if (end == std::string::npos) end = s.size();
        std::string step = s.substr(pos, end - pos);
        size_t eq = step.find('=');
        if (eq != std::string::npos) {
            ScriptStep st{(uint32_t)atoi(step.substr(0, eq).c_str()), {}};
            std::string names = step.substr(eq + 1);
            size_t p = 0;
            while (p < names.size()) {
                size_t c = names.find(',', p);
                if (c == std::string::npos) c = names.size();
                if (c > p) st.held.push_back(names.substr(p, c - p));
                p = c + 1;
            }
            g_script.push_back(st);
        }
        pos = end + 1;
    }
    fprintf(stderr, "[input] using an input script with %zu steps (host input ignored)\n", g_script.size());
}

// Online play: this player's own controls and aim, whichever side of the game they end up on: the Player 1
// keys, the first controller, the mouse (or the script's p1 names and p1px / p1py). Read once per frame, for
// the frame the input delay puts it on; the aim here is this PC's own and is not part of the saved state.
Aim g_local_aim;
float g_local_hold_keys, g_local_hold_stick;

uint32_t input_read_local(void) {
    bool hp[GUN_PLAYERS][NUM_BTN] = {}, hs = false, ht = false;
    fe_read_host(hp, &hs, &ht);
    uint32_t bits = 0;
    uint32_t ax, ay;
    if (g_use_script) {
        const char* names[NUM_BTN] = {"p1up", "p1down", "p1left", "p1right", "p1b1", "p1b2", "p1b3", "p1b4", "p1start", "p1coin"};
        for (int i = 0; i < NUM_BTN; i++) if (script_held(names[i])) bits |= 1u << i;
        if (script_held("coin1")) bits |= 1u << COIN;
        const int px = script_value("p1px"), py = script_value("p1py");
        if (px >= 0) g_local_aim.x = (float)px / 512.0f;
        if (py >= 0) g_local_aim.y = (float)py / 448.0f;
        ax = aim_to_adc(0, g_local_aim.x);
        ay = aim_to_adc(1, g_local_aim.y);
    } else {
        bool b[NUM_BTN];
        for (int i = 0; i < NUM_BTN; i++) b[i] = hp[0][i];
        FeGun g[GUN_PLAYERS];
        fe_read_guns(g);                     // the mouse: player 1's gun on this PC
        if (g[0].active) {
            if (g[0].has_pos) { g_local_aim.x = g[0].x; g_local_aim.y = g[0].y; }
            g_local_aim.x += g[0].dx;
            g_local_aim.y += g[0].dy;
            b[B1] |= g[0].btn[0]; b[B2] |= g[0].btn[1]; b[B3] |= g[0].btn[2];
            b[COIN] |= g[0].coin; b[START] |= g[0].start;
        }
        float st[GUN_PLAYERS][2] = {};
        fe_read_sticks(st);
        const float kdx = (b[RIGHT] ? 1.0f : 0.0f) - (b[LEFT] ? 1.0f : 0.0f);
        const float kdy = (b[DOWN] ? 1.0f : 0.0f) - (b[UP] ? 1.0f : 0.0f);
        step_aim(g_local_aim, kdx, kdy, st[0][0], st[0][1], g_local_hold_keys, g_local_hold_stick,
                 (float)fe_stick_speed() / 100.0f);
        for (int i = 0; i < NUM_BTN; i++) if (b[i]) bits |= 1u << i;
        ax = aim_to_adc(0, g_local_aim.x);
        ay = aim_to_adc(1, g_local_aim.y);
    }
    return bits | (ax ^ 0x80u) << 10 | (ay ^ 0x70u) << 18;     // 0 = the centre (netplay.h)
}

void input_sample_frame(void) {
    bool p[GUN_PLAYERS][NUM_BTN] = {};
    bool service = false, test = false;
    uint32_t net[2] = {};
    if (netplay_active()) {
        // The two players' controls and aim for this frame, as agreed with the other copy of the game
        // (netplay.cpp read this player's own a few frames ago). No Service or Test button online; player 3's
        // gun is not used.
        netplay_frame_inputs(net);
        for (int pl = 0; pl < 2; pl++)
            for (int i = 0; i < NUM_BTN; i++) p[pl][i] = (net[pl] >> i) & 1;
    } else if (g_use_script) {
        const char* names[NUM_BTN] = {"up", "down", "left", "right", "b1", "b2", "b3", "b4", "start", "coin"};
        for (int pl = 0; pl < GUN_PLAYERS; pl++)
            for (int i = 0; i < NUM_BTN; i++) {
                char n[16];
                snprintf(n, sizeof(n), "p%d%s", pl + 1, names[i]);
                p[pl][i] = script_held(n);
            }
        if (script_held("coin1")) p[0][COIN] = true;
        if (script_held("coin2")) p[1][COIN] = true;
        if (script_held("coin3")) p[2][COIN] = true;
        service = script_held("service");
        test = script_held("test");
    }
    if (netplay_active()) {
    } else if (!g_use_script) {
        fe_read_host(p, &service, &test);
    } else {
        bool hp[GUN_PLAYERS][NUM_BTN] = {}, hs = false, ht = false;
        fe_read_host(hp, &hs, &ht);          // host controls are ignored, but the menu's Test-button pulse isn't
        test |= ht;
    }
    // The mice (fe_mice.cpp): with "one player", the Windows pointer is player 1's gun; with "one per player",
    // each mouse that has been clicked is a player's gun. A pointer or a light gun sets the aim where it points
    // (whenever it moves or a button is pressed, so keys and sticks can still steer while it is left alone); a
    // mouse of its own moves the aim. Buttons: trigger, pump, bomb, and side buttons coin and Start.
    if (!netplay_active() && !g_use_script) {
        FeGun g[GUN_PLAYERS];
        fe_read_guns(g);
        for (int pl = 0; pl < GUN_PLAYERS; pl++) {
            if (!g[pl].active) continue;
            if (g[pl].has_pos) { g_aim[pl].x = g[pl].x; g_aim[pl].y = g[pl].y; }
            g_aim[pl].x += g[pl].dx;
            g_aim[pl].y += g[pl].dy;
            p[pl][B1] |= g[pl].btn[0];
            p[pl][B2] |= g[pl].btn[1];
            p[pl][B3] |= g[pl].btn[2];
            p[pl][COIN] |= g[pl].coin;
            p[pl][START] |= g[pl].start;
        }
    }
    // The aim: opposite directions cancel; the rest move the sight (one frame = 1/59.43 s). Online, the aim
    // comes with the controls.
    float sticks[GUN_PLAYERS][2] = {};
    if (!netplay_active() && !g_use_script) fe_read_sticks(sticks);
    const float stick_pct = (float)fe_stick_speed() / 100.0f;
    if (!netplay_active())
        for (int pl = 0; pl < GUN_PLAYERS; pl++) {
            const float dx = (p[pl][RIGHT] ? 1.0f : 0.0f) - (p[pl][LEFT] ? 1.0f : 0.0f);
            const float dy = (p[pl][DOWN] ? 1.0f : 0.0f) - (p[pl][UP] ? 1.0f : 0.0f);
            step_aim(g_aim[pl], dx, dy, sticks[pl][0], sticks[pl][1], g_hold_keys[pl], g_hold_stick[pl], stick_pct);
        }
    const bool coin1 = coin_pulse(g_coin[0], p[0][COIN]);
    const bool coin2 = coin_pulse(g_coin[1], p[1][COIN]);
    const bool coin3 = coin_pulse(g_coin[2], p[2][COIN]);

    auto bits = [](std::initializer_list<std::pair<bool, uint8_t>> l) {
        uint8_t v = 0xFF;
        for (auto& [on, m] : l) if (on) v &= (uint8_t)~m;
        return v;
    };
    InputFrame f;
    f.port[0] = bits({{p[0][B1], 0x01}, {p[0][B2], 0x02}, {p[0][B3], 0x04},
                      {p[1][B1], 0x10}, {p[1][B2], 0x20}, {p[1][B3], 0x40}});
    f.port[1] = bits({{p[2][B1], 0x01}, {p[2][B2], 0x02}, {p[2][B3], 0x04},
                      {p[0][START], 0x10}, {p[1][START], 0x20}, {p[2][START], 0x40}});
    f.port[2] = bits({{coin1, 0x01}, {coin2, 0x02}, {coin3, 0x04}, {service, 0x10}, {test, 0x80}});
    f.port[3] = f.port[4] = f.port[5] = f.port[6] = f.port[7] = 0xFF;
    if (g_use_script) {
        // "in3:HH" (tests): the I/O board's fourth input byte, which the gun cabinet leaves unwired, held at
        // HH (active low, as read). The developers' menu (NOTES.md) moves with bits 0 / 1 and chooses with bit 4.
        const int v = script_value("in3");
        if (v >= 0) f.port[3] = (uint8_t)v;
    }
    for (int pl = 0; pl < GUN_PLAYERS; pl++) {
        f.analog[pl * 2] = aim_to_adc(0, g_aim[pl].x);
        f.analog[pl * 2 + 1] = aim_to_adc(1, g_aim[pl].y);
    }
    if (netplay_active()) {
        for (int pl = 0; pl < 2; pl++) {
            f.analog[pl * 2] = (uint8_t)(net[pl] >> 10) ^ 0x80;
            f.analog[pl * 2 + 1] = (uint8_t)(net[pl] >> 18) ^ 0x70;
            g_aim[pl].x = (256.0f - ((float)f.analog[pl * 2] - 128.0f) * 2.0f) / 512.0f;     // for input_aim
            g_aim[pl].y = (192.0f - ((float)f.analog[pl * 2 + 1] - 128.0f) * 2.0f) / 448.0f;
        }
    }
    f.analog[6] = f.analog[7] = 0xFF;
    if (g_use_script && !netplay_active()) {
        // "p1px:X" / "p1py:Y": aim at that pixel of the 512x448 picture, through the same conversion as the mouse.
        const char* pix[6] = {"p1px", "p1py", "p2px", "p2py", "p3px", "p3py"};
        for (int i = 0; i < 6; i++) {
            const int v = script_value(pix[i]);
            if (v >= 0) f.analog[i] = aim_to_adc(i & 1, (float)v / ((i & 1) ? 448.0f : 512.0f));
        }
        const char* names[6] = {"p1x", "p1y", "p2x", "p2y", "p3x", "p3y"};
        for (int i = 0; i < 6; i++) {
            const int v = script_value(names[i]);
            if (v >= 0) f.analog[i] = (uint8_t)v;
        }
    }
    g_frame = f;
}

const InputFrame& input_current(void) { return g_frame; }

void input_aim(int player, float* x, float* y) {
    if (player < 0 || player >= GUN_PLAYERS) { *x = *y = 0.5f; return; }
    *x = g_aim[player].x;
    *y = g_aim[player].y;
}

void input_print_help(void) {
    fprintf(stderr,
        "[input] Player 1: mouse (left fire, right pump, middle bomb) or arrows + Z X C, start 1, coin 5\n"
        "[input] Player 2: R F D G + A S Q, start 2, coin 6 | Player 3: I K J L + U O P, start 3, coin 7\n"
        "[input] Service 9, Test F2, Tab / Esc menu | Mice: menu Controls > Mice (one per player for 2-3 guns)\n"
        "[input] Gamepads: stick or d-pad aims; buttons as set in the menu's Controls page or controls.ini\n");
}

// Save state (savestate.h): the control latches the I/O board reads, and coins still being counted.
void input_state(StateIO& io) {
    io.pod(g_frame);
    io.pod(g_coin);
    io.pod(g_aim);
}
