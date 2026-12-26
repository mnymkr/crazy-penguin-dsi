// hw_audio.cpp - see hw_audio.hpp
#include "hw_audio.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <tuple>
#define TSF_STATIC                 // only the SoundFont parser is used; the TinySoundFont renderer is not
#define TSF_IMPLEMENTATION
#include "third_party/tsf/tsf.h"

namespace {
constexpr int SFX_FIRST = 0, SFX_COUNT = 4;       // hardware channels 0..3: sound effects
constexpr int MUS_FIRST = 4, MUS_COUNT = 12;      // hardware channels 4..15: music voices
constexpr float MUSIC_GAIN = 1.3f;                // per voice; matches the TinySoundFont build (the DS pans linearly: 0.5 per side at centre)
constexpr float SFX_GAIN = 1.0f;
constexpr int64_t GRACE_US = 20000;               // channel state reported by the hardware lags the commands
constexpr float SILENT = 1e-4f;                   // -80 dB: a voice this quiet is stopped

uint32_t rd32le(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }
uint16_t rd16le(const uint8_t* p) { return p[0] | (p[1] << 8); }
uint32_t rd32be(const uint8_t* p) { return ((uint32_t)p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }
uint16_t rd16be(const uint8_t* p) { return (p[0] << 8) | p[1]; }

const int IMA_INDEX[16] = {-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8};
const int IMA_STEP[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107,
    118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963,
    1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894,
    6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
    32767};

// WAV (PCM 8/16 bit, IMA ADPCM) -> mono PCM16
bool decode_wav(const std::vector<uint8_t>& d, std::vector<int16_t>& out, int& rate) {
    if (d.size() < 12 || memcmp(d.data(), "RIFF", 4) || memcmp(d.data() + 8, "WAVE", 4)) return false;
    int tag = 0, ch = 1, bits = 16, align = 0;
    const uint8_t* data = nullptr; size_t len = 0;
    for (size_t p = 12; p + 8 <= d.size();) {
        uint32_t sz = rd32le(&d[p + 4]);
        const uint8_t* c = &d[p + 8];
        size_t avail = std::min<size_t>(sz, d.size() - p - 8);
        if (!memcmp(&d[p], "fmt ", 4) && avail >= 16) {
            tag = rd16le(c); ch = rd16le(c + 2); rate = (int)rd32le(c + 4); align = rd16le(c + 12); bits = rd16le(c + 14);
        } else if (!memcmp(&d[p], "data", 4)) { data = c; len = avail; }
        p += 8 + sz + (sz & 1);
    }
    if (!data || ch < 1 || rate <= 0) return false;
    if (tag == 1) {
        int bps = bits / 8; if (bps < 1) return false;
        size_t frames = len / (bps * ch);
        out.resize(frames);
        for (size_t i = 0; i < frames; i++) {
            int s = 0;
            for (int c = 0; c < ch; c++) {
                const uint8_t* q = data + (i * ch + c) * bps;
                s += bps == 1 ? (q[0] - 128) << 8 : (int16_t)rd16le(q);
            }
            out[i] = (int16_t)(s / ch);
        }
        return true;
    }
    if (tag == 0x11 && ch == 1 && align > 4) {
        for (size_t b = 0; b + 4 <= len; b += align) {
            size_t blen = std::min<size_t>(align, len - b);
            const uint8_t* q = data + b;
            int pred = (int16_t)rd16le(q), idx = std::min(88, (int)q[2]);
            out.push_back((int16_t)pred);
            for (size_t i = 4; i < blen; i++) {
                for (int nib = 0; nib < 2; nib++) {
                    int n = nib ? q[i] >> 4 : q[i] & 15, step = IMA_STEP[idx];
                    int diff = step >> 3;
                    if (n & 1) diff += step >> 2;
                    if (n & 2) diff += step >> 1;
                    if (n & 4) diff += step;
                    pred += (n & 8) ? -diff : diff;
                    pred = std::max(-32768, std::min(32767, pred));
                    idx = std::max(0, std::min(88, idx + IMA_INDEX[n]));
                    out.push_back((int16_t)pred);
                }
            }
        }
        return true;
    }
    return false;
}

struct MidiEv { uint32_t tick; uint8_t st, d1, d2; uint32_t tempo; };   // st == 0xFF: tempo change

uint32_t vlq(const uint8_t*& p, const uint8_t* e) {
    uint32_t v = 0;
    while (p < e) { uint8_t b = *p++; v = (v << 7) | (b & 0x7f); if (!(b & 0x80)) break; }
    return v;
}

bool parse_midi(const std::vector<uint8_t>& d, std::vector<MidiEv>& ev, int& division) {
    if (d.size() < 14 || memcmp(d.data(), "MThd", 4)) return false;
    int ntrk = rd16be(&d[10]); division = rd16be(&d[12]);
    if (division & 0x8000 || division == 0) division = 480;
    size_t p = 8 + rd32be(&d[4]);
    for (int t = 0; t < ntrk && p + 8 <= d.size(); t++) {
        uint32_t sz = rd32be(&d[p + 4]);
        const uint8_t* q = &d[p + 8]; const uint8_t* e = q + std::min<size_t>(sz, d.size() - p - 8);
        uint32_t tick = 0; uint8_t run = 0;
        while (q < e) {
            tick += vlq(q, e);
            if (q >= e) break;
            uint8_t st = *q;
            if (st & 0x80) q++; else st = run;
            if (st == 0xFF) {
                if (q >= e) break;
                uint8_t type = *q++; uint32_t l = vlq(q, e);
                if (type == 0x51 && l >= 3 && q + 3 <= e) ev.push_back({tick, 0xFF, 0, 0, (uint32_t)(q[0] << 16 | q[1] << 8 | q[2])});
                if (type == 0x2F) break;
                q += l;
            } else if (st == 0xF0 || st == 0xF7) {
                q += vlq(q, e);
            } else if (st & 0x80) {
                run = st;
                int n = ((st & 0xF0) == 0xC0 || (st & 0xF0) == 0xD0) ? 1 : 2;
                if (q + n > e) break;
                ev.push_back({tick, st, q[0], n == 2 ? q[1] : (uint8_t)0, 0});
                q += n;
            } else break;
        }
        p += 8 + sz;
    }
    std::stable_sort(ev.begin(), ev.end(), [](const MidiEv& a, const MidiEv& b) { return a.tick < b.tick; });
    return true;
}

// A sample laid out for the hardware: [pre-loop part][loop], both an even number of samples (whole words).
struct Wave { std::vector<int16_t> pcm; uint32_t pnt = 0, len = 0; bool loop = false; };

struct Region {
    uint8_t lokey, hikey, lovel, hivel;
    int wave, group;
    float sample_rate, keycenter, keytrack, tune;  // tune: transpose + fine tune, semitones; keytrack: cents per key / 100
    float gain, pan;                               // gain: 10^(-attenuation/20); pan -0.5 .. 0.5
    float delay, attack, hold, decay, sustain, release;  // seconds (sustain: gain)
    float key_to_hold, key_to_decay;              // when non-zero, hold / decay are in timecents (key-scaled at note on)
};
struct Preset { int bank, program; std::vector<Region> regions; };

struct Chan {
    const Preset* preset; int program, bank, vol, expr, pan, bend, rpn; float bend_range; bool sustain;
};

enum { ST_DELAY, ST_ATTACK, ST_HOLD, ST_DECAY, ST_SUSTAIN, ST_RELEASE };

struct Voice {
    bool on = false; int sound = -1, midi_ch = 0, key = 0, vel = 0;
    const Region* r = nullptr;
    int stage = ST_DELAY; float level = 0, t = 0, hold = 0, decay = 0;
    bool held = false;                            // note off arrived while the sustain pedal was down
    int64_t start_us = 0; uint32_t age = 0;
    unsigned last_vol = 0, last_pan = 64; uint32_t last_timer = 0;
    float k_dt = -1, k_tau = -1, k = 1;           // cached envelope factor exp(-9.226 dt / tau) (dt is the tick)
};
}  // namespace

struct HwAudio::Impl {
    struct Sound {
        bool midi = false;
        std::vector<int16_t> pcm; int rate = 8000;                // WAV
        std::vector<MidiEv> ev; int division = 480;               // MIDI
        bool active = false; int loops_left = 1; float volume = 1;
        size_t next = 0; double tick = 0; double us_per_qn = 500000;
        Chan ch[16];
        int sfx_ch = -1;
    };
    struct Sfx { int sound = -1; int64_t end_us = 0; uint32_t age = 0; };

