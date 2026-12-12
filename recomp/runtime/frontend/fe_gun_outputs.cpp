// Light-gun outputs (Controls > Light-gun outputs; settings gun_outputs, off by default): recoil, damage, ammo
// and life for each player, sent the way MAME sends its "network outputs", so that Hook of the Reaper (and other
// programs that read MAME's outputs) can fire a light gun's recoil or rumble.
//
// Based on the code contributed by jackiebrown098 (GitHub issue 4), extended to the third player and switched on
// and off by the menu setting.
//
// A TCP server on 127.0.0.1 port 8000 (this PC only), up to 8 programs at once. Each gets "mame_start = bbust2",
// "pause = 0/1" and every output's current value, then a line "NAME = value" whenever one changes, and
// "mame_stop = 1" when the setting is turned off or the game closes. The outputs (n = 1, 2, 3):
//   MSOP_Pn_Recoil  1 for 40 ms for each shot the player fires (at least 80 ms apart; a shot fired during the
//                   gap is sent after it, never a burst of old shots)
//   MSOP_Pn_Damage  1 for 100 ms when that player's life goes down
//   MSOP_Pn_Ammo    the player's bullets, 0 when not playing
//   MSOP_Pn_Life    the player's life (50 = full), 0 when not playing
// Nothing fires while paused (menu, background pause, moving the window) or in an online game, and no recoil or
// damage during the attract demo (the game playing itself; a mounted gun's trigger held then would kick with
// the demo's shots). Ammo and life are still sent then, for guns with a display.
//
// Game RAM (found by the contributor; player 3 at the same distance again, checked on an autoplay run with three
// players): life 0x19B74D + n*0x60, ammo 0x19B75F + n*0x60; a game is on when 0x1844F3 is not 0. A shot is
// either the first one of a trigger press (0x19B793 + n*0x60 goes from 0 to 1; the ammo does not change for it)
// or one of the shots while the trigger is held (one every 6 frames, the ammo goes down by one for a frame).
// 0x18457F is 1 while the attract demo plays and 0 in a real game (checked over attract runs, a one-player game
// and a three-player autoplay of 30,000 frames).
//
// Diagnostics: env BBUST2_GUN_OUTPUT_TRACE prints every change and the RAM values to stderr.
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include "fe_internal.h"
#include "settings.h"
#include "../hw.h"
#include "../input.h"
#include "../netplay.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

