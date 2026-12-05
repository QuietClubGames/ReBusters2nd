// L7A1045 L6028 DSP-A. Port of MAME src/devices/sound/l7a1045_l6028_dsp_a.cpp
// (BSD-3-Clause, copyright-holders R. Belmont, O. Galibert). See the MAME file for the
// register documentation; names here match it.
#include "l7a1045.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" uint32_t hw_frame_number(void);

namespace {

constexpr int L6028_Start = 0, L6028_End = 1, L6028_Loop_Start = 2, L6028_Volume_Env = 3,
              L6028_Volume_Env_Target = 4, L6028_Filter_Env = 5, L6028_Filter_Env_Target = 6,
              L6028_Mixer_Params = 7;
constexpr int CONTROL_DMA_START = 6, CONTROL_KEY_ON = 8;

// Windowed sinc interpolator coefficients (MAME: textbook values, 8 taps, 4096 phases).
const std::array<std::array<int32_t, 8>, 0x1000>& coefficients() {
    static const auto table = [] {
        std::array<std::array<int32_t, 8>, 0x1000> result{};
        const double pi = 3.14159265358979323846;
        result[0][3] = 1 << 30;
        for (int phase = 1; phase <= 0x800; phase++) {
            std::array<double, 8> weights;
            double total = 0;
            for (int tap = 0; tap < 8; tap++) {
                const double x = pi * (double(phase) / 0x1000 - (tap - 3));
                weights[tap] = (std::sin(x) / x) * (1.0 + std::cos(x / 4.0)) / 2.0;
                total += weights[tap];
            }
            int32_t residual = 1 << 30;
            for (int tap = 0; tap < 8; tap++) {
                result[phase][tap] = (phase == 0x800 && tap >= 4) ? result[phase][7 - tap]
                                                                  : int32_t(std::lround(weights[tap] * (1 << 30) / total));
                residual -= result[phase][tap];
            }
            if (phase == 0x800) { result[phase][3] += residual / 2; result[phase][4] += residual / 2; }
            else {
                result[phase][3] += residual;
                for (int tap = 0; tap < 8; tap++) result[0x1000 - phase][7 - tap] = result[phase][tap];
            }
        }
        return result;
    }();
    return table;
}

} // namespace

void L7A1045::init(std::vector<uint8_t> sample_rom) {
    m_rom = std::move(sample_rom);
    m_ram.assign(0x20000, 0);
    coefficients();
    reset();
}

void L7A1045::reset() {
    m_key = 0;
    for (auto& v : m_voice) v.history_count = 0;
}

// MAME dsp_ram_map: 128 KB of RAM at 0, everything above reads as 0 (spurious reads).
uint16_t L7A1045::ram_word(uint32_t a) const {
    a &= 0x1ffffff;
    if (a + 1 >= m_ram.size()) return 0;
    return (uint16_t)(m_ram[a] | m_ram[a + 1] << 8);
}
void L7A1045::ram_write_word(uint32_t a, uint16_t v) {
    a &= 0x1ffffff;
    if (a + 1 >= m_ram.size()) return;
    m_ram[a] = (uint8_t)v; m_ram[a + 1] = (uint8_t)(v >> 8);
}

void L7A1045::advance_history(Voice& voice, uint32_t address, uint32_t count) {
    if (count >= 3) {
        for (int i = 0; i < 3; i++) voice.sample_history[i] = address + count - 1 - i;
        voice.history_count = 3;
    } else {
        for (uint32_t i = 0; i < count; i++) {
            voice.sample_history[2] = voice.sample_history[1];
            voice.sample_history[1] = voice.sample_history[0];
            voice.sample_history[0] = address + i;
            voice.history_count = (uint8_t)std::min<int>(voice.history_count + 1, 3);
        }
    }
}

int32_t L7A1045::read_sample(uint8_t sample_type, uint32_t address) const {
    if (sample_type == 0) return int16_t(ram_word(address << 1));   // 16-bit linear RAM
    const uint8_t data = rom_byte(address & 0x1ffffff);              // 12-bit non-linear ROM in 8 bits
    const int32_t mantissa = (data >> 2) - ((data & 0x80) ? 0x40 : 0);
    return mantissa * (1 << (4 + 2 * (~data & 3)));
}

int32_t L7A1045::interpolated_sample(const Voice& voice, uint32_t address, uint32_t frac) const {
    if (voice.sample_type > 1) return 0;
    const int32_t sample = read_sample(voice.sample_type, address);
    if (!frac) return sample;
    const uint32_t loop_length = voice.loop_start;
    const bool valid_loop = (voice.end > voice.start) && loop_length && (loop_length <= voice.end - voice.start);
    if (address < voice.start || address >= voice.end || (!valid_loop && (voice.end - address <= 4))) return sample;

    const auto& c = coefficients()[frac];
    int64_t result = int64_t(sample) * c[3];
    for (int i = 0; i < voice.history_count; i++)
        result += int64_t(read_sample(voice.sample_type, voice.sample_history[i])) * c[2 - i];
    for (int i = 4; i < 8; i++) {
        if (++address == voice.end) address = voice.end - loop_length;
        result += int64_t(read_sample(voice.sample_type, address)) * c[i];
    }
    return (result < 0) ? (int32_t)-((-result + (int64_t(1) << 29)) >> 30) : (int32_t)((result + (int64_t(1) << 29)) >> 30);
}

