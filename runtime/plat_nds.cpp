// Nintendo DSi platform (devkitARM + libnds 2.0 / calico).  Based on the Diamond Rush DSi port's platform_nds.cpp.
//
// Video: the game's canvas is copied 1:1 into the centre of a double-buffered 16-bit bitmap on the top screen; the
// bottom screen stays black unless something goes wrong (then it shows the message).
// Audio: hw_audio on the 16 hardware sound channels; MIDI uses the SoundFont (nitro:/soundfont.sf2), ticked every 5 ms
// by its own thread.  Saves: <sd>/data/<GAME_DIR>/.  Data: packed in the .nds (NitroFS), else <sd>/<GAME_DIR>/.
#include <nds.h>
#include <fat.h>
#include <filesystem.h>
#include <calico.h>
#include <sys/stat.h>
#include <sys/iosupport.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <new>
#include <exception>
#include <stdexcept>
#include "plat.h"
#include "game_config.h"
#include "hw_audio.hpp"
#include "nds_power.hpp"

// ---------------------------------------------------------------- atomics (ARMv5TE has no exclusive load/store)
#define J2_ATOMIC_RMW(N, T, OP, RET_NEW)                                                     \
    extern "C" T __atomic_##N(volatile void* p, T v, int) {                                  \
        ArmIrqState st = armIrqLockByPsr(); T old = *(volatile T*)p; T nv = (T)(old OP v);    \
        *(volatile T*)p = nv; armIrqUnlockByPsr(st); return RET_NEW ? nv : old; }
J2_ATOMIC_RMW(fetch_add_4, unsigned, +, 0) J2_ATOMIC_RMW(fetch_sub_4, unsigned, -, 0)
J2_ATOMIC_RMW(add_fetch_4, unsigned, +, 1) J2_ATOMIC_RMW(sub_fetch_4, unsigned, -, 1)
J2_ATOMIC_RMW(fetch_and_4, unsigned, &, 0) J2_ATOMIC_RMW(fetch_or_4, unsigned, |, 0)
J2_ATOMIC_RMW(fetch_xor_4, unsigned, ^, 0)
J2_ATOMIC_RMW(fetch_add_1, unsigned char, +, 0) J2_ATOMIC_RMW(fetch_sub_1, unsigned char, -, 0)
J2_ATOMIC_RMW(fetch_add_2, unsigned short, +, 0) J2_ATOMIC_RMW(fetch_sub_2, unsigned short, -, 0)
#define J2_ATOMIC_XCHG(S, T)                                                                 \
    extern "C" T __atomic_exchange_##S(volatile void* p, T v, int) {                         \
        ArmIrqState st = armIrqLockByPsr(); T old = *(volatile T*)p; *(volatile T*)p = v;     \
        armIrqUnlockByPsr(st); return old; }                                                  \
    extern "C" bool __atomic_compare_exchange_##S(volatile void* p, void* expected, T desired, bool, int, int) { \
        ArmIrqState st = armIrqLockByPsr(); T cur = *(volatile T*)p; bool ok = cur == *(T*)expected;           \
        if (ok) *(volatile T*)p = desired; else *(T*)expected = cur; armIrqUnlockByPsr(st); return ok; }
J2_ATOMIC_XCHG(1, unsigned char) J2_ATOMIC_XCHG(2, unsigned short) J2_ATOMIC_XCHG(4, unsigned)

// main thread stack in main RAM (calico's crt0 moves it out of DTCM when asked for more)
extern "C" const unsigned __stacksize__ = 1u << 20;

