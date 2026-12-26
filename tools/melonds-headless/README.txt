Headless melonDS runner used to test the port (boots an .nds, presses keys, saves screenshots and sound).
Build melonDS's core (cmake -DBUILD_QT_SDL=OFF -DENABLE_OGLRENDERER=OFF -DENABLE_GDBSTUB=OFF; make core), then:
  g++ -std=c++20 -O2 -DARCHITECTURE_x86_64=1 -DJIT_ENABLED -I<melonDS>/src -I<melonDS>/build/src headless.cpp \
      <melonDS>/build/src/libcore.a <melonDS>/build/src/teakra/src/libteakra.a -lpthread -lz -o mhl
Environment: MROM, MMODE=ds|dsi, MBIOS9I, MBIOS7I, MFW, MNAND, MSDIMG, MSDDIR, MFRAMES, MSHOTS=f1,f2,
MDLDI (flashcart SD image, DS mode), MOUT (screenshot prefix, PPM 256x384), MKEYS="start-end:bit,..." (bit 0=A 1=B 2=Select 3=Start 4=Right
5=Left 6=Up 7=Down), MWAV (raw 48 kHz stereo s16), MPC (log ARM9 pc/lr each frame).

headless2.cpp + melonds-cachesim.patch (melonDS commit 068ef39083b4983819ee4ee25c748ff4be59f049):
  MCACHESIM=1   model ARM9 I/D cache misses (~92 cycles per main-RAM miss); stock melonDS treats every cached access as a hit
  MPROF=a-b     sample the ARM9 PC, weighted by cycles, from frame a to b
  MPROFOUT=f    write the samples to f (read with ../symprof.py ELF f N, or ../lineprof.py ELF f "func" N on a -g build)
  MTOUCH=a-b,..  touch the bottom screen during those frames (a-b@x:y touches at x,y; default 128,96)