// The chip's eight individual outputs (MAME: send destination 0-7 -> output channel_remap[dest]). On the
// Beast Busters 2 cabinet three of them are the speakers inside the guns (MAME hng64_audio_bbust2): OUT2 gun 1,
// OUT7 gun 2, OUT6 gun 3. The reload click, the continue countdown and other per-player sounds go only there.
// A PC has one pair of speakers, so they are mixed into it, panned by player (left, middle, right).
// The other outputs (unused by this game) are left out as before.
static constexpr int k_channel_remap[8] = {3, 1, 7, 5, 2, 0, 6, 4};
struct OutMix { int16_t l, r; };       // gain out of 256 into the stereo pair
static constexpr OutMix k_out_mix[8] = {
    {0, 0}, {0, 0}, {230, 90}, {0, 0}, {0, 0}, {0, 0}, {90, 230}, {170, 170},
};
// How loud the gun speakers are in the PC mix, out of 256: Sound > Gun speaker, a slider (settings.gun_speaker 0-100,
// on the menus' curve: 50% is 64, the old "Quiet"; 100% is 256, the old "Full"; set by fe_menu_host.cpp). On the cabinet they are small speakers in the gun handles, heard
// only close up: they play a loud looping buzz for as long as the trigger is held (sample 0x21AA4F), which at
// full level is about as loud as the whole main mix, so the default is Quiet. Env BBUST2_GUNSPK=0..256 overrides.
int g_gun_speaker_gain = getenv("BBUST2_GUNSPK") ? atoi(getenv("BBUST2_GUNSPK")) : 64;
// Music and Effects (Sound page): the board plays both on the same 32 voices, given out as they come free, so a
// voice is told apart by the sample it plays. Every sample a song plays (each song alone, BBUST2_SND_INJECT with
// BBUST2_SND_NOGAME, sample starts from BBUST2_LOGKEY) is in k_music_samples; anything else is an effect. Some
// songs play battle noises themselves (stage 1's gunfire bursts): those count as music, as they are part of
// the song. Out of 256; with both at 256 the output is exactly as before. NOTES.md, "Music and Effects volume".
#include "l7a_music_samples.h"
int g_music_gain = 256, g_effects_gain = 256;
static bool is_music_sample(uint32_t start) {
    return std::binary_search(std::begin(k_music_samples), std::end(k_music_samples), start);
}
uint64_t g_l7a_send_samples[8];         // diagnostics: samples sent to each individual output
// Diagnostics (env BBUST2_LOGSTEAL): at each key-on, what the voice was still playing (cut off?): its sample, age,
// peak and last level (filtered output x envelope >> 16, while keyed on), envelope and target.
static struct { uint32_t start, keyon_sample; int32_t peak, last; bool ended; uint16_t env, target, step; } g_shadow[32];
static uint64_t g_out_samples;
uint64_t g_l7a_keyons[32];              // diagnostics: key-ons per voice (which voices the music uses)

// A voice that isn't keyed on: its address, volume envelope and filter envelope move on as when playing (the same
// rules as generate), with no sound.
void L7A1045::run_silent(Voice& v, int count) {
    uint32_t pos = v.pos, frac = v.frac;
    for (int j = 0; j < count; j++) {
        pos += frac >> 12;
        frac = (frac & 0xfff) + v.step;
        if (v.end > v.start && v.start + pos >= v.end) pos = (v.end - v.start) - v.loop_start;
        v.env_pos += v.env_step;
        const int steps = (int)(v.env_pos / 0x100);
        if (steps > 0) {
            if (v.env_volume < v.env_target) v.env_volume += (uint16_t)std::min(steps, v.env_target - v.env_volume);
            else if (v.env_volume > v.env_target) v.env_volume -= (uint16_t)std::min(steps, v.env_volume - v.env_target);
        }
        v.env_pos &= 0xff;
        v.flt_pos += v.flt_step;
        const int flt_steps = (int)(v.flt_pos / 0x100);
        if (flt_steps > 0) {
            if (v.flt_freq < v.flt_target) v.flt_freq += (uint16_t)std::min(flt_steps, v.flt_target - v.flt_freq);
            else if (v.flt_freq > v.flt_target) v.flt_freq -= (uint16_t)std::min(flt_steps, v.flt_freq - v.flt_target);
        }
        v.flt_pos &= 0xff;
    }
    v.pos = pos;
    v.frac = frac;
    v.history_count = 0;
}