namespace {
constexpr int SCR_W = 256, SCR_H = 192;
#ifndef GAME_DISPLAY_H
#define GAME_DISPLAY_H GAME_CANVAS_H                 // shown size on the top screen (scaled by the BG hardware)
#endif
constexpr int DISP_H = GAME_DISPLAY_H, DISP_W = GAME_CANVAS_W * GAME_DISPLAY_H / GAME_CANVAS_H;
constexpr int OX = (SCR_W - DISP_W) / 2, OY = (SCR_H - DISP_H) / 2;
#ifndef GAME_DUAL_SCREEN
static_assert(OX >= 0 && OY >= 0 && GAME_CANVAS_W <= 256 && GAME_CANVAS_H <= 256, "canvas larger than the DS screen");
#endif
// affine step per screen pixel (8.8 fixed), rounded up so the last screen line still lands inside the canvas
constexpr int SCALE = (GAME_CANVAS_H * 256 + DISP_H - 1) / DISP_H;

int g_bg = -1;
bool g_booting = true;                               // boot log on the bottom screen until the first frame
volatile bool g_frontB = false, g_flip = false;
// Page flip in the vertical-blank interrupt: the finished frame goes on screen at the first blank
// after it was copied, whatever the game is doing then.
void vblankFlip() {
    if (!g_flip) return;
    g_frontB = !g_frontB;
    REG_BG3CNT = (REG_BG3CNT & ~(31u << 8)) | ((g_frontB ? 8u : 0u) << 8);
    g_flip = false;
}
std::string g_data, g_save;

// ---------------------------------------------------------------- sound
struct NdsChannels : HwChannels {
    void start(int ch, const int16_t* data, uint32_t pnt, uint32_t len, bool loop, uint32_t timer, unsigned vol, unsigned pan) override {
        soundPreparePcm((unsigned)ch | SOUND_START, vol, pan, timer, loop ? SoundMode_Repeat : SoundMode_OneShot, SoundFmt_Pcm16, data, pnt, len);
    }
    void set_volume(int ch, unsigned vol) override { soundChSetVolume(ch, vol); }
    void set_pan(int ch, unsigned pan) override { soundChSetPan(ch, pan); }
    void set_timer(int ch, uint32_t timer) override { soundChSetTimer(ch, timer); }
    void stop(int ch) override { soundStop(1u << ch); }
    uint32_t active() override { return soundGetActiveChannels(); }
    void flush(const void* p, size_t n) override { DC_FlushRange(p, n); }
};
NdsChannels g_channels;
HwAudio* g_audio = nullptr;
Thread g_audioThread;
alignas(8) uint8_t g_audioStack[16 * 1024];
int audioThread(void*) {
    TickTask task;
    threadTimerStart(&task, 200);                    // 5 ms
    for (;;) { threadTimerWait(&task); g_audio->tick(5000); }
    return 0;
}

[[noreturn]] void halt(const char* msg) {
    printf("\n%s\n", msg);
    while (pmMainLoop()) swiWaitForVBlank();
    power_exit();
}
bool isDir(const std::string& p) { struct stat st; return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode); }
// newlib's mkdir doesn't check for an unknown device ("sd:" when only "fat:" is mounted) and crashes
static void safeMkdir(const char* p) { if (FindDevice(p) >= 0) mkdir(p, 0777); }
}  // namespace