    HwChannels* hw;
    std::mutex mtx;
    std::vector<Wave> waves;
    std::vector<Preset> presets;
    std::map<std::pair<int, int>, const Preset*> by_number;   // (bank, program)
    std::vector<std::unique_ptr<Sound>> sounds;
    Voice voice[HwChannels::NUM];                             // indexed by hardware channel (music range only)
    Sfx sfx[SFX_COUNT];
    int64_t now_us = 0; uint32_t ages = 0;

    const Preset* find_preset(int bank, int program, bool drums) const {
        auto get = [&](int b, int p) -> const Preset* { auto it = by_number.find({b, p}); return it == by_number.end() ? nullptr : it->second; };
        const Preset* r = nullptr;
        if (drums) { r = get(128 | bank, program); if (!r) r = get(128, program); if (!r) r = get(128, 0); }
        if (!r) r = get(bank, program);
        if (!r) r = get(0, program);
        return r;
    }
    void reset_channels(Sound& s) {
        for (int c = 0; c < 16; c++) {
            Chan& ch = s.ch[c];
            ch.program = 0; ch.bank = 0; ch.vol = 100; ch.expr = 127; ch.pan = 64; ch.bend = 8192; ch.rpn = 0x3FFF;
            ch.bend_range = 2; ch.sustain = false;
            ch.preset = find_preset(0, 0, c == 9);
        }
    }

