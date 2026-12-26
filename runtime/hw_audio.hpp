// hw_audio.hpp - the MIDP Player API on 16 hardware PCM sound channels (the Nintendo DS sound hardware model).
//
// Music: Standard MIDI Files are sequenced here and every note is a hardware channel playing a SoundFont sample
// (the SONiVOX EAS bank) at the right pitch, so the synth costs almost no CPU: this module only issues
// start / volume / pitch / stop commands at ~200 Hz (sequencer events and volume envelopes).
// Sound effects (WAV) play on their own channels.
//
// The host calls tick() regularly (every ~5 ms); all methods are thread safe.
// On the desktop, HwEmu is a software model of the channels, so the synth can be heard and tested off-device.
#pragma once
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

struct HwChannels {
    static constexpr uint32_t CLOCK = 16756991;   // DS sound clock (33.513982 MHz / 2): timer = CLOCK / sample rate
    static constexpr int NUM = 16;
    virtual ~HwChannels() = default;
    // PCM16 playback. data: 4-byte aligned. Plays pnt_words + len_words words; when loop, then repeats the last
    // len_words words until stopped. vol: 0..2047 (linear), pan: 0..127 (64 = centre).
    virtual void start(int ch, const int16_t* data, uint32_t pnt_words, uint32_t len_words, bool loop,
                       uint32_t timer, unsigned vol, unsigned pan) = 0;
    virtual void set_volume(int ch, unsigned vol) = 0;
    virtual void set_pan(int ch, unsigned pan) = 0;
    virtual void set_timer(int ch, uint32_t timer) = 0;
    virtual void stop(int ch) = 0;
    virtual uint32_t active() = 0;                 // bitmask of channels still playing (may lag a few ms)
    virtual void flush(const void*, size_t) {}     // sample data written: make it visible to the sound hardware
};

class HwAudio {
public:
    explicit HwAudio(HwChannels* hw);
    ~HwAudio();
    bool load_soundfont(const char* path);        // false: MIDI is silent
    bool save_bank(const char* path);             // write the converted SoundFont (see load_bank)
    bool load_bank(const char* path);             // pre-converted SoundFont: much faster than load_soundfont
    int load(const std::vector<uint8_t>& data, const std::string& mime);   // -1 if unsupported
    void play(int h, int loops, int volume);      // loops: -1 = forever, n = n times; volume 0..100
    void stop(int h);
    void release(int h);
    void set_volume(int h, int volume);
    bool playing(int h);
    void tick(int us);                            // advance sequencers / envelopes by `us` microseconds
    struct Impl;
private:
    void finish_load();
    std::unique_ptr<Impl> d;
};

#ifndef __NDS__
// Software model of the DS sound channels: nearest-sample playback (no interpolation, like the hardware),
// linear volume and pan.  render() mixes into an interleaved stereo float buffer.
class HwEmu : public HwChannels {
public:
    void start(int ch, const int16_t* data, uint32_t pnt_words, uint32_t len_words, bool loop,
               uint32_t timer, unsigned vol, unsigned pan) override;
    void set_volume(int ch, unsigned vol) override;
    void set_pan(int ch, unsigned pan) override;
    void set_timer(int ch, uint32_t timer) override;
    void stop(int ch) override;
    uint32_t active() override;
    void render(float* stereo_out, int frames, int rate);   // adds to the buffer
private:
    struct Ch { const int16_t* data = nullptr; uint32_t start = 0, total = 0, loop_start = 0; bool loop = false, on = false;
                double pos = 0; uint32_t timer = 1; unsigned vol = 0, pan = 64; };
    Ch ch_[NUM];
    std::mutex mtx;
};
#endif