#ifdef GAME_GPU
namespace jrt { void gpu_init(); void gpu_settle(); }
#endif
void plat_init() {
#if defined(GAME_GPU) && defined(GAME_DUAL_SCREEN)
    // both screens (a 256x384 canvas, gpu.cpp): the main engine shows the 3D engine's picture (BG0)
    // on one screen, alternating each frame, with a text console over it (BG1, bank E); the sub
    // engine shows the other half's capture: bank C as a bitmap background (BG3), bank D as a 4x3
    // grid of 64x64 bitmap sprites. Banks A-B hold the images as textures.
    videoSetMode(MODE_0_3D);
    vramSetBankA(VRAM_A_TEXTURE_SLOT0); vramSetBankB(VRAM_B_TEXTURE_SLOT1);
    vramSetBankC(VRAM_C_LCD); vramSetBankD(VRAM_D_LCD);
    memset((void*)VRAM_C, 0, 128 * 1024); memset((void*)VRAM_D, 0, 128 * 1024);
    vramSetBankC(VRAM_C_SUB_BG); vramSetBankD(VRAM_D_SUB_SPRITE);
    vramSetBankE(VRAM_E_MAIN_BG);
    lcdMainOnTop();
    videoSetModeSub(MODE_5_2D | DISPLAY_BG3_ACTIVE | DISPLAY_SPR_ACTIVE | DISPLAY_SPR_2D_BMP_256);
    REG_BG3CNT_SUB = BG_BMP16_256x256 | BG_BMP_BASE(0) | BG_PRIORITY(1);
    REG_BG3PA_SUB = 256; REG_BG3PB_SUB = 0; REG_BG3PC_SUB = 0; REG_BG3PD_SUB = 256;
    REG_BG3X_SUB = 0; REG_BG3Y_SUB = 0;
    for (int i = 0; i < 128; i++) { OAM_SUB[4 * i] = ATTR0_DISABLED; OAM_SUB[4 * i + 1] = 0; OAM_SUB[4 * i + 2] = 0; }
    for (int y = 0; y < 3; y++)
        for (int x = 0; x < 4; x++) {
            int i = y * 4 + x;
            OAM_SUB[4 * i] = ATTR0_BMP | ATTR0_SQUARE | (64 * y);
            OAM_SUB[4 * i + 1] = ATTR1_SIZE_64 | (64 * x);
            OAM_SUB[4 * i + 2] = ATTR2_ALPHA(15) | (8 * 32 * y) | (8 * x);
        }
    consoleInit(nullptr, 1, BgType_Text4bpp, BgSize_T_256x256, 8, 0, true, true);
    REG_BG0CNT = (REG_BG0CNT & ~3) | BG_PRIORITY(1);   // the 3D picture under the console
    jrt::gpu_init();
    REG_BG0CNT = (REG_BG0CNT & ~3) | BG_PRIORITY(1);
#elif defined(GAME_GPU)
    // top screen: the 3D engine on BG0 draws the game's screen (gpu.cpp), VRAM banks A-D hold its
    // images as textures; bottom screen: text console in bank H
    videoSetMode(MODE_0_3D);
    vramSetBankA(VRAM_A_TEXTURE_SLOT0); vramSetBankB(VRAM_B_TEXTURE_SLOT1);
    vramSetBankC(VRAM_C_TEXTURE_SLOT2); vramSetBankD(VRAM_D_TEXTURE_SLOT3);
#ifdef GAME_ON_BOTTOM
    lcdMainOnBottom();   // the game on the touch screen, the text console on the top screen
#else
    lcdMainOnTop();
#endif
    vramSetBankH(VRAM_H_SUB_BG);
    videoSetModeSub(MODE_0_2D);
    consoleInit(nullptr, 0, BgType_Text4bpp, BgSize_T_256x256, 8, 0, false, true);
    jrt::gpu_init();
#else
    // top screen: 16-bit bitmap on BG3, VRAM banks A / B as front and back buffer; bottom screen: text console
    videoSetMode(MODE_5_2D);
    vramSetBankA(VRAM_A_MAIN_BG_0x06000000);
    vramSetBankB(VRAM_B_MAIN_BG_0x06020000);
    lcdMainOnTop();
    g_bg = bgInit(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0);
    memset((void*)0x06000000, 0, 256 * 256 * 2 * 2);
    // the canvas sits at (0,0) of the bitmap; BG3's affine matrix scales it (nearest neighbour, no filtering)
    // and places it at (OX,OY). Outside the canvas: black bitmap pixels or, left/top of it, the black backdrop.
    BG_PALETTE[0] = 0;
    REG_BG3PA = SCALE; REG_BG3PB = 0; REG_BG3PC = 0; REG_BG3PD = SCALE;
    REG_BG3X = -OX * SCALE; REG_BG3Y = -OY * SCALE;
    irqSet(IRQ_VBLANK, vblankFlip);
    irqEnable(IRQ_VBLANK);
    consoleDemoInit();
#endif
    consoleDebugInit(DebugDevice_NULL);
    defaultExceptionHandler();                       // a crash shows its registers instead of two black screens
    std::set_terminate([] { halt("Fatal error: unhandled C++\nexception (std::terminate)."); });
    printf(GAME_TITLE " (%s mode)\n", isDSiMode() ? "DSi" : "DS");
#ifdef GAME_DSI_ONLY
    if (!isDSiMode()) halt("This port runs on a DSi only\n(DSi mode, not DS mode).");
#endif
    // C++ exceptions carry the game's Java exceptions: check that unwinding works before relying on it
    bool ehOk = false;
    try { throw std::runtime_error("x"); } catch (const std::exception&) { ehOk = true; }
    printf("exceptions: %s\n", ehOk ? "ok" : "BROKEN");

    // DSi: run the CPU at 133 MHz when the loader left it at 67 MHz
    if (isDSiMode()) {
        unsigned clk = REG_SCFG_CLK, ext = REG_SCFG_EXT;
        if (!(clk & SCFG_CLK_CPU_134MHz) && (ext & (1u << 31))) {
            REG_SCFG_CLK = clk | SCFG_CLK_CPU_134MHz;
            for (volatile int i = 0; i < 16; i++) {}
        }
    }

    // storage: the DSi's SD slot ("sd:") and/or a flashcart's microSD ("fat:")
    printf("sd...\n");
    bool fatOk = fatInitDefault();
    printf("sd: %s\nnitrofs...\n", fatOk ? "ok" : "none");
    if (nitroFSInit(nullptr) && isDir("nitro:/res")) g_data = "nitro:";
    else for (const char* d : {"sd:/" GAME_DIR, "fat:/" GAME_DIR, "/" GAME_DIR}) if (fatOk && isDir(std::string(d) + "/res")) { g_data = d; break; }
    printf("data: %s\n", g_data.c_str());
    if (g_data.empty()) halt("Can't find the game data.\nThe loader didn't pass the .nds\npath (NitroFS). Copy the\n'" GAME_DIR "' folder to the root\nof the SD card.");
    for (const char* d : {"sd:/data", "fat:/data", "/data"}) {
        if (!fatOk) break;
        if (FindDevice(d) < 0) continue;
        safeMkdir(d);
        if (isDir(d)) { g_save = std::string(d) + "/" GAME_DIR; safeMkdir(g_save.c_str()); break; }
    }
    if (g_save.empty()) { printf("No SD card access:\nprogress is not saved.\n"); g_save = "nitro:/nosave"; }

    printf("saves: %s\nsound...\n", g_save.c_str());
    soundInit();
    soundPowerOn();
    soundSetAutoUpdate(true);
    static HwAudio audio(&g_channels);
    bool sf = false;
    try {
        if (isDSiMode())   // 4 MB DS mode has no room for the 2 MB bank next to the game
        sf = audio.load_bank((g_data + "/soundfont.bnk").c_str());
        if (!sf && isDSiMode()) sf = audio.load_soundfont((g_data + "/soundfont.sf2").c_str());   // slow: converts on the DSi
    } catch (const std::bad_alloc&) {}
    if (!sf) printf("No soundfont: music is off.\n");
    printf("soundfont: %s\n", sf ? "ok" : "none");
    g_audio = &audio;
    threadPrepare(&g_audioThread, audioThread, nullptr, g_audioStack + sizeof g_audioStack, MAIN_THREAD_PRIO - 4);
    threadStart(&g_audioThread);
    power_init();
#if defined(GAME_GPU) && defined(GAME_DUAL_SCREEN)
    static PmEventCookie gpuCookie;                  // the lid may close between any two frames
    pmAddEventHandler(&gpuCookie, [](void*, PmEvent e) { if (e == PmEvent_OnSleep) jrt::gpu_settle(); }, nullptr);
#endif
    printf("starting game...\n");
}

