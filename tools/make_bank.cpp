// Converts a SoundFont into the pre-converted bank that HwAudio::load_bank reads on the DS.
// Usage: make_bank in.sf2 out.bnk
#include "hw_audio.hpp"
#include <cstdio>
int main(int argc, char** argv) {
    if (argc != 3) { fprintf(stderr, "usage: make_bank in.sf2 out.bnk\n"); return 2; }
    HwEmu emu; HwAudio a(&emu);
    if (!a.load_soundfont(argv[1])) { fprintf(stderr, "can't load %s\n", argv[1]); return 1; }
    if (!a.save_bank(argv[2])) { fprintf(stderr, "can't write %s\n", argv[2]); return 1; }
    HwAudio b(&emu);
    if (!b.load_bank(argv[2])) { fprintf(stderr, "bank doesn't read back\n"); return 1; }
    return 0;
}
