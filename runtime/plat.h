// Platform layer: the DSi (plat_nds.cpp) or a headless PC build for testing (plat_host.cpp).
#pragma once
#include <stdint.h>
#include <string>
#include <vector>

// DS buttons (same bits as libnds KEY_*)
enum {
    PK_A = 1 << 0, PK_B = 1 << 1, PK_SELECT = 1 << 2, PK_START = 1 << 3,
    PK_RIGHT = 1 << 4, PK_LEFT = 1 << 5, PK_UP = 1 << 6, PK_DOWN = 1 << 7,
    PK_R = 1 << 8, PK_L = 1 << 9, PK_X = 1 << 10, PK_Y = 1 << 11, PK_TOUCH = 1 << 12,
};

void plat_init();
uint32_t plat_millis();
void plat_wait_frame();                 // wait for the next vertical blank
void plat_poll();                       // lid / power button
void plat_idle_ms(int ms);              // sleep for a few milliseconds
void plat_present(const uint16_t* px, int w, int h);  // show the canvas (BGR555)
uint32_t plat_keys();                   // buttons held now
bool plat_touch_xy(int* x, int* y);     // touch screen held now, and where (bottom screen pixels)
bool plat_read_file(const std::string& path, std::vector<uint8_t>& out);
bool plat_write_file(const std::string& path, const std::vector<uint8_t>& data);
bool plat_delete_file(const std::string& path);
std::string plat_save_dir();           // folder for RecordStore files, created if needed
std::vector<std::string> plat_resource_dirs();
[[noreturn]] void plat_fatal(const char* msg);
[[noreturn]] void plat_exit();
void plat_log(const char* msg);

// audio: the MIDP players run on hw_audio (the DS sound channel model); null = no sound
class HwAudio;
HwAudio* plat_audio();

uint32_t plat_ticks();                 // free-running counter, plat_tick_hz() per second
uint32_t plat_tick_hz();
// Timing readout on the bottom screen (touch the screen to show / hide it): measured with the
// hardware timer on the device itself.
void perf_wait_begin();                // the game waits (vblank, sleep): not counted as its work
void perf_wait_end();
void plat_perf_text(const char* text); // null: clear the readout
int plat_cpu_mhz();                    // 0: unknown
extern uint32_t g_gpuPerf[4];          // GAME_GPU: commands sent, texture bytes uploaded, frames over the hardware limit, game ticks shown

// Profiling build (-DJRT_PROFILE): time spent per drawing call kind, printed on the bottom screen.
#ifdef JRT_PROFILE
enum { JP_REGION, JP_IMAGE, JP_TRI, JP_ARC, JP_POLY, JP_RGB, JP_RECT, JP_TEXT, JP_PRESENT, JP_VBLANK, JP_N };
extern uint32_t g_jprof[JP_N];
struct JProfScope { int i; uint32_t t; JProfScope(int i) : i(i), t(plat_ticks()) {} ~JProfScope() { g_jprof[i] += plat_ticks() - t; } };
#define JPROF(i) JProfScope jprof_scope_(i)
#else
#define JPROF(i)
#endif

// Hot drawing code: in the ARM9's ITCM on the DSi (no main-RAM instruction fetches).
#ifdef ARM9
#define JRT_HOT __attribute__((section(".itcm"), long_call, noinline))
#else
#define JRT_HOT
#endif