#ifdef JRT_PROFILE
uint32_t g_jprof[JP_N];
#endif
uint32_t plat_ticks() { return (uint32_t)tickGetCount(); }
uint32_t plat_tick_hz() { return TICK_FREQ; }
// ticks * 1000 / TICK_FREQ without a 64-bit division (games call currentTimeMillis() a lot):
// a 32.32 multiply (the constant rounded up: at most 8 ppm fast)
uint32_t plat_millis() {
    constexpr uint64_t K = (1000ull << 32) / TICK_FREQ + 1;
    uint64_t t = tickGetCount();
    uint64_t lo = (t & 0xffffffffu) * K, hi = (t >> 32) * K;
    return (uint32_t)((hi + (lo >> 32)));
}
int plat_cpu_mhz() { return isDSiMode() ? ((REG_SCFG_CLK & SCFG_CLK_CPU_134MHz) ? 133 : 67) : 67; }
void plat_perf_text(const char* t) {
    if (!t) { consoleClear(); return; }
    // each line padded to the screen width (32 columns) without wrapping, so old text never shows through
    static char out[24 * 33 + 1];
    int o = 0, row = 0;
    while (*t && row < 23) {
        int col = 0;
        for (; *t && *t != '\n'; t++) if (col < 31) { out[o++] = *t; col++; }
        if (*t) t++;
        while (col < 31) { out[o++] = ' '; col++; }
        out[o++] = '\n'; row++;
    }
    for (; row < 23; row++) { for (int c = 0; c < 31; c++) out[o++] = ' '; out[o++] = '\n'; }
    out[o] = 0;
    printf("\x1b[0;0H%s", out);
}