    // ---- voice parameters -> hardware values
    unsigned voice_vol(const Voice& v) const {
        const Sound& s = *sounds[v.sound]; const Chan& c = s.ch[v.midi_ch];
        float cg = (c.vol / 127.f) * (c.expr / 127.f); cg = cg * cg * cg;     // TinySoundFont's MIDI volume curve
        float a = v.r->gain * (v.vel / 127.f) * cg * v.level * s.volume * MUSIC_GAIN;
        int vol = (int)(a * 2047.f + 0.5f);
        return (unsigned)std::max(0, std::min(2047, vol));
    }
    unsigned voice_pan(const Voice& v) const {
        float p = v.r->pan + (sounds[v.sound]->ch[v.midi_ch].pan / 127.f - 0.5f);
        int hp = (int)((p + 0.5f) * 127.f + 0.5f);
        return (unsigned)std::max(0, std::min(127, hp));
    }
    uint32_t voice_timer(const Voice& v) const {
        const Chan& c = sounds[v.sound]->ch[v.midi_ch];
        float bend = c.bend == 8192 ? 0.f : (c.bend / 16383.f * c.bend_range * 2.f - c.bend_range);
        float note = v.key + v.r->tune;
        float pitch = v.r->keycenter + (note - v.r->keycenter) * v.r->keytrack + bend;
        double hz = v.r->sample_rate * std::pow(2.0, (pitch - v.r->keycenter) / 12.0);
        double t = HwChannels::CLOCK / std::max(1.0, hz);
        return (uint32_t)std::max(16.0, std::min(65535.0, t + 0.5));
    }

    void kill_voice(int hc) { if (voice[hc].on) { hw->stop(hc); voice[hc].on = false; } }