void L7A1045::generate(int32_t* out, int count) {
    for (int j = 0; j < count * 2; j++) out[j] = 0;
    // Diagnostics (env BBUST2_SENDS=file): what the voices send to the delay ("echo") unit (destination 0xF),
    // one channel per value of the destination's upper nibble, float32, 16 channels, at the output rate.
    static FILE* sends_file = [] { const char* e = getenv("BBUST2_SENDS"); return e ? fopen(e, "wb") : (FILE*)nullptr; }();
    static float sends[4096][16];
    if (sends_file) memset(sends, 0, sizeof(float) * 16 * (size_t)count);
    // Diagnostics (env BBUST2_VOICE_MASK=hex): only those voices are heard (the others still run), to listen
    // to the music without the effects or the other way round.
    static const uint32_t heard = [] { const char* e = getenv("BBUST2_VOICE_MASK"); return e ? (uint32_t)strtoul(e, nullptr, 16) : 0xFFFFFFFFu; }();
    for (int i = 0; i < NUM_VOICES; i++) {
        if (!(m_key & (1u << i))) {
            // A voice that isn't keyed on is silent, but its sample address keeps running (GitHub issue 1, 2026-12-05).
            // The sound program frees a voice only when the address it reads back has passed the sample's end
            // (driver code at 0x9FE7). For a hit it sets up two or three voices and keys on only the last; the
            // others are silenced by clearing their volume (atomic_w) and must still run out, or they are never
            // freed: frozen, up to nine of the 31 voices stayed taken for good, and the program cut off sounds that
            // were still playing to make room (ten times as many cut-offs over 12,000 frames of autoplay).
            static const bool frozen = getenv("BBUST2_FROZEN_VOICES") != nullptr;   // (diagnostics: the old way)
            if (i != 0 && !frozen) run_silent(m_voice[i], count);
            continue;
        }
        int32_t* const real_out = out;
        static int32_t sink[4096 * 2];
        if (!(heard & (1u << i))) out = sink;           // (count is at most a few hundred samples)
        Voice* vptr = &m_voice[i];
        // Diagnostics (env BBUST2_SOLO=lo,hi, sample ROM addresses in hex): only voices playing a sample that
        // starts in lo..hi are heard, to record one sound effect on its own.
        static uint32_t solo_lo = 0, solo_hi = 0xFFFFFFFFu;
        static const bool solo = [] { const char* e = getenv("BBUST2_SOLO"); if (e) sscanf(e, "%x,%x", &solo_lo, &solo_hi); return e != nullptr; }();
        if (solo && (vptr->start < solo_lo || vptr->start > solo_hi)) out = sink;
        const uint32_t start = vptr->start, end = vptr->end, step = vptr->step;
        uint32_t pos = vptr->pos, frac = vptr->frac;
        const int gain = is_music_sample(start) ? g_music_gain : g_effects_gain;   // (Music / Effects, of 256)
        for (int j = 0; j < count; j++) {
            const uint32_t previous_address = start + pos;
            const uint32_t advance = frac >> 12;
            pos += advance;
            frac &= 0xfff;
            if ((end > start) && ((start + pos) >= end)) {
                if (previous_address < end) advance_history(*vptr, previous_address, end - previous_address);
                else vptr->history_count = 0;
                pos = (vptr->end - vptr->start) - vptr->loop_start;
            } else {
                advance_history(*vptr, previous_address, advance);
            }
            const int32_t sample = interpolated_sample(*vptr, start + pos, frac);
            frac += step;

            vptr->env_pos += vptr->env_step;
            const int steps = (int)(vptr->env_pos / 0x100);
            if (steps > 0) {
                if (vptr->env_volume < vptr->env_target) vptr->env_volume += (uint16_t)std::min(steps, vptr->env_target - vptr->env_volume);
                else if (vptr->env_volume > vptr->env_target) vptr->env_volume -= (uint16_t)std::min(steps, vptr->env_volume - vptr->env_target);
            }
            vptr->env_pos &= 0xff;

            vptr->flt_pos += vptr->flt_step;
            const int flt_steps = (int)(vptr->flt_pos / 0x100);
            if (flt_steps > 0) {
                if (vptr->flt_freq < vptr->flt_target) vptr->flt_freq += (uint16_t)std::min(flt_steps, vptr->flt_target - vptr->flt_freq);
                else if (vptr->flt_freq > vptr->flt_target) vptr->flt_freq -= (uint16_t)std::min(flt_steps, vptr->flt_freq - vptr->flt_target);
            }
            vptr->flt_pos &= 0xff;

            // Chamberlin low-pass filter (see MAME)
            const int64_t h = int64_t(sample) - vptr->l - vptr->b + ((int64_t(vptr->flt_resonance) * vptr->b) >> 4);
            vptr->b += (int32_t)((vptr->flt_freq * h) >> 15);
            vptr->l += (int32_t)((int64_t(vptr->flt_freq) * vptr->b) >> 15);

            const int64_t raw = vptr->l;                // (the gun speakers have their own slider: not Music / Effects)
            const int64_t fout = gain >= 256 ? raw : (raw * gain) >> 8;
            out[j * 2 + 0] += (int32_t)((fout * (int64_t)(uint64_t(vptr->l_volume) * uint64_t(vptr->env_volume))) >> 24);
            out[j * 2 + 1] += (int32_t)((fout * (int64_t)(uint64_t(vptr->r_volume) * uint64_t(vptr->env_volume))) >> 24);
            if (vptr->send_level > 0) {
                const int dest = vptr->send_dest & 0xf;
                if (sends_file && dest == 0xf && out != sink)
                    sends[j][vptr->send_dest >> 4] += (float)((raw * (int64_t)(uint64_t(vptr->send_level) * uint64_t(vptr->env_volume))) >> 24);
                if (dest < 8) {
                    const int o = k_channel_remap[dest];
                    const int64_t send = ((raw * (int64_t)(uint64_t(vptr->send_level) * uint64_t(vptr->env_volume))) >> 24) * g_gun_speaker_gain >> 8;
                    out[j * 2 + 0] += (int32_t)((send * k_out_mix[o].l) >> 8);
                    out[j * 2 + 1] += (int32_t)((send * k_out_mix[o].r) >> 8);
                    if (send) g_l7a_send_samples[o]++;
                }
            }
        }
        vptr->pos = pos;
        vptr->frac = frac;
        out = real_out;
        {   // (BBUST2_LOGSTEAL) how loud this voice was at the end of this block, and whether its sample has run out
            const int32_t pk = (int32_t)std::min<int64_t>((int64_t)std::abs(vptr->l) * vptr->env_volume >> 16, 0x7fffffff);
            g_shadow[i].peak = std::max(g_shadow[i].peak, pk);
            g_shadow[i].last = pk;
            g_shadow[i].start = start;
            g_shadow[i].ended = !vptr->loop_start && (end > start) && (start + pos + 1 >= end);
            g_shadow[i].env = vptr->env_volume; g_shadow[i].target = vptr->env_target; g_shadow[i].step = vptr->env_step;
        }
    }
    g_out_samples += (uint64_t)count;
    if (sends_file) fwrite(sends, sizeof(float) * 16, (size_t)count, sends_file);
    hits_render(out, count);
    hits_generated(count);
}

