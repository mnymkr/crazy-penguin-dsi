#pragma once
// DS(i) power management: closing the lid = sleep, power button = leave the game.  calico does the work, but only when
// the program calls pmMainLoop() regularly (Platform::quit_requested does, once per main loop round).
//  * Never in the middle of a file access: the other threads keep running while the SD card is busy, so the main loop
//    could otherwise put the console to sleep (or exit) halfway through a save.  The Makefile links with
//    --wrap=fopen/fclose/remove to count the open files.
//  * calico asks for a clean exit within about a second of the power button being pressed; holding it turns the console
//    off whatever the program does.
#include <nds.h>
#include <calico.h>
#include <cstdio>
#include <cstdlib>

static volatile int g_files_open = 0;
extern "C" {
FILE* __real_fopen(const char* path, const char* mode);
int __real_fclose(FILE* f);
int __real_remove(const char* path);
FILE* __wrap_fopen(const char* path, const char* mode) {
    g_files_open = g_files_open + 1;
    FILE* f = __real_fopen(path, mode);
    if (!f) g_files_open = g_files_open - 1;
    return f;
}
int __wrap_fclose(FILE* f) { int r = __real_fclose(f); g_files_open = g_files_open - 1; return r; }
int __wrap_remove(const char* path) { g_files_open = g_files_open + 1; int r = __real_remove(path); g_files_open = g_files_open - 1; return r; }
}

// call once, just before the game starts (NitroFS may keep its own file open for good: not counted)
static void power_init() {
    static PmEventCookie cookie;
    pmAddEventHandler(&cookie, [](void*, PmEvent e) {
        if (e == PmEvent_OnSleep) while (DMA_CR(3) & DMA_BUSY) {}     // let a running frame copy end first
    }, nullptr);
    g_files_open = 0;
}
// once per main loop round: sleeps while the lid is closed; false = the game must exit now
static bool power_poll() {
    static unsigned held = 0;
    if (g_files_open > 0 && held < 120) { held++; return true; }       // (at most 2 s, in case a file is never closed)
    if (g_files_open <= 0) held = 0;
    return pmMainLoop();
}
// back to the menu the game was started from (or a reboot to the DSi menu).  No static destructors: the game's own
// threads still exist.
[[noreturn]] static void power_exit() { std::_Exit(0); }