    int alloc_voice() {
        uint32_t act = hw->active();
        int best = -1;
        for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++) {          // free channel
            Voice& v = voice[i];
            if (!v.on) return i;
            if (!(act & (1u << i)) && now_us - v.start_us > GRACE_US) { v.on = false; return i; }
        }
        for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++) {          // quietest releasing voice
            Voice& v = voice[i];
            if (v.stage == ST_RELEASE && (best < 0 || v.level < voice[best].level)) best = i;
        }
        if (best < 0)
            for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++)         // else the oldest
                if (best < 0 || voice[i].age < voice[best].age) best = i;
        kill_voice(best);
        return best;
    }

    void enter(Voice& v, int stage) {
        v.stage = stage; v.t = 0;
        const Region& r = *v.r;
        if (stage == ST_DELAY && r.delay <= 0) stage = v.stage = ST_ATTACK;
        if (stage == ST_ATTACK) { if (r.attack <= 0) stage = v.stage = ST_HOLD; else v.level = 0; }
        if (stage == ST_HOLD) { v.level = 1; if (v.hold <= 0) stage = v.stage = ST_DECAY; }
        if (stage == ST_DECAY) { v.level = 1; if (v.decay <= 0) stage = v.stage = ST_SUSTAIN; }
        if (stage == ST_SUSTAIN) v.level = r.sustain;
    }

    // advance the volume envelope; false when the voice has become silent
    static float env_k(Voice& v, float dt, float tau) {
        if (dt != v.k_dt || tau != v.k_tau) { v.k_dt = dt; v.k_tau = tau; v.k = std::exp(-9.226f * dt / tau); }
        return v.k;
    }
    bool env_step(Voice& v, float dt) {
        const Region& r = *v.r;
        while (dt > 0) {
            switch (v.stage) {
                case ST_DELAY:
                    if (v.t + dt < r.delay) { v.t += dt; return true; }
                    dt -= r.delay - v.t; enter(v, ST_ATTACK); break;
                case ST_ATTACK:
                    if (v.t + dt < r.attack) { v.t += dt; v.level = v.t / r.attack; return true; }
                    dt -= r.attack - v.t; enter(v, ST_HOLD); break;
                case ST_HOLD:
                    if (v.t + dt < v.hold) { v.t += dt; return true; }
                    dt -= v.hold - v.t; enter(v, ST_DECAY); break;
                case ST_DECAY:                       // exponential, -80 dB over the decay time (as TinySoundFont)
                    v.level *= env_k(v, dt, v.decay);
                    if (v.level <= r.sustain) { enter(v, ST_SUSTAIN); }
                    if (v.level < SILENT) return false;
                    return true;
                case ST_SUSTAIN:
                    return v.level >= SILENT;
                case ST_RELEASE: {
                    float rel = r.release <= 0 ? 0.01f : r.release;
                    v.level *= env_k(v, dt, rel);
                    return v.level >= SILENT;
                }
            }
        }
        return true;
    }

    void note_on(int sh, int c, int key, int vel) {
        Sound& s = *sounds[sh];
        const Preset* p = s.ch[c].preset;
        if (!p) return;
        for (const Region& r : p->regions) {
            if (key < r.lokey || key > r.hikey || vel < r.lovel || vel > r.hivel) continue;
            if (r.group)                                    // exclusive class: cut the previous note of the group
                for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++)
                    if (voice[i].on && voice[i].sound == sh && voice[i].r->group == r.group && voice[i].midi_ch == c) kill_voice(i);
            int hc = alloc_voice();
            if (hc < 0) return;
            Voice& v = voice[hc];
            v = Voice(); v.on = true; v.sound = sh; v.midi_ch = c; v.key = key; v.vel = vel; v.r = &r;
            v.start_us = now_us; v.age = ++ages;
            v.hold = r.key_to_hold ? (r.hold + r.key_to_hold * (60.f - key) < -10000.f ? 0.f : std::pow(2.f, (r.hold + r.key_to_hold * (60.f - key)) / 1200.f)) : r.hold;
            v.decay = r.key_to_decay ? (r.decay + r.key_to_decay * (60.f - key) < -10000.f ? 0.f : std::pow(2.f, (r.decay + r.key_to_decay * (60.f - key)) / 1200.f)) : r.decay;
            enter(v, ST_DELAY);
            const Wave& w = waves[r.wave];
            v.last_vol = v.stage == ST_DELAY ? 0 : voice_vol(v); v.last_pan = voice_pan(v); v.last_timer = voice_timer(v);
            hw->start(hc, w.pcm.data(), w.pnt, w.len, w.loop, v.last_timer, v.last_vol, v.last_pan);
        }
    }
    void note_off(int sh, int c, int key) {
        for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++) {
            Voice& v = voice[i];
            if (!v.on || v.sound != sh || v.midi_ch != c || v.key != key || v.stage == ST_RELEASE) continue;
            if (sounds[sh]->ch[c].sustain) { v.held = true; continue; }
            if (v.stage == ST_DELAY) kill_voice(i); else enter(v, ST_RELEASE);
        }
    }
    void release_all(int sh, int c = -1) {
        for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++) {
            Voice& v = voice[i];
            if (v.on && v.sound == sh && (c < 0 || v.midi_ch == c) && v.stage != ST_RELEASE) enter(v, ST_RELEASE);
        }
    }
    void kill_all(int sh) { for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++) if (voice[i].on && voice[i].sound == sh) kill_voice(i); }
    void pitch_changed(int sh, int c) {
        for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++) {
            Voice& v = voice[i];
            if (!v.on || v.sound != sh || v.midi_ch != c) continue;
            uint32_t t = voice_timer(v); if (t != v.last_timer) { hw->set_timer(i, t); v.last_timer = t; }
        }
    }

    void event(int sh, const MidiEv& e) {
        Sound& s = *sounds[sh];
        if (e.st == 0xFF) { s.us_per_qn = e.tempo ? e.tempo : 500000; return; }
        int c = e.st & 15; Chan& ch = s.ch[c];
        switch (e.st & 0xF0) {
            case 0x90: if (e.d2) { note_on(sh, c, e.d1, e.d2); break; } [[fallthrough]];
            case 0x80: note_off(sh, c, e.d1); break;
            case 0xC0: ch.program = e.d1; ch.preset = find_preset(ch.bank, ch.program, c == 9); break;
            case 0xE0: ch.bend = e.d1 | (e.d2 << 7); pitch_changed(sh, c); break;
            case 0xB0:
                switch (e.d1) {
                    case 0: case 32: ch.bank = e.d2; break;
                    case 7: ch.vol = e.d2; break;
                    case 11: ch.expr = e.d2; break;
                    case 10: ch.pan = e.d2; break;
                    case 64:
                        ch.sustain = e.d2 >= 64;
                        if (!ch.sustain)
                            for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++)
                                if (voice[i].on && voice[i].sound == sh && voice[i].midi_ch == c && voice[i].held && voice[i].stage != ST_RELEASE) enter(voice[i], ST_RELEASE);
                        break;
                    case 101: ch.rpn = (ch.rpn & 0x7F) | (e.d2 << 7); break;
                    case 100: ch.rpn = (ch.rpn & 0x3F80) | e.d2; break;
                    case 98: case 99: ch.rpn = 0x3FFF; break;
                    case 6: if (ch.rpn == 0) { ch.bend_range = e.d2; pitch_changed(sh, c); } break;
                    case 120: for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++) if (voice[i].on && voice[i].sound == sh && voice[i].midi_ch == c) kill_voice(i); break;
                    case 123: release_all(sh, c); break;
                    case 121: ch.vol = 100; ch.expr = 127; ch.pan = 64; ch.bend = 8192; ch.rpn = 0x3FFF; ch.sustain = false; pitch_changed(sh, c); break;
                }
                break;
        }
    }

    void sfx_start(int sh) {
        Sound& s = *sounds[sh];
        int c = (s.sfx_ch >= 0 && sfx[s.sfx_ch].sound == sh) ? s.sfx_ch : -1;
        for (int i = 0; c < 0 && i < SFX_COUNT; i++) if (sfx[i].sound < 0 || now_us >= sfx[i].end_us) c = i;
        if (c < 0) { c = 0; for (int i = 1; i < SFX_COUNT; i++) if (sfx[i].end_us < sfx[c].end_us) c = i; }   // all busy: take the one nearest its end
        if (sfx[c].sound >= 0 && sfx[c].sound != sh && sounds[sfx[c].sound]) sounds[sfx[c].sound]->active = false;
        s.sfx_ch = c; sfx[c].sound = sh; sfx[c].age = ++ages;
        uint32_t words = (uint32_t)(s.pcm.size() / 2);
        uint32_t timer = std::max<uint32_t>(16, std::min<uint32_t>(65535, (HwChannels::CLOCK + s.rate / 2) / s.rate));
        unsigned vol = (unsigned)std::min(2047.f, s.volume * SFX_GAIN * 2047.f);
        bool forever = s.loops_left < 0;
        hw->start(SFX_FIRST + c, s.pcm.data(), 0, words, forever, timer, vol, 64);
        sfx[c].end_us = forever ? INT64_MAX : now_us + (int64_t)s.pcm.size() * 1000000 / s.rate;
    }
};