void L7A1045::io_write(uint32_t offset, uint16_t data, uint16_t mem_mask) {
    static unsigned lr_from = 0, lr_to = 0;
    static const bool lr = [] { const char* e = getenv("BBUST2_LOGREGS"); if (e) sscanf(e, "%u,%u", &lr_from, &lr_to); return e != nullptr; }();
    if (lr && (offset & 0xe) != 2 && (offset & 0xe) != 4 && (offset & 0xe) != 6 && hw_frame_number() >= lr_from && hw_frame_number() <= lr_to)
        fprintf(stderr, "[io %u] port %X = %04X mask %04X\n", hw_frame_number(), offset, data, mem_mask);
    switch (offset & 0xe) {
    case 0x0: voice_select_w(data, mem_mask); break;
    case 0x2: case 0x4: case 0x6: voiceregs_w((int)((offset & 0xe) - 2) / 2, data); break;
    case 0x8: control_w(data); break;
    case 0xc: atomic_w(data); break;
    default: break;
    }
}

uint16_t L7A1045::io_read(uint32_t offset) {
    switch (offset & 0xe) {
    case 0x2: case 0x4: case 0x6: return voiceregs_r((int)((offset & 0xe) - 2) / 2);
    case 0x8: return m_control;
    default: return 0;
    }
}

void L7A1045::voice_select_w(uint16_t data, uint16_t mem_mask) {
    if (mem_mask & 0x00ff) m_cur_channel = (uint8_t)(data & 0x1f);
    if (mem_mask & 0xff00) m_cur_register = (uint8_t)((data >> 8) & 0x0f);
}

uint16_t L7A1045::voiceregs_r(int offset) {
    const Voice* vptr = &m_voice[m_cur_channel];
    switch (m_cur_register) {
    case L6028_Start: {
        const uint32_t current_addr = vptr->start + vptr->pos;
        m_regs[0][m_cur_channel] &= 0xfff000000000ULL;
        m_regs[0][m_cur_channel] |= (uint64_t(current_addr) << 12);
        m_regs[0][m_cur_channel] |= vptr->frac & 0x0fff;
        break;
    }
    case L6028_Volume_Env:
        m_regs[L6028_Volume_Env][m_cur_channel] &= 0xffff0000ffffULL;
        m_regs[L6028_Volume_Env][m_cur_channel] |= (uint64_t(vptr->env_volume) << 16);
        break;
    case L6028_Filter_Env:
        m_regs[L6028_Filter_Env][m_cur_channel] &= 0xffff0000ffffULL;
        m_regs[L6028_Filter_Env][m_cur_channel] |= (uint64_t(vptr->flt_freq) << 16);
        break;
    }
    const uint16_t value = (uint16_t)((m_regs[m_cur_register][m_cur_channel] >> (offset * 16)) & 0xffff);
    static unsigned lr_from = 0, lr_to = 0;
    static const bool lr = [] { const char* e = getenv("BBUST2_LOGREGS"); if (e) sscanf(e, "%u,%u", &lr_from, &lr_to); return e != nullptr; }();
    if (lr && hw_frame_number() >= lr_from && hw_frame_number() <= lr_to)
        fprintf(stderr, "[read %u] v%02d r%X o%d -> %04X (pos %X)\n", hw_frame_number(), m_cur_channel, m_cur_register, offset, value, vptr->pos);
    return value;
}