namespace {

constexpr int kPlayers = 3;
constexpr int kPort = 8000;

struct Output { const char* name; int value; };
Output g_out[kPlayers * 4] = {
    {"MSOP_P1_Recoil", 0}, {"MSOP_P1_Damage", 0}, {"MSOP_P1_Ammo", 0}, {"MSOP_P1_Life", 0},
    {"MSOP_P2_Recoil", 0}, {"MSOP_P2_Damage", 0}, {"MSOP_P2_Ammo", 0}, {"MSOP_P2_Life", 0},
    {"MSOP_P3_Recoil", 0}, {"MSOP_P3_Damage", 0}, {"MSOP_P3_Ammo", 0}, {"MSOP_P3_Life", 0},
};

struct Client { SOCKET socket; std::string pending; };
std::vector<Client> g_clients;
SOCKET g_listener = INVALID_SOCKET;
bool g_wsa;            // WSAStartup done
bool g_failed;         // could not open the port; tried again only when the setting is turned off and on
bool g_trace;
int g_pause = 0;

struct Player { bool active = false; int ammo = 0, life = 0, tap = 0; ULONGLONG recoil_end = 0, damage_end = 0, next_shot = 0; bool pending = false; };
Player g_players[kPlayers];
uint32_t g_last_frame;

std::string line(const char* name, int value) { return std::string(name) + " = " + std::to_string(value) + "\r"; }

void broadcast(const char* name, int value) {
    for (auto& c : g_clients) c.pending += line(name, value);
}

void set(int i, int value) {
    if (g_out[i].value == value) return;
    g_out[i].value = value;
    broadcast(g_out[i].name, value);
    if (g_trace) fprintf(stderr, "[gun-output] %s = %d\n", g_out[i].name, value);
}

// take new connections, send what is waiting, drop programs that have gone
void pump(bool accept_new) {
    if (accept_new)
        for (int n = 0; n < 8; n++) {
            SOCKET s = accept(g_listener, nullptr, nullptr);
            if (s == INVALID_SOCKET) break;
            u_long nonblocking = 1;
            int yes = 1;
            if (g_clients.size() >= 8 || ioctlsocket(s, FIONBIO, &nonblocking) == SOCKET_ERROR) { closesocket(s); continue; }
            setsockopt(s, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&yes), sizeof yes);
            Client c{s, "mame_start = bbust2\r"};
            c.pending += line("pause", g_pause);
            for (auto& o : g_out) c.pending += line(o.name, o.value);
            g_clients.push_back(std::move(c));
            fprintf(stderr, "[gun-output] a program connected\n");
        }
    for (auto it = g_clients.begin(); it != g_clients.end();) {
        bool dead = it->pending.size() > 65536;
        char buf[512];
        const int r = recv(it->socket, buf, sizeof buf, 0);   // (anything sent to us is ignored)
        if (r == 0 || (r == SOCKET_ERROR && WSAGetLastError() != WSAEWOULDBLOCK)) dead = true;
        if (!dead && !it->pending.empty()) {
            const int n = send(it->socket, it->pending.data(), (int)it->pending.size(), 0);
            if (n > 0) it->pending.erase(0, n);
            else if (n == 0 || WSAGetLastError() != WSAEWOULDBLOCK) dead = true;
        }
        if (dead) { closesocket(it->socket); it = g_clients.erase(it); }
        else ++it;
    }
}

void stop() {
    if (g_listener == INVALID_SOCKET) return;
    for (int i = 0; i < kPlayers * 4; i++) set(i, 0);
    broadcast("mame_stop", 1);
    for (int i = 0; i < 10; i++) {
        pump(false);
        bool waiting = false;
        for (auto& c : g_clients) waiting |= !c.pending.empty();
        if (!waiting) break;
        Sleep(5);
    }
    for (auto& c : g_clients) { shutdown(c.socket, SD_SEND); closesocket(c.socket); }
    g_clients.clear();
    closesocket(g_listener);
    g_listener = INVALID_SOCKET;
    for (auto& p : g_players) p = Player{};
    fprintf(stderr, "[gun-output] stopped\n");
}

void at_exit() {
    stop();
    if (g_wsa) WSACleanup();
}

void start() {
    g_trace = getenv("BBUST2_GUN_OUTPUT_TRACE") != nullptr;
    if (!g_wsa) {
        WSADATA data{};
        if (WSAStartup(MAKEWORD(2, 2), &data)) { g_failed = true; return; }
        g_wsa = true;
        atexit(at_exit);
    }
    g_listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(kPort);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    u_long nonblocking = 1;
    if (g_listener == INVALID_SOCKET || bind(g_listener, reinterpret_cast<sockaddr*>(&addr), sizeof addr) == SOCKET_ERROR ||
        listen(g_listener, 8) == SOCKET_ERROR || ioctlsocket(g_listener, FIONBIO, &nonblocking) == SOCKET_ERROR) {
        fprintf(stderr, "[gun-output] could not open port %d (error %d; is another program using it?)\n", kPort, WSAGetLastError());
        if (g_listener != INVALID_SOCKET) closesocket(g_listener);
        g_listener = INVALID_SOCKET;
        g_failed = true;
        return;
    }
    fprintf(stderr, "[gun-output] listening on 127.0.0.1:%d\n", kPort);
}

}   // namespace

void mounted_feedback_frame(const bool shot[3], const int ammo[3], bool allowed);   // fe_mounted.cpp