#ifdef GAME_DUAL_SCREEN
namespace jrt { void gpu_poll(); void trc(int k); }
#endif
void plat_wait_frame() {
    if (!power_poll()) power_exit();                 // lid closed: sleeps in here; power button: quit
    { JPROF(JP_VBLANK); perf_wait_begin(); swiWaitForVBlank(); perf_wait_end(); }
#ifdef GAME_DUAL_SCREEN
#ifdef J2_TRACE
    jrt::trc(7);
#endif
    jrt::gpu_poll();                                 // the bottom half, once the top one is on
#endif
}

void plat_poll() { if (!power_poll()) power_exit(); }
#ifdef GAME_DUAL_SCREEN
// (two screens: the bottom half goes to the 3D engine as soon as the top one is on, also while the
// game sleeps, or it would miss its vblank)
void plat_idle_ms(int ms) {
    if (ms <= 0) return;
    const uint32_t per = plat_tick_hz() / 1000, end = plat_ticks() + (uint32_t)ms * per;
    for (;;) {
        perf_wait_end(); jrt::gpu_poll(); perf_wait_begin();
        int32_t left = (int32_t)(end - plat_ticks());
        if (left <= 0) break;
        threadSleep((u32)std::min<int32_t>(left / per + 1, 1) * 1000);
    }
    perf_wait_end();
}
#else
void plat_idle_ms(int ms) { if (ms > 0) { perf_wait_begin(); threadSleep((u32)ms * 1000); perf_wait_end(); } }
#endif

#ifdef GAME_GPU
namespace jrt { void plat_gpu_frame() {
#ifndef JRT_PROFILE
    if (g_booting) { g_booting = false; consoleClear(); }
#else
    g_booting = false;
#endif
} }
#endif
void plat_present(const uint16_t* px, int w, int h) {
    // The last frame is still waiting for its vertical blank: the game draws faster than 60 fps, so wait.
    if (g_flip) { JPROF(JP_VBLANK); perf_wait_begin(); swiWaitForVBlank(); perf_wait_end(); }
    JPROF(JP_PRESENT);
    // Into the buffer that is not on screen, by DMA (every canvas pixel has bit 15, the bitmap's
    // opaque bit, set); the vblank interrupt shows it.
    uint16_t* back = (uint16_t*)(g_frontB ? 0x06000000 : 0x06020000);
    if (h > 256) h = 256;
    DC_FlushRange(px, (u32)w * h * 2);
    if (w == 256) dmaCopyWords(3, px, back, (u32)w * h * 2);
    else for (int y = 0; y < h; y++) dmaCopyWords(3, px + y * w, back + y * 256, (u32)w * 2);
    g_flip = true;
#ifndef JRT_PROFILE
    if (g_booting) { g_booting = false; consoleClear(); }
#else
    g_booting = false;
#endif                                              // first frame: the bottom screen goes black
}