void L7A1045::voiceregs_w(int offset, uint16_t data) {
    Voice* const vptr = &m_voice[m_cur_channel];
    const uint64_t offset_mask[3] = {0xffffffff0000ULL, 0xffff0000ffffULL, 0x0000ffffffffULL};
    uint64_t& r = m_regs[m_cur_register][m_cur_channel];
    r &= offset_mask[offset];
    r |= (uint64_t(data) << (offset * 16));
    // Diagnostics (env BBUST2_LOGREGS=from_frame,to_frame): every voice register write.
    static unsigned lr_from = 0, lr_to = 0;
    static const bool lr = [] { const char* e = getenv("BBUST2_LOGREGS"); if (e) sscanf(e, "%u,%u", &lr_from, &lr_to); return e != nullptr; }();
    if (lr && hw_frame_number() >= lr_from && hw_frame_number() <= lr_to)
        fprintf(stderr, "[reg %u] v%02d r%X o%d = %04X -> %012llX\n", hw_frame_number(), m_cur_channel, m_cur_register,
                offset, data, (unsigned long long)r);

    // Diagnostics (env BBUST2_LOGFX): what the game asks of the delay effect, which isn't emulated
    // (MAME: "How does the delay effect work?"). Register 7 with destination 0xF sends a voice to
    // it; register A sets up its taps. Each distinct value is printed once.
    static const bool logfx = getenv("BBUST2_LOGFX") != nullptr;
    if (logfx && offset == 0 && (m_cur_register == 0xA || (m_cur_register == L6028_Mixer_Params && ((r >> 16) & 0xF) == 0xF))) {
        static std::array<uint64_t, 512> seen{};
        static int n = 0;
        const uint64_t key = (uint64_t(m_cur_register) << 56) | (uint64_t(m_cur_channel) << 48) | (r & 0xffffffffffffULL);
        if (n < (int)seen.size() && std::find(seen.begin(), seen.begin() + n, key) == seen.begin() + n) {
            seen[n++] = key;
            fprintf(stderr, "[fx] reg %X voice %2d = %012llX\n", m_cur_register, m_cur_channel, (unsigned long long)r);
        }
    }

    if (m_cur_register == L6028_Start && offset == 2) m_regs[L6028_Loop_Start][m_cur_channel] = 0;
    const int ch = m_cur_channel;
    if (apply_voice_reg(*vptr, [&](int i) { return m_regs[i][ch]; }, m_cur_register, offset, data)) m_key &= ~(1u << ch);
    hits_write(ch, m_cur_register, offset, data, false);
}

template <class R> void L7A1045::calc_loop_start(Voice& v, R regs) {
    if ((regs(L6028_End) >> (8 + 32)) & 1) {
        const uint32_t length = v.end - v.start;
        v.loop_start = (uint32_t)((regs(L6028_Loop_Start) & 0xfffff000) >> 12);
        v.loop_start |= (uint32_t)((regs(L6028_Loop_Start) & 0x000f) << 20);
        v.loop_start = v.end - v.loop_start;
        if (v.loop_start > length) v.loop_start = length;
    } else {
        const uint32_t multiplier = (uint32_t)((((regs(L6028_Loop_Start) & 0xffff0000) >> 16) ^ 0xffff) + 1);
        const uint32_t base = (uint32_t)(regs(L6028_Loop_Start) & 0xffff);
        v.loop_start = (base * multiplier) >> 12;
    }
}

template <class R> bool L7A1045::apply_voice_reg(Voice& v, R regs, int reg, int offset, uint16_t data) {
    const uint64_t r = regs(reg);
    switch (reg) {
    case L6028_Start:
        v.start = (uint32_t)((r >> 12) & 0x00ffffff);
        v.sample_type = (uint8_t)((r >> 36) & 0xf);
        v.pos = 0; v.frac = 0; v.history_count = 0; v.env_pos = 0;
        v.flt_pos = 0; v.l = v.b = 0;
        break;
    case L6028_End:
        v.end = (uint32_t)((r >> 12) & 0x00fffff0);
        v.step = (uint32_t)(regs(1) & 0xffff);
        if (offset == 2) calc_loop_start(v, regs);
        break;
    case L6028_Loop_Start:
        calc_loop_start(v, regs);
        break;
    case L6028_Volume_Env:
        v.env_volume = (uint16_t)((r & 0xffff0000) >> 16);
        v.env_pos = 0;
        if (offset == 0 && data == 0) return true;
        break;
    case L6028_Volume_Env_Target:
        v.env_target = (uint16_t)((r & 0xffff0000) >> 16);
        v.env_step = (uint16_t)(r & 0xffff);
        break;
    case L6028_Filter_Env:
        if (v.flt_pos == 0) v.flt_freq = (uint16_t)((r & 0xffff0000) >> 16);
        break;
    case L6028_Filter_Env_Target:
        v.flt_target = (uint16_t)((r & 0xfff00000) >> 16);
        v.flt_resonance = (uint8_t)((r & 0x000f0000) >> 16);
        v.flt_step = (uint16_t)(regs(6) & 0xffff);
        break;
    case L6028_Mixer_Params:
        v.r_volume = (uint16_t)(r & 0xff);
        v.l_volume = (uint16_t)((r >> 8) & 0xff);
        v.send_dest = (uint8_t)((r >> 16) & 0xff);
        v.send_level = (uint8_t)((r >> 24) & 0xff);
        break;
    }
    return false;
}

void L7A1045::recalc_loop_start(Voice* vptr) {
    const int ch = m_cur_channel;
    calc_loop_start(*vptr, [&](int i) { return m_regs[i][ch]; });
}