// Every displayed frame. The shots and ammo are worked out whether or not the setting is on: mounted Global VR
// guns get their recoil and ammo display from them directly (fe_mounted.cpp).
void gun_outputs_frame(bool paused) {
    bool net = g_settings.gun_outputs != 0;
    if (!net) { stop(); g_failed = false; }
    else if (g_listener == INVALID_SOCKET && !g_failed) start();
    net = net && g_listener != INVALID_SOCKET;
    if (net) pump(true);
    bool shot[kPlayers] = {};
    static int display[kPlayers];

    const uint32_t frame = hw_frame_number();
    const ULONGLONG now = GetTickCount64();
    const bool blocked = paused || netplay_active();
    if (g_pause != (int)blocked) { g_pause = blocked; broadcast("pause", g_pause); }
    const bool fresh = frame != g_last_frame;
    const bool went_back = frame < g_last_frame;     // a save state loaded, or the machine reset
    g_last_frame = frame;
    const bool playing = frame >= 480 && !blocked && hw_ram_byte(0x1844F3) > 0;
    const bool demo = playing && hw_ram_byte(0x18457F) != 0;
    const InputFrame& in = input_current();
    // each player's trigger (active low): P1 and P2 on the first port, P3 on the second
    const bool trigger[kPlayers] = {!(in.port[0] & 0x01), !(in.port[0] & 0x10), !(in.port[1] & 0x01)};

    for (int i = 0; i < kPlayers; i++) {
        Player& p = g_players[i];
        const int o = i * 4;
        const int ammo = hw_ram_byte(0x19B75F + i * 0x60);
        const int life = hw_ram_byte(0x19B74D + i * 0x60);
        const int tap = hw_ram_byte(0x19B793 + i * 0x60);
        const bool active = playing && life > 0;
        if (g_trace && fresh && (p.ammo != ammo || p.life != life || p.active != active))
            fprintf(stderr, "[gun-ram] frame %u P%d active %d demo %d ammo %d life %d trigger %d\n", frame, i + 1, (int)active, (int)demo, ammo, life, (int)trigger[i]);
        if (blocked || !playing || went_back || !active || demo) {
            p.recoil_end = 0;
            p.next_shot = 0;
            p.pending = false;
            if (blocked || !playing || went_back || demo) p.damage_end = 0;
        }
        if (fresh && playing && !demo && !went_back && p.active) {
            if (life < p.life) p.damage_end = now + 100;
            if (active && trigger[i] && (ammo < p.ammo || (tap && !p.tap))) p.pending = true;   // (missed shots make one, not a burst)
        }
        if (!trigger[i]) p.pending = false;
        if (active && !demo && trigger[i] && !went_back && p.pending && now >= p.next_shot && now >= p.recoil_end && !g_out[o].value) {
            p.recoil_end = now + 40;
            p.next_shot = now + 80;   // (held, the game fires every 6 frames, 100 ms; the PC clock ticks in ~16 ms)
            p.pending = false;
            shot[i] = true;
        }
        // a gun's two-digit display: the bullets (16 bits, at most 99), 00 when not playing or with unlimited
        // ammo (as the mounted-gun build of issue 7 reads it); unchanged while paused
        if (!blocked) {
            const bool unlimited = (hw_ram_byte(0x19B640) & 0x10) || hw_ram_byte(0x19B796 + i * 0x60) || hw_ram_byte(0x19B797 + i * 0x60);
            const int full = hw_ram_byte(0x19B75E + i * 0x60) << 8 | ammo;
            display[i] = active && !unlimited ? (full > 99 ? 99 : full) : 0;
        }
        set(o, now < p.recoil_end);
        set(o + 1, now < p.damage_end);
        set(o + 2, active ? ammo : 0);
        set(o + 3, active ? life : 0);
        p.active = active;
        p.ammo = ammo;
        p.life = life;
        p.tap = tap;
    }
    if (net) pump(false);
    mounted_feedback_frame(shot, display, !netplay_active());
}