#ifdef J2_TESTKEYS
volatile unsigned g_test_touch = 0;   // test builds: the touch screen pressed at x | y << 8 (| 1 << 16)
#endif
bool plat_touch_xy(int* x, int* y) {
#ifdef J2_TESTKEYS
    if (unsigned p = g_test_touch) { *x = p & 255; *y = p >> 8 & 255; } else
#endif
    {
    if (!(keysHeld() & KEY_TOUCH)) return false;
    touchPosition t; touchRead(&t); *x = t.px; *y = t.py;
    }
#if defined(GAME_DUAL_SCREEN) && !defined(GAME_ON_BOTTOM)
#ifdef GAME_SIDEWAYS
    { int px = *x; *x = 192 + *y; *y = 255 - px; }   // turned a quarter to the left: the touch screen is the right half
#else
    *y += 192;   // the touch screen shows the lower half of the tall canvas
#endif
#endif
    return true;
}
#ifdef J2_TESTKEYS
namespace jrt { volatile unsigned g_test_shown_ = 0; }
volatile unsigned g_test_held = 0, g_test_shown = 0;   // test builds: buttons held / frames sent (the debugger)
#endif
uint32_t plat_keys() { scanKeys(); uint32_t h = keysHeld();
#ifdef J2_TESTKEYS
    h |= g_test_held;
#endif
#ifdef J2_TESTKEYS
    if (g_test_touch) h |= KEY_TOUCH;
#endif
    return (h & 0xFFF) | (h & KEY_TOUCH ? PK_TOUCH : 0); }   // (libnds KEY_TOUCH is bit 14)

bool plat_read_file(const std::string& path, std::vector<uint8_t>& out) {
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return false;
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    out.resize(n > 0 ? n : 0);
    size_t r = n > 0 ? fread(out.data(), 1, n, f) : 0;
    fclose(f);
    return r == (size_t)(n > 0 ? n : 0);
}
bool plat_write_file(const std::string& path, const std::vector<uint8_t>& d) {
    std::string tmp = path + ".tmp";                 // write, then replace: a power cut never leaves half a save
    FILE* f = fopen(tmp.c_str(), "wb");
    if (!f) return false;
    bool ok = d.empty() || fwrite(d.data(), 1, d.size(), f) == d.size();
    ok = fclose(f) == 0 && ok;
    if (!ok) { remove(tmp.c_str()); return false; }
    remove(path.c_str());
    return rename(tmp.c_str(), path.c_str()) == 0;
}
bool plat_delete_file(const std::string& path) { return remove(path.c_str()) == 0; }
std::string plat_save_dir() { return g_save; }
std::vector<std::string> plat_resource_dirs() { return {g_data + "/res"}; }
void plat_fatal(const char* msg) { halt(msg); }
void plat_exit() { power_exit(); }
#ifdef JRT_LOGALL
void plat_log(const char* m) { printf("%s\n", m); }   // debug builds: keep logging on the bottom screen
#else
void plat_log(const char* m) { if (g_booting) printf("%s\n", m); }
#endif
HwAudio* plat_audio() { return g_audio; }

namespace jrt { int run_midlet(); }
int main(int, char**) {
    try { return jrt::run_midlet(); }
    catch (const std::bad_alloc&) { halt("Out of memory."); }
    catch (const std::exception& e) { static char b[160]; snprintf(b, sizeof b, "Fatal error:\n%s", e.what()); halt(b); }
    catch (...) { halt("Fatal error: unknown C++ exception."); }
}