void L7A1045::control_w(uint16_t data) {
    m_control = data;
    if ((data >> CONTROL_KEY_ON) & 1) {
        Voice* const vptr = &m_voice[m_cur_channel];
        vptr->frac = 0; vptr->pos = 0; vptr->history_count = 0; vptr->flt_pos = 0;
        vptr->l = vptr->b = 0; vptr->env_pos = 0;
        m_key |= 1u << m_cur_channel;
        g_l7a_keyons[m_cur_channel & 31]++;
        recalc_loop_start(vptr);
        // Diagnostics (env BBUST2_LOGKEY=from_frame): each voice started, with its sample and settings.
        static const unsigned logkey_from = getenv("BBUST2_LOGKEY") ? (unsigned)atoi(getenv("BBUST2_LOGKEY")) : 0;
        if (logkey_from && hw_frame_number() >= logkey_from)
            fprintf(stderr, "[key %u] v%02d type %u start %06X end %06X loop %06X step %04X env %04X->%04X/%04X "
                    "flt %04X->%04X/%04X res %X vol %02X/%02X send %02X@%02X\n", hw_frame_number(), m_cur_channel,
                    vptr->sample_type, vptr->start, vptr->end, vptr->loop_start, vptr->step, vptr->env_volume,
                    vptr->env_target, vptr->env_step, vptr->flt_freq, vptr->flt_target, vptr->flt_step,
                    vptr->flt_resonance, vptr->l_volume, vptr->r_volume, vptr->send_dest, vptr->send_level);
        hits_keyon(m_cur_channel);
        static const bool logsteal = getenv("BBUST2_LOGSTEAL") != nullptr;
        auto& sh = g_shadow[m_cur_channel & 31];
        if (logsteal)
            fprintf(stderr, "[steal %u] v%02d old %06X age %u ms peak %d env %04X->%04X/%04X ended %d last %d -> new %06X\n",
                    hw_frame_number(), m_cur_channel, sh.start, (unsigned)((g_out_samples - sh.keyon_sample) * 1000 / 44100),
                    sh.peak, sh.env, sh.target, sh.step, (int)sh.ended, sh.last, vptr->start);
        sh.keyon_sample = (uint32_t)g_out_samples; sh.peak = sh.last = 0; sh.ended = false;
    }
    // DMA start/stop: the owner (sound.cpp) checks dma_running() and raises DRQ every 8 samples.
}

// Clears the selected register. For the volume register (3) that also does what writing 0 to it does in
// voiceregs_w: the voice's volume is 0 and it is keyed off, until the next key-on.
// The sound program starts some effects (the bullet hitting a zombie, among others) by setting up two or
// three voices the same way, each after clearing its volume this way, and keying on only the last. MAME (and
// this port until 2026-11-30) only cleared the stored value, so the voices never keyed on, still running from
// an earlier sound, played the new sample too, a fraction of a millisecond apart: hollow and boomy. The
// arcade recordings have one copy (checked on 244 bullet hits). See NOTES.md.
void L7A1045::atomic_w(uint16_t) {
    m_regs[m_cur_register][m_cur_channel] = 0;
    if (m_cur_register == L6028_Volume_Env) {
        Voice* const vptr = &m_voice[m_cur_channel];
        vptr->env_volume = 0;
        vptr->env_pos = 0;
        m_key &= ~(1u << m_cur_channel);
    }
    hits_write(m_cur_channel, m_cur_register, 0, 0, true);
}

uint16_t L7A1045::dma_r16_cb() {
    const uint32_t byteoffs = (m_voice[0].start << 1) + (m_voice[0].pos << 1);
    if (drq_handler) drq_handler(false);
    m_voice[0].pos++;
    m_voice[0].history_count = 0;
    return (m_voice[0].sample_type == 1) ? rom_word(byteoffs & 0x1ffffff) : ram_word(byteoffs);
}

void L7A1045::dma_w16_cb(uint16_t data) {
    const uint32_t byteoffs = (m_voice[0].start << 1) + (m_voice[0].pos << 1);
    if (drq_handler) drq_handler(false);
    if (m_voice[0].sample_type == 1) { /* ROM: writes ignored */ }
    else ram_write_word(byteoffs, data);
    m_voice[0].pos++;
    m_voice[0].history_count = 0;
}

// ---- Sound > Every hit plays (settings every_hit, on by default; GitHub issue 1) ----
// The game asks the sound board for a bullet-hit sound with commands 0x201E (a miss, ricochet), 0x201C and
// 0x201D (a zombie hit) and 0x2020. The board's own sound program starts it within a few frames almost
// always, but in busy moments it skips some: about 1 in 20 in the busiest scenes (NOTES.md, "Every hit
// plays"). With this option a hit that hasn't started 5 frames (83 ms) after it was asked for is played
// here instead, on an extra voice outside the chip, exactly as a hit that did play: the sound program moves
// a hit's volume and filter itself several times a frame, so every register write it made to the last such
// hit it played in full is recorded (with when, in output samples after the start) and replayed. The chip,
// the sound program and the game see nothing of it; with the option off, or when nothing is skipped, the
// sound is exactly as before. Diagnostics: env BBUST2_LOGHITS prints each one played here.
int g_every_hit = 1;

namespace {
constexpr struct { uint16_t command; uint32_t sample; } k_hit_sounds[] = {
    {0x201E, 0x061431}, {0x201C, 0x05D95D}, {0x201D, 0x05E645}, {0x2020, 0x062B12},
};
constexpr int kHitKinds = 4, kExtraVoices = 4;
constexpr uint32_t kLateFrames = 5;                          // (a hit that does play starts within 4)
constexpr uint64_t kMaxLength = 3 * 44100;                   // a recording ends after 3 s at most
int hit_of_sample(uint32_t start) {
    for (int h = 0; h < kHitKinds; h++) if (k_hit_sounds[h].sample == start) return h;
    return -1;
}
}

