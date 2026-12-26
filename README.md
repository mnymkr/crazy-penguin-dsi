# Crazy Penguin Catapult for the Nintendo DSi

A port of the J2ME phone game to the DSi, over both screens at 1:1 (DSi mode only).

| Folder | Contents |
| --- | --- |
| `games/crazy_penguin` | the game: classes, converted C++ (`gen`), patches, resources, touch controls, Makefile |
| `runtime` | the MIDP runtime: graphics on the DS 3D engine, sound, saves, power button and lid |
| `tools` | the class-to-C++ converter, icon and sound bank tools |
| `src` | decompiled Java, for reading |

## Build

Needs devkitARM with libnds 2.0 / calico, libfat and libfilesystem, a PC `g++`, and Python 3 with Pillow.

    cd games/crazy_penguin
    make                     # upright, two screens
    make BUILD=builds GAME=crazy_penguin_sideways \
         EXTRA="-DGAME_DUAL_SCREEN -DGAME_SIDEWAYS -DGAME_CANVAS_W=384 -DGAME_CANVAS_H=256"   # held like a book

On Windows, `make.sh` runs the same thing in devkitPro's shell. Use another `BUILD` folder whenever the flags change.

## Power button and lid

Closing the lid puts the console to sleep, opening it carries on. Tapping the power button leaves the game, holding it
turns the console off. Both work only while `plat_poll()` is called regularly (`runtime/jrt.cpp`): this game never sleeps
between frames, it only yields, so `yieldPump()` and `pump()` poll too. Neither happens while a file is open.