HwAudio::HwAudio(HwChannels* hw) : d(new Impl) { d->hw = hw; }
HwAudio::~HwAudio() = default;

bool HwAudio::load_soundfont(const char* path) {
    tsf* f = tsf_load_filename(path);
    if (!f) return false;
    std::lock_guard<std::mutex> lk(d->mtx);
    std::map<std::tuple<unsigned, unsigned, unsigned, unsigned, bool>, int> wave_of;
    const float* fs = f->fontSamples;
    size_t bytes = 0;
    d->presets.clear(); d->waves.clear();
    d->presets.reserve(f->presetNum);
    for (int i = 0; i < f->presetNum; i++) {
        const tsf_preset& tp = f->presets[i];
        Preset P; P.bank = tp.bank; P.program = tp.preset;
        for (int j = 0; j < tp.regionNum; j++) {
            const tsf_region& tr = tp.regions[j];
            if (tr.end <= tr.offset || !tr.sample_rate) continue;
            bool loop = tr.loop_mode != TSF_LOOPMODE_NONE && tr.loop_start < tr.loop_end && tr.loop_start >= tr.offset && tr.loop_end < tr.end + 1;
            auto key = std::make_tuple(tr.offset, tr.end, loop ? tr.loop_start : 0u, loop ? tr.loop_end : 0u, loop);
            auto it = wave_of.find(key);
            int wi;
            if (it != wave_of.end()) wi = it->second;
            else {
                Wave w; w.loop = loop;
                auto s16 = [&](unsigned k) { float x = fs[k] * 32767.f; return (int16_t)std::max(-32768.f, std::min(32767.f, x + (x < 0 ? -0.5f : 0.5f))); };
                if (!loop) {
                    for (unsigned k = tr.offset; k < tr.end; k++) w.pcm.push_back(s16(k));
                    if (w.pcm.size() & 1) w.pcm.push_back(0);
                    w.pnt = 0; w.len = (uint32_t)(w.pcm.size() / 2);
                } else {
                    unsigned pre = tr.loop_start - tr.offset, ln = tr.loop_end - tr.loop_start + 1;
                    if (pre & 1) w.pcm.push_back(0);                       // keep the loop start on a word
                    for (unsigned k = tr.offset; k < tr.loop_start; k++) w.pcm.push_back(s16(k));
                    w.pnt = (uint32_t)(w.pcm.size() / 2);
                    int reps = (ln & 1) ? 2 : 1;                          // odd loop: store it twice (exact pitch)
                    for (int r = 0; r < reps; r++) for (unsigned k = tr.loop_start; k <= tr.loop_end; k++) w.pcm.push_back(s16(k));
                    w.len = (uint32_t)(ln * reps / 2);
                }
                bytes += w.pcm.size() * 2;
                wi = (int)d->waves.size(); d->waves.push_back(std::move(w)); wave_of[key] = wi;
            }
            Region r;
            r.lokey = tr.lokey; r.hikey = tr.hikey; r.lovel = tr.lovel; r.hivel = tr.hivel;
            r.wave = wi; r.group = (int)tr.group;
            r.sample_rate = (float)tr.sample_rate; r.keycenter = (float)tr.pitch_keycenter; r.keytrack = tr.pitch_keytrack / 100.f;
            r.tune = tr.transpose + tr.tune / 100.f;
            r.gain = std::pow(10.f, -tr.attenuation / 20.f); r.pan = tr.pan;
            r.delay = tr.ampenv.delay; r.attack = tr.ampenv.attack; r.hold = tr.ampenv.hold; r.decay = tr.ampenv.decay;
            r.sustain = tr.ampenv.sustain; r.release = tr.ampenv.release;
            r.key_to_hold = tr.ampenv.keynumToHold; r.key_to_decay = tr.ampenv.keynumToDecay;
            P.regions.push_back(r);
        }
        d->presets.push_back(std::move(P));
    }
    tsf_close(f);
    finish_load();
    fprintf(stderr, "[audio] soundfont %s: %zu presets, %zu samples (%zu KB)\n", path, d->presets.size(), d->waves.size(), bytes / 1024);
    return true;
}