struct L7A1045::Hits {
    struct Event { uint32_t t; uint8_t reg, offset; bool atomic; uint16_t data; uint64_t regs[REGS_PER_VOICE]; };
    struct Recording {
        Voice voice;                                  // the voice as it was keyed on
        uint64_t regs[REGS_PER_VOICE] = {};
        std::vector<Event> events;
        uint64_t length = 0;
        bool whole = false;                           // ran until silent (not cut short by the voice being reused)
    };
    Recording best[kHitKinds];                       // what is replayed (empty until one has played)
    Recording rec[kHitKinds];                        // being recorded
    int rec_channel[kHitKinds] = {-1, -1, -1, -1};
    uint64_t rec_t0[kHitKinds] = {};
    uint64_t clock = 0;                              // output samples generated
    struct Pending { int hit; uint32_t frame; };
    std::vector<Pending> pending;
    struct Extra { bool on = false; int hit = 0; Voice voice; uint64_t regs[REGS_PER_VOICE] = {}; size_t next = 0; uint64_t t0 = 0; };
    Extra extra[kExtraVoices];
    uint32_t last_frame = 0;
};

L7A1045::Hits& L7A1045::hits() { static Hits h; return h; }

void L7A1045::hit_requested(uint16_t command) {
    for (int h = 0; h < kHitKinds; h++)
        if (k_hit_sounds[h].command == command) {
            Hits& H = hits();
            if (H.pending.size() < 64) H.pending.push_back({h, hw_frame_number()});
            return;
        }
}

// the chip started a voice: a hit that was asked for has started; and the first voice of each hit is recorded
void L7A1045::hits_keyon(int channel) {
    Hits& H = hits();
    for (int h = 0; h < kHitKinds; h++)                          // (a voice reused: its recording ends, cut short)
        if (H.rec_channel[h] == channel) {
            H.rec_channel[h] = -1;
            if (!H.best[h].whole) { H.rec[h].length = H.clock - H.rec_t0[h]; H.best[h] = std::move(H.rec[h]); }
        }
    const int h = hit_of_sample(m_voice[channel].start);
    if (h < 0) return;
    for (size_t i = H.pending.size(); i-- > 0;)                   // the newest request for this hit is answered
        if (H.pending[i].hit == h) { H.pending.erase(H.pending.begin() + (ptrdiff_t)i); break; }
    if (H.rec_channel[h] < 0) {
        H.rec_channel[h] = channel;
        H.rec_t0[h] = H.clock;
        Hits::Recording& r = H.rec[h];
        r.voice = m_voice[channel];
        for (int i = 0; i < REGS_PER_VOICE; i++) r.regs[i] = m_regs[i][channel];
        r.events.clear();
        r.length = 0;
        r.whole = false;
    }
}

// a register write to a voice (atomic: cleared): recorded if it is a hit's voice being recorded
void L7A1045::hits_write(int channel, int reg, int offset, uint16_t data, bool atomic) {
    Hits& H = hits();
    for (int h = 0; h < kHitKinds; h++) {
        if (H.rec_channel[h] != channel) continue;
        Hits::Recording& r = H.rec[h];
        if ((reg == L6028_Start && !atomic) || r.events.size() >= 8192) {   // reused for another sound
            H.rec_channel[h] = -1;
            if (!H.best[h].whole) { r.length = H.clock - H.rec_t0[h]; H.best[h] = std::move(r); }
            continue;
        }
        Hits::Event e;
        e.t = (uint32_t)(H.clock - H.rec_t0[h]);
        e.reg = (uint8_t)reg; e.offset = (uint8_t)offset; e.atomic = atomic; e.data = data;
        for (int i = 0; i < REGS_PER_VOICE; i++) e.regs[i] = m_regs[i][channel];
        r.events.push_back(e);
    }
}

// after each block of output: a recording ends when its voice has faded to silence (or after 3 s)
void L7A1045::hits_generated(int count) {
    Hits& H = hits();
    H.clock += (uint64_t)count;
    for (int h = 0; h < kHitKinds; h++) {
        const int ch = H.rec_channel[h];
        if (ch < 0) continue;
        const Voice& v = m_voice[ch];
        const uint64_t length = H.clock - H.rec_t0[h];
        const bool silent = !(m_key & (1u << ch)) || (v.env_volume == 0 && v.env_target == 0 && length > 441);
        if (silent || length >= kMaxLength) {
            H.rec_channel[h] = -1;
            H.rec[h].length = length;
            H.rec[h].whole = true;
            H.best[h] = std::move(H.rec[h]);
        }
    }
}