void HwAudio::finish_load() {
    for (auto& w : d->waves) d->hw->flush(w.pcm.data(), w.pcm.size() * 2);
    d->by_number.clear();
    for (auto& p : d->presets) d->by_number.emplace(std::make_pair(p.bank, p.program), &p);
    for (auto& sp : d->sounds) if (sp && sp->midi) d->reset_channels(*sp);
}

// Pre-converted bank: the SoundFont after load_soundfont's conversion, so the DS only has to read it.
// Layout (little-endian): "HWB1", u32 waves, {u8 loop, u32 pnt, u32 len, u32 n, int16[n]}...,
// u32 presets, {i32 bank, i32 program, u32 n, Region[n]}...
static_assert(sizeof(Region) == 68, "Region layout is part of the bank format");
bool HwAudio::save_bank(const char* path) {
    FILE* fp = fopen(path, "wb");
    if (!fp) return false;
    auto u32w = [&](uint32_t v) { fwrite(&v, 4, 1, fp); };
    fwrite("HWB1", 4, 1, fp);
    u32w((uint32_t)d->waves.size());
    for (auto& w : d->waves) {
        uint8_t l = w.loop; fwrite(&l, 1, 1, fp);
        u32w(w.pnt); u32w(w.len); u32w((uint32_t)w.pcm.size());
        fwrite(w.pcm.data(), 2, w.pcm.size(), fp);
    }
    u32w((uint32_t)d->presets.size());
    for (auto& p : d->presets) {
        u32w((uint32_t)p.bank); u32w((uint32_t)p.program); u32w((uint32_t)p.regions.size());
        fwrite(p.regions.data(), sizeof(Region), p.regions.size(), fp);
    }
    bool ok = !ferror(fp);
    return fclose(fp) == 0 && ok;
}

bool HwAudio::load_bank(const char* path) {
    FILE* fp = fopen(path, "rb");
    if (!fp) return false;
    bool ok = true;
    auto rd = [&](void* p, size_t n) { if (ok && fread(p, 1, n, fp) != n) ok = false; };
    auto u32r = [&]() { uint32_t v = 0; rd(&v, 4); return v; };
    char magic[4] = {}; rd(magic, 4);
    if (memcmp(magic, "HWB1", 4)) { fclose(fp); return false; }
    std::vector<Wave> waves; std::vector<Preset> presets;
    uint32_t nw = u32r();
    if (ok && nw < 100000) {
        waves.resize(nw);
        for (auto& w : waves) {
            uint8_t l = 0; rd(&l, 1); w.loop = l;
            w.pnt = u32r(); w.len = u32r(); uint32_t n = u32r();
            if (!ok || n > (64u << 20)) { ok = false; break; }
            w.pcm.resize(n); rd(w.pcm.data(), n * 2);
        }
    } else ok = false;
    uint32_t np = ok ? u32r() : 0;
    if (ok && np < 100000) {
        presets.resize(np);
        for (auto& p : presets) {
            p.bank = (int)u32r(); p.program = (int)u32r(); uint32_t n = u32r();
            if (!ok || n > 100000) { ok = false; break; }
            p.regions.resize(n); rd(p.regions.data(), n * sizeof(Region));
            for (auto& r : p.regions) if (r.wave < 0 || r.wave >= (int)nw) ok = false;
        }
    } else ok = false;
    fclose(fp);
    if (!ok) return false;
    std::lock_guard<std::mutex> lk(d->mtx);
    d->waves = std::move(waves); d->presets = std::move(presets);
    finish_load();
    return true;
}