// one output sample of a voice, as generate() does it (the filtered value, before volume)
int32_t L7A1045::step_voice(Voice& v) const {
    const uint32_t start = v.start, end = v.end;
    const uint32_t previous_address = start + v.pos;
    const uint32_t advance = v.frac >> 12;
    v.pos += advance;
    v.frac &= 0xfff;
    if ((end > start) && ((start + v.pos) >= end)) {
        if (previous_address < end) advance_history(v, previous_address, end - previous_address);
        else v.history_count = 0;
        v.pos = (end - start) - v.loop_start;
    } else {
        advance_history(v, previous_address, advance);
    }
    const int32_t sample = interpolated_sample(v, start + v.pos, v.frac);
    v.frac += v.step;
    v.env_pos += v.env_step;
    const int steps = (int)(v.env_pos / 0x100);
    if (steps > 0) {
        if (v.env_volume < v.env_target) v.env_volume += (uint16_t)std::min(steps, v.env_target - v.env_volume);
        else if (v.env_volume > v.env_target) v.env_volume -= (uint16_t)std::min(steps, v.env_volume - v.env_target);
    }
    v.env_pos &= 0xff;
    v.flt_pos += v.flt_step;
    const int flt_steps = (int)(v.flt_pos / 0x100);
    if (flt_steps > 0) {
        if (v.flt_freq < v.flt_target) v.flt_freq += (uint16_t)std::min(flt_steps, v.flt_target - v.flt_freq);
        else if (v.flt_freq > v.flt_target) v.flt_freq -= (uint16_t)std::min(flt_steps, v.flt_freq - v.flt_target);
    }
    v.flt_pos &= 0xff;
    const int64_t hp = int64_t(sample) - v.l - v.b + ((int64_t(v.flt_resonance) * v.b) >> 4);
    v.b += (int32_t)((v.flt_freq * hp) >> 15);
    v.l += (int32_t)((int64_t(v.flt_freq) * v.b) >> 15);
    return v.l;
}

// the extra voices, mixed in after the chip's own (Effects volume, like any effect)
void L7A1045::hits_render(int32_t* out, int count) {
    Hits& H = hits();
    for (auto& e : H.extra) {
        if (!e.on) continue;
        const Hits::Recording& r = H.best[e.hit];
        Voice& v = e.voice;
        for (int j = 0; j < count; j++) {
            const uint64_t t = H.clock + (uint64_t)j - e.t0;
            bool off = t >= r.length;
            while (!off && e.next < r.events.size() && r.events[e.next].t <= t) {
                const Hits::Event& ev = r.events[e.next++];
                for (int i = 0; i < REGS_PER_VOICE; i++) e.regs[i] = ev.regs[i];
                if (ev.atomic) {
                    if (ev.reg == L6028_Volume_Env) off = true;
                } else if (apply_voice_reg(v, [&](int i) { return e.regs[i]; }, ev.reg, ev.offset, ev.data)) {
                    off = true;
                }
            }
            if (off) { e.on = false; break; }
            const int64_t raw = step_voice(v);
            const int64_t fout = g_effects_gain >= 256 ? raw : (raw * g_effects_gain) >> 8;
            out[j * 2 + 0] += (int32_t)((fout * (int64_t)(uint64_t(v.l_volume) * uint64_t(v.env_volume))) >> 24);
            out[j * 2 + 1] += (int32_t)((fout * (int64_t)(uint64_t(v.r_volume) * uint64_t(v.env_volume))) >> 24);
            if (v.send_level > 0 && (v.send_dest & 0xf) < 8) {
                const int o = k_channel_remap[v.send_dest & 0xf];
                const int64_t send = ((raw * (int64_t)(uint64_t(v.send_level) * uint64_t(v.env_volume))) >> 24) * g_gun_speaker_gain >> 8;
                out[j * 2 + 0] += (int32_t)((send * k_out_mix[o].l) >> 8);
                out[j * 2 + 1] += (int32_t)((send * k_out_mix[o].r) >> 8);
            }
        }
    }
}

// once a frame (sound.cpp): a hit asked for kFrames ago that never started is played on an extra voice
void L7A1045::hits_frame(uint32_t frame) {
    Hits& H = hits();
    if (frame < H.last_frame) {                                  // a save state loaded, or a reset
        H.pending.clear();
        for (auto& e : H.extra) e.on = false;
    }
    H.last_frame = frame;
    static const bool log = getenv("BBUST2_LOGHITS") != nullptr;
    for (size_t i = 0; i < H.pending.size();) {
        const Hits::Pending p = H.pending[i];
        if (frame - p.frame < kLateFrames) { i++; continue; }
        H.pending.erase(H.pending.begin() + (ptrdiff_t)i);
        if (!g_every_hit || H.best[p.hit].events.empty()) {
            if (log) fprintf(stderr, "[hit %u] %04X asked for on frame %u was skipped%s\n", frame, k_hit_sounds[p.hit].command, p.frame, g_every_hit ? " (nothing recorded yet)" : "");
            continue;
        }
        Hits::Extra* slot = nullptr;
        for (auto& e : H.extra) if (!e.on) { slot = &e; break; }
        if (!slot) { slot = &H.extra[0]; for (auto& e : H.extra) if (e.t0 < slot->t0) slot = &e; }   // (the oldest)
        const Hits::Recording& r = H.best[p.hit];
        slot->on = true;
        slot->hit = p.hit;
        slot->voice = r.voice;
        for (int k = 0; k < REGS_PER_VOICE; k++) slot->regs[k] = r.regs[k];
        slot->next = 0;
        slot->t0 = H.clock;
        if (log) fprintf(stderr, "[hit %u] %04X asked for on frame %u was skipped: played here\n", frame, k_hit_sounds[p.hit].command, p.frame);
    }
}