int HwAudio::load(const std::vector<uint8_t>& data, const std::string&) {
    auto s = std::make_unique<Impl::Sound>();
    bool ok = false;
    if (data.size() >= 4 && !memcmp(data.data(), "MThd", 4)) { s->midi = true; ok = parse_midi(data, s->ev, s->division); }
    else if (data.size() >= 4 && !memcmp(data.data(), "RIFF", 4)) {
        ok = decode_wav(data, s->pcm, s->rate) && s->pcm.size() >= 2;
        if (s->pcm.size() & 1) s->pcm.push_back(0);
    }
    if (!ok) return -1;
    if (!s->midi) d->hw->flush(s->pcm.data(), s->pcm.size() * 2);
    std::lock_guard<std::mutex> lk(d->mtx);
    if (s->midi) d->reset_channels(*s);
    for (size_t i = 0; i < d->sounds.size(); i++) if (!d->sounds[i]) { d->sounds[i] = std::move(s); return (int)i; }
    d->sounds.push_back(std::move(s));
    return (int)d->sounds.size() - 1;
}

void HwAudio::play(int h, int loops, int volume) {
    std::lock_guard<std::mutex> lk(d->mtx);
    if (h < 0 || h >= (int)d->sounds.size() || !d->sounds[h]) return;
    auto& s = *d->sounds[h];
    s.active = true; s.loops_left = loops == 0 ? 1 : loops; s.volume = std::max(0, std::min(100, volume)) / 100.f;
    if (s.midi) {
        d->kill_all(h);
        s.next = 0; s.tick = 0; s.us_per_qn = 500000; d->reset_channels(s);
    } else d->sfx_start(h);
}
void HwAudio::stop(int h) {
    std::lock_guard<std::mutex> lk(d->mtx);
    if (h < 0 || h >= (int)d->sounds.size() || !d->sounds[h]) return;
    auto& s = *d->sounds[h];
    s.active = false;
    if (s.midi) d->kill_all(h);
    else if (s.sfx_ch >= 0 && d->sfx[s.sfx_ch].sound == h) { d->hw->stop(SFX_FIRST + s.sfx_ch); d->sfx[s.sfx_ch].sound = -1; }
}
void HwAudio::release(int h) {
    stop(h);
    std::lock_guard<std::mutex> lk(d->mtx);
    if (h >= 0 && h < (int)d->sounds.size()) d->sounds[h].reset();
}
void HwAudio::set_volume(int h, int volume) {
    std::lock_guard<std::mutex> lk(d->mtx);
    if (h < 0 || h >= (int)d->sounds.size() || !d->sounds[h]) return;
    auto& s = *d->sounds[h];
    s.volume = std::max(0, std::min(100, volume)) / 100.f;
    if (!s.midi && s.active && s.sfx_ch >= 0 && d->sfx[s.sfx_ch].sound == h)
        d->hw->set_volume(SFX_FIRST + s.sfx_ch, (unsigned)std::min(2047.f, s.volume * SFX_GAIN * 2047.f));
}
bool HwAudio::playing(int h) {
    std::lock_guard<std::mutex> lk(d->mtx);
    return h >= 0 && h < (int)d->sounds.size() && d->sounds[h] && d->sounds[h]->active;
}

void HwAudio::tick(int us) {
    std::lock_guard<std::mutex> lk(d->mtx);
    d->now_us += us;
    // sound effects: end / repeat
    for (int c = 0; c < SFX_COUNT; c++) {
        auto& x = d->sfx[c];
        if (x.sound < 0 || d->now_us < x.end_us) continue;
        auto* s = d->sounds[x.sound].get();
        if (s && s->active && s->loops_left > 1) { s->loops_left--; d->sfx_start(x.sound); continue; }
        if (s) s->active = false;
        x.sound = -1;
    }
    // sequencers
    for (size_t sh = 0; sh < d->sounds.size(); sh++) {
        auto* s = d->sounds[sh].get();
        if (!s || !s->midi || !s->active) continue;
        double remaining = us;
        for (int guard = 0; remaining > 0 && guard < 4; ) {
            if (s->next >= s->ev.size()) {
                if (!s->ev.empty() && s->ev.back().tick > 0 && (s->loops_left < 0 || s->loops_left > 1)) {
                    if (s->loops_left > 1) s->loops_left--;
                    d->release_all((int)sh);
                    s->next = 0; s->tick = 0; s->us_per_qn = 500000; d->reset_channels(*s);
                    guard++;
                    continue;
                }
                bool sounding = false;
                for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++) if (d->voice[i].on && d->voice[i].sound == (int)sh) sounding = true;
                if (!sounding) s->active = false;
                else d->release_all((int)sh);
                break;
            }
            double to_next = (s->ev[s->next].tick - s->tick) * s->us_per_qn / s->division;
            if (to_next > remaining) { s->tick += remaining * s->division / s->us_per_qn; break; }
            remaining -= std::max(0.0, to_next);
            s->tick = std::max(s->tick, (double)s->ev[s->next].tick);
            while (s->next < s->ev.size() && s->ev[s->next].tick <= s->tick) d->event((int)sh, s->ev[s->next++]);
        }
    }
    // envelopes -> hardware volume; voices whose one-shot sample ended are freed
    uint32_t act = d->hw->active();
    float dt = us * 1e-6f;
    for (int i = MUS_FIRST; i < MUS_FIRST + MUS_COUNT; i++) {
        Voice& v = d->voice[i];
        if (!v.on) continue;
        if (!(act & (1u << i)) && d->now_us - v.start_us > GRACE_US) { v.on = false; continue; }
        if (!d->env_step(v, dt) || !d->sounds[v.sound]) { d->kill_voice(i); continue; }
        unsigned vol = v.stage == ST_DELAY ? 0 : d->voice_vol(v);
        // only audible changes (~6%) go to the hardware: every command is a message to the ARM7's sound driver
        unsigned dv = vol > v.last_vol ? vol - v.last_vol : v.last_vol - vol;
        if (dv && ((vol == 0) != (v.last_vol == 0) || dv * 16 >= std::max(v.last_vol, 64u))) { d->hw->set_volume(i, vol); v.last_vol = vol; }
        unsigned pan = d->voice_pan(v);
        if (pan != v.last_pan) { d->hw->set_pan(i, pan); v.last_pan = pan; }
    }
}

#ifndef __NDS__
// ---------------------------------------------------------------- desktop model of the DS channels
void HwEmu::start(int c, const int16_t* data, uint32_t pnt, uint32_t len, bool loop, uint32_t timer, unsigned vol, unsigned pan) {
    std::lock_guard<std::mutex> lk(mtx);
    Ch& x = ch_[c]; x.data = data; x.total = (pnt + len) * 2; x.loop_start = pnt * 2; x.loop = loop; x.on = x.total > 0;
    x.pos = 0; x.timer = timer ? timer : 1; x.vol = vol; x.pan = pan;
}
void HwEmu::set_volume(int c, unsigned vol) { std::lock_guard<std::mutex> lk(mtx); ch_[c].vol = vol; }
void HwEmu::set_pan(int c, unsigned pan) { std::lock_guard<std::mutex> lk(mtx); ch_[c].pan = pan; }
void HwEmu::set_timer(int c, uint32_t timer) { std::lock_guard<std::mutex> lk(mtx); ch_[c].timer = timer ? timer : 1; }
void HwEmu::stop(int c) { std::lock_guard<std::mutex> lk(mtx); ch_[c].on = false; }
uint32_t HwEmu::active() { std::lock_guard<std::mutex> lk(mtx); uint32_t m = 0; for (int i = 0; i < NUM; i++) if (ch_[i].on) m |= 1u << i; return m; }
void HwEmu::render(float* out, int frames, int rate) {
    std::lock_guard<std::mutex> lk(mtx);
    for (auto& x : ch_) {
        if (!x.on) continue;
        double inc = (double)CLOCK / x.timer / rate;
        float g = x.vol / 2047.f / 32768.f, gl = g * (128 - x.pan) / 128.f, gr = g * x.pan / 128.f;
        for (int i = 0; i < frames; i++) {
            uint32_t k = (uint32_t)x.pos;
            if (k >= x.total) {
                if (!x.loop || x.total <= x.loop_start) { x.on = false; break; }
                x.pos -= x.total - x.loop_start; k = (uint32_t)x.pos;
            }
            float s = x.data[k];
            out[2 * i] += s * gl; out[2 * i + 1] += s * gr;
            x.pos += inc;
        }
    }
}
#endif
