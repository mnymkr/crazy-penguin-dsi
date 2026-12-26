// jrt core: objects, strings, exceptions, arrays, and the MIDlet main loop.
#include "midp.h"
#include "plat.h"
#include "game_config.h"
#include <stdio.h>
#include <stdlib.h>
#include <map>

void jrt_tone_tick();

#ifndef ARM9
void plat_host_add_ms(int ms);   // PC test build: pretend painting took this long
#endif
#ifdef JRT_DBG
extern uint32_t g_dbgT[4];
#endif
#ifdef GAME_TOUCH_KEY
bool game_touch_active();   // in the game (Tower Bloxx: patches/apply.py step 7)
#endif
#ifdef GAME_TOUCH_HOOK
void game_touch(int phase, int x, int y);   // in the game (Crazy Penguin: touch.cpp); phase 0 down, 1 held, 2 up
#endif
namespace jrt {

bool JObject::isA(const char* n) const { return streq(n, "java/lang/Object"); }

jref JObject::toString() {
    char b[96];
    snprintf(b, sizeof b, "%s@%x", jclass(), (unsigned)(uintptr_t)this);
    return jstr(b);
}

static const char* const kThrowParents[][2] = {
    {"java/lang/NullPointerException", "java/lang/RuntimeException"},
    {"java/lang/ArrayIndexOutOfBoundsException", "java/lang/IndexOutOfBoundsException"},
    {"java/lang/StringIndexOutOfBoundsException", "java/lang/IndexOutOfBoundsException"},
    {"java/lang/IndexOutOfBoundsException", "java/lang/RuntimeException"},
    {"java/lang/ArithmeticException", "java/lang/RuntimeException"},
    {"java/lang/ClassCastException", "java/lang/RuntimeException"},
    {"java/lang/NegativeArraySizeException", "java/lang/RuntimeException"},
    {"java/lang/IllegalArgumentException", "java/lang/RuntimeException"},
    {"java/lang/IllegalStateException", "java/lang/RuntimeException"},
    {"java/lang/RuntimeException", "java/lang/Exception"},
    {"java/io/IOException", "java/lang/Exception"},
    {"java/io/EOFException", "java/io/IOException"},
    {"java/lang/InterruptedException", "java/lang/Exception"},
    {"javax/microedition/rms/RecordStoreException", "java/lang/Exception"},
    {"javax/microedition/rms/RecordStoreNotFoundException", "javax/microedition/rms/RecordStoreException"},
    {"javax/microedition/rms/InvalidRecordIDException", "javax/microedition/rms/RecordStoreException"},
    {"javax/microedition/rms/RecordStoreNotOpenException", "javax/microedition/rms/RecordStoreException"},
    {"javax/microedition/media/MediaException", "java/lang/Exception"},
    {"java/lang/Exception", "java/lang/Throwable"},
    {"java/lang/Error", "java/lang/Throwable"},
    {"java/lang/OutOfMemoryError", "java/lang/Error"},
    {"javax/microedition/io/ConnectionNotFoundException", "java/io/IOException"},
    {"java/io/UnsupportedEncodingException", "java/io/IOException"},
    {"java/lang/ClassNotFoundException", "java/lang/Exception"},
    {"java/lang/NumberFormatException", "java/lang/IllegalArgumentException"},
    {"java/util/NoSuchElementException", "java/lang/RuntimeException"},
    {"java/lang/NoClassDefFoundError", "java/lang/Error"},
    {"java/lang/Throwable", "java/lang/Object"},
};

bool JThrowable::isA(const char* n) const {
    const char* c = name;
    while (c) {
        if (streq(c, n)) return true;
        const char* next = nullptr;
        for (auto& p : kThrowParents)
            if (streq(p[0], c)) { next = p[1]; break; }
        if (!next) next = streq(c, "java/lang/Object") ? nullptr : "java/lang/Exception";
        c = next;
    }
    return false;
}

void throwNew(const char* cls, const char* msg) {
#ifdef JRT_NPEADDR
    if (!strcmp(cls, "java/lang/IllegalArgumentException")) printf("IAE at %p\n", __builtin_return_address(0));
#endif
    throw JavaThrow{jref(new JThrowable(cls, msg))}; }
#ifdef JRT_NPEADDR
__attribute__((noinline)) void throwNPEAt() {
    char b[32]; snprintf(b, sizeof b, "at %p", __builtin_return_address(0)); printf("NPE %s\n", b);
    throwNew("java/lang/NullPointerException", b);
}
#endif
void athrow(const jref& t) { throw JavaThrow{jref(nn(t))}; }
void throwIndex(int32_t i) {
    char b[32];
    snprintf(b, sizeof b, "%ld", (long)i);
    throwNew("java/lang/ArrayIndexOutOfBoundsException", b);
}

bool instanceOf(const jref& o, const char* cls) { return o && o->isA(cls); }
void checkcast(const jref& o, const char* cls) {
    if (o && !o->isA(cls)) throwNew("java/lang/ClassCastException", cls);
}

jref multiNewArray(const char* sig, int ndims, const int32_t* dims) {
    // sig like "[[I"; build nested arrays
    const char* inner = sig + 1;
    int32_t n = dims[0];
    if (ndims == 1) {
        switch (*inner) {
        case 'I': return newArray<int32_t>(n, sig);
        case 'B': case 'Z': return newArray<int8_t>(n, sig);
        case 'C': return newArray<uint16_t>(n, sig);
        case 'S': return newArray<int16_t>(n, sig);
        case 'J': return newArray<int64_t>(n, sig);
        case 'F': return newArray<float>(n, sig);
        case 'D': return newArray<double>(n, sig);
        default: return newArray<jref>(n, sig);
        }
    }
    jref a = newArray<jref>(n, sig);
    for (int32_t k = 0; k < n; k++) aputref(a, k, multiNewArray(inner, ndims - 1, dims + 1));
    return a;
}

// ---- strings
int32_t JString::equals(jref o) { return o && o->isA("java/lang/String") && ((JString*)o.get())->s == s; }
int32_t JString::hashCode() {
    int32_t h = 0;
    for (char16_t c : s) h = (int32_t)((uint32_t)h * 31u + c);
    return h;
}
jref literal(const char16_t* s) {
    static std::map<std::u16string, jref>* pool = new std::map<std::u16string, jref>();
    auto it = pool->find(s);
    if (it != pool->end()) return it->second;
    jref r(new JString(s));
    (*pool)[s] = r;
    return r;
}
jref jstr(const std::u16string& s) { return jref(new JString(s)); }
jref jstr(const char* s) {
    std::u16string u;
    while (*s) u += (char16_t)(unsigned char)*s++;
    return jstr(u);
}
std::u16string& sval(const jref& s) { return ((JString*)nn(s))->s; }
std::string utf8(const jref& s) {
    std::string o;
    for (char16_t c : sval(s)) o += (c < 128) ? (char)c : '?';
    return o;
}

jref classObject(const char* name) {
    JClass* c = new JClass();
    c->name = name;
    return jref(c);
}

jref newObject(const char* cls) {
    if (streq(cls, "java/lang/String")) return jref(new JString());
    if (streq(cls, "java/lang/StringBuffer")) return jref(new JStringBuffer());
    if (streq(cls, "java/util/Vector")) return jref(new JVector());
    if (streq(cls, "java/util/Hashtable")) return jref(new JHashtable());
    if (streq(cls, "java/util/Random")) return jref(new JRandom());
    if (streq(cls, "java/lang/Thread")) return jref(new JThread());
    if (streq(cls, "java/lang/Object")) return jref(new JObject());
    if (streq(cls, "javax/microedition/lcdui/Command")) return jref(new JCommand());
    if (jref o = newObject2(cls)) return o;
    if (strstr(cls, "Exception") || strstr(cls, "Error") || strstr(cls, "Throwable")) {
        return jref(new JThrowable(cls));
    }
    char b[160];
    snprintf(b, sizeof b, "new %s: not supported by the runtime", cls);
    plat_fatal(b);
}

// ---------------------------------------------------------------- main loop
jref g_current;
bool g_repaint = false;
static jref g_midlet;
static jref g_thread;
static std::vector<uint16_t> g_canvas;
static jref g_screenGfx;
static bool g_present = false;
static int g_pumpDepth = 0, g_paintDepth = 0;   // inside pump() / inside a paint()
#ifdef JRT_PROFILE
static uint32_t g_presents = 0;
// Canvas games: per tick, "busy" = the game's logic + paint, from the end of its last wait to the
// start of the next one (the time left of its frame time is spent waiting in yield/sleep).
static uint32_t g_paintMax, g_paintSum, g_paintN, g_busyMax, g_busySum, g_busyN, g_idleEndAt;
static bool g_tickOpen;
static void profIdleEnter() { if (g_tickOpen) { uint32_t b = millis() - g_idleEndAt; if (b > g_busyMax) g_busyMax = b; g_busySum += b; g_busyN++; g_tickOpen = false; } }
static void profIdleExit() { g_idleEndAt = millis(); }
static void profReport() {
    static uint32_t t0 = plat_ticks(), last = millis();
    if (millis() - last < 2000) return;
    uint32_t dt = plat_ticks() - t0;
    static const char* nm[JP_N] = {"drawRegion", "drawImage", "fillTri", "fillArc", "fillPoly", "drawRGB", "fillRect", "drawString", "present", "vblank"};
    uint32_t n = g_paintN ? g_paintN : 1, bn = g_busyN ? g_busyN : 1;
    printf("\x1b[0;0Hframes %lu/2s paint %lu/%lums  \nbusy (logic+paint) %lu/%lums  \n", (unsigned long)g_paintN, (unsigned long)(g_paintSum / n), (unsigned long)g_paintMax, (unsigned long)(g_busySum / bn), (unsigned long)g_busyMax);
    for (int i = 0; i < JP_N; i++) { printf("%-10s %5luus/f \n", nm[i], (unsigned long)(g_jprof[i] * 1000000ull / plat_tick_hz() / n)); g_jprof[i] = 0; }
#ifdef GAME_GPU
    { extern uint32_t g_gpuStats[8];
      printf("gpu cmds %lu quads %lu /f  \nupload %luKB %luus flat %lu retry %lu  \n", (unsigned long)(g_gpuStats[0] / n), (unsigned long)(g_gpuStats[1] / n), (unsigned long)(g_gpuStats[2] >> 10), (unsigned long)(g_gpuStats[4] * 1000000ull / plat_tick_hz()), (unsigned long)g_gpuStats[3], (unsigned long)g_gpuStats[5]);
      memset(g_gpuStats, 0, sizeof g_gpuStats); }
#endif
    g_paintMax = g_paintSum = g_paintN = g_busyMax = g_busySum = g_busyN = 0;
    t0 = plat_ticks(); last = millis();
}
#endif
// ---------------------------------------------------------------- timing readout (touch screen)
// Per second, on the device's own timer: frames shown, and where each frame's time went: the game's
// logic (and sound), its draw calls (paint), sending the frame to the screen, and waiting (vblank,
// sleep, or a game's own wait loop on yield()).
namespace perf {
#ifdef JRT_PERF_ON
static bool on = true;    // test builds: shown from the start
#else
static bool on = false;
#endif
static uint32_t t0, frames, waitT, paintT, presT, maxGap, lastPresent, waitStart;
static int waitDepth = 0;
static uint32_t yieldEnd; static bool paintedSinceYield = true;
static void report() {
    uint32_t now = plat_ticks(), hz = plat_tick_hz(), dt = now - t0;
    if (dt < hz) return;
    static char b[640];
    uint32_t n = frames ? frames : 1;
    auto ms10 = [&](uint32_t ticks) { return (unsigned)((uint64_t)ticks * 10000 / hz / n); };   // 0.1 ms per frame
    uint32_t used = waitT + paintT + presT, logic = dt > used ? dt - used : 0;
    unsigned fps10 = (unsigned)((uint64_t)frames * 10 * hz / dt), fr = ms10(dt), mx = (unsigned)((uint64_t)maxGap * 1000 / hz);
    unsigned lg = ms10(logic), pt = ms10(paintT), ps = ms10(presT), wt = ms10(waitT);
    int mhz = plat_cpu_mhz();
    int k = snprintf(b, sizeof b,
        "Timing (touch screen to hide)  \n"
        "CPU clock: %s     \n\n"
        "fps %u.%u  frame %u.%u ms      \n"
        "slowest frame %u ms            \n\n"
        "per frame:                     \n"
        " game logic+sound %3u.%u ms     \n"
        " game draw calls  %3u.%u ms     \n"
        " send to screen   %3u.%u ms     \n"
        " waiting (free)   %3u.%u ms     \n",
        mhz == 133 ? "133 MHz" : mhz == 67 ? "67 MHz (slow!)" : "?",
        fps10 / 10, fps10 % 10, fr / 10, fr % 10, mx, lg / 10, lg % 10, pt / 10, pt % 10, ps / 10, ps % 10, wt / 10, wt % 10);
#ifdef GAME_GPU
    {   unsigned tk10 = (unsigned)((uint64_t)g_gpuPerf[3] * 10 * hz / dt);
        k += snprintf(b + k, sizeof b - k, "\ngame speed %u.%u ticks/s       \n3D: %lu draws/frame         \n    %lu KB new textures/s  \n    %lu frames over the limit \n",
                      tk10 / 10, tk10 % 10, (unsigned long)(g_gpuPerf[0] / n), (unsigned long)(g_gpuPerf[1] >> 10), (unsigned long)g_gpuPerf[2]); }
#ifdef JRT_DBG
    { k += snprintf(b + k, sizeof b - k, "dbg %u %u %u %u\n", ms10(g_dbgT[0]), ms10(g_dbgT[1]), ms10(g_dbgT[2]), ms10(g_dbgT[3])); g_dbgT[0] = g_dbgT[1] = g_dbgT[2] = g_dbgT[3] = 0; }
#endif
    g_gpuPerf[0] = g_gpuPerf[1] = g_gpuPerf[2] = g_gpuPerf[3] = 0;
#endif
    if (on) plat_perf_text(b);
    t0 = now; frames = waitT = paintT = presT = maxGap = 0;
}
static void toggle() {
    on = !on;
    plat_perf_text(nullptr);
    t0 = plat_ticks(); frames = waitT = paintT = presT = maxGap = 0;
}
}  // namespace perf
void perfWaitBegin() { if (perf::waitDepth++ == 0) perf::waitStart = plat_ticks(); }
void perfWaitEnd() { if (--perf::waitDepth == 0) perf::waitT += plat_ticks() - perf::waitStart; }

static uint32_t g_prevKeys = 0;
static uint32_t g_repeatAt[16];

uint32_t millis() { return plat_millis(); }
uint32_t g_tickStart, g_tickPeriod;   // a game tick: the end of its wait, and the time between two (plat ticks)

// One real thread: the first one whose runnable is a Canvas runs the game loop. Any other thread
// (loading, network, SMS) runs to its end at once, inside start().
void startThread(const jref& t) {
    jref r = ((JThread*)t.get())->runnable;
    if (!r) r = t;
#ifdef GAME_MIDLET_THREAD
    // the MIDlet itself runs the game loop (Tower Bloxx): it starts after startApp returns
    if (!g_thread && r->isA("javax/microedition/midlet/MIDlet")) { g_thread = t; return; }
#endif
    if (!g_thread && r->isA("javax/microedition/lcdui/Canvas")) { g_thread = t; return; }
    try { r->run(); } catch (JavaThrow&) { plat_log("thread ended with an exception"); }
}

static void fireCommand(int wantType) {
    JDisplayable* d = (JDisplayable*)g_current.get();
    if (!d || !d->listener) return;
    for (auto& c : d->commands) {
        JCommand* cmd = (JCommand*)c.get();
        bool backish = cmd->type == 2 || cmd->type == 3 || cmd->type == 6 || cmd->type == 7;
        if ((wantType == 2) == backish) {
            jref keep = c;
            d->listener->commandAction(keep, g_current);
            return;
        }
    }
}

// a key from the game's touch code (GAME_TOUCH_HOOK): to the shown canvas, as a key press or release
void jrt_touch_key(int code, bool down) {
    JObject* c = g_current.get();
    if (!c) return;
    if (down) c->keyPressed(code); else c->keyReleased(code);
}

static void pollInput() {
    uint32_t k = plat_keys();
#ifdef GAME_TOUCH_KEY
    {   // the game's touch key: a touch during play presses it (game_touch_active() decides)
        static bool held = false;
        JObject* c = g_current.get();
        if ((k & PK_TOUCH) && !(g_prevKeys & PK_TOUCH) && c && ::game_touch_active()) { held = true; c->keyPressed(GAME_TOUCH_KEY); }
        else if (!(k & PK_TOUCH) && held) { held = false; if (c) c->keyReleased(GAME_TOUCH_KEY); }
    }
#elif defined(GAME_TOUCH_HOOK)
    {   // the game reads the touch screen itself (where, not only whether)
        static int lx = 0, ly = 0;
        int x, y;
        bool t = (k & PK_TOUCH) && plat_touch_xy(&x, &y);
        if (t) { ::game_touch((g_prevKeys & PK_TOUCH) ? 1 : 0, x, y); lx = x; ly = y; }
        else if (g_prevKeys & PK_TOUCH) ::game_touch(2, lx, ly);
        if (!t) k &= ~PK_TOUCH;
    }
#else
    if ((k & PK_TOUCH) && !(g_prevKeys & PK_TOUCH)) perf::toggle();
#endif
    uint32_t now = millis();
    uint32_t down = k & ~g_prevKeys, up = g_prevKeys & ~k;
    JObject* cv = g_current.get();
    for (int b = 0; b < 16; b++) {
        uint32_t bit = 1u << b;
        const JrtKeyMap* km = nullptr;
        for (const JrtKeyMap& m : kKeyMap) if (m.button == bit) { km = &m; break; }
        if (!km || !cv) continue;
        if (down & bit) {
            g_repeatAt[b] = now + 400;
            if (km->command) fireCommand(km->command);
            else cv->keyPressed(km->code);
        } else if (up & bit) {
            if (!km->command) cv->keyReleased(km->code);
        } else if ((k & bit) && !km->command && (int32_t)(now - g_repeatAt[b]) >= 0) {
            g_repeatAt[b] = now + 100;
            cv->keyRepeated(km->code);
        }
    }
    g_prevKeys = k;
}

static void ensureScreen();
static void presented(uint32_t t, uint32_t w);
static void present() {
    uint32_t t = plat_ticks(), w = perf::waitT;
#ifdef GAME_GPU
    gpu_present();
#else
    plat_present(g_canvas.data(), GAME_CANVAS_W, GAME_CANVAS_H);
#endif
    presented(t, w);
}
static void presented(uint32_t t, uint32_t w) {
#if defined(J2_TESTKEYS) && defined(ARM9)
    { extern volatile unsigned g_test_shown_; g_test_shown_ = g_test_shown_ + 1; }
#endif
    uint32_t e = plat_ticks();
    perf::presT += (e - t) - (perf::waitT - w);   // waits inside are counted as waiting
    if (perf::frames && e - perf::lastPresent > perf::maxGap) perf::maxGap = e - perf::lastPresent;
    perf::lastPresent = e; perf::frames++;
    perf::report();
}
static void doPaint() {
    if (!g_current) return;
    ensureScreen();
    ((JGraphics*)g_screenGfx.get())->reset();
#ifdef JRT_PROFILE
    uint32_t t0 = millis();
#endif
    g_paintDepth++;
    uint32_t pt0 = plat_ticks();
    try { g_current->paint(g_screenGfx); } catch (...) { g_paintDepth--; throw; }
    perf::paintT += plat_ticks() - pt0;
    perf::paintedSinceYield = true;
    g_paintDepth--;
#ifdef JRT_SLOWPAINT
    { uint32_t t = millis(); while (millis() - t < JRT_SLOWPAINT) {} }   // test build: paint slower than the frame time
#endif
#ifndef ARM9
    { static int slow = getenv("JRT_PAINT_MS") ? atoi(getenv("JRT_PAINT_MS")) : 0; if (slow) ::plat_host_add_ms(slow); }
#endif
#ifdef JRT_PROFILE
    {   uint32_t dt = millis() - t0; if (dt > g_paintMax) g_paintMax = dt; g_paintSum += dt; g_paintN++; g_tickOpen = true;
        profReport(); }
#endif
    g_present = true;
}

static void ensureScreen() {
    if (!g_screenGfx) {
        g_canvas.assign(GAME_CANVAS_W * GAME_CANVAS_H, 0x8000);
        JGraphics* g = new JGraphics();
        g->dst = g_canvas.data();
        g->w = GAME_CANVAS_W;
        g->h = GAME_CANVAS_H;
#ifdef GAME_GPU
        g->gpu = true;
#endif
        g_screenGfx = jref(g);
    }
}
jref gameCanvasGraphics() {
    ensureScreen();
    JGraphics* g = new JGraphics();
    g->dst = g_canvas.data(); g->w = GAME_CANVAS_W; g->h = GAME_CANVAS_H;
#ifdef GAME_GPU
    g->gpu = true;
#endif
    g->reset();
    return jref(g);
}
// The game draws into the screen buffer itself; show it at the next vblank (sleep/yield), or now if
// the frame before it was never shown.
void gameCanvasFlush() {
#ifdef JRT_PROFILE
    {   static uint32_t t0 = plat_ticks(), n = 0, tl = plat_ticks(), mx = 0; n++;
        { uint32_t t = plat_ticks(); if (t - tl > mx) mx = t - tl; tl = t; }
        uint32_t dt = plat_ticks() - t0;
        if (dt >= plat_tick_hz() * 2) {
            static const char* nm[JP_N] = {"drawRegion", "drawImage", "fillTri", "fillArc", "fillPoly", "drawRGB", "fillRect", "drawString", "present", "vblank"};
            uint32_t sum = 0;
            printf("\x1b[0;0Hfps %lu.%lu  frame %lu.%lums max %lums  \n", (unsigned long)(n * 10 * plat_tick_hz() / dt / 10), (unsigned long)(n * 10 * plat_tick_hz() / dt % 10), (unsigned long)(dt * 10ull / n * 1000 / plat_tick_hz() / 10), (unsigned long)(dt * 10ull / n * 1000 / plat_tick_hz() % 10), (unsigned long)(mx * 1000ull / plat_tick_hz()));
            mx = 0;
            for (int i = 0; i < JP_N; i++) { sum += g_jprof[i]; printf("%-10s %3lu%%  %5luus/f \n", nm[i], (unsigned long)(g_jprof[i] * 100ull / dt), (unsigned long)(g_jprof[i] * 1000000ull / plat_tick_hz() / n)); g_jprof[i] = 0; }
            printf("other      %3lu%%  (game logic etc)\n", (unsigned long)((dt - sum) * 100ull / dt));
#ifdef GAME_GPU
            { extern uint32_t g_gpuStats[8];
              printf("gpu cmds %lu quads %lu /f  \nupload %luKB %luus flat %lu retry %lu  \n", (unsigned long)(g_gpuStats[0] / n), (unsigned long)(g_gpuStats[1] / n), (unsigned long)(g_gpuStats[2] >> 10), (unsigned long)(g_gpuStats[4] * 1000000ull / plat_tick_hz()), (unsigned long)g_gpuStats[3], (unsigned long)g_gpuStats[5]);
              memset(g_gpuStats, 0, sizeof g_gpuStats); }
#endif
            t0 = plat_ticks(); n = 0;
        }
    }
#endif
#ifdef GAME_FREE_RUNNING
    g_present = true;
    if (g_pumpDepth == 0 && g_paintDepth == 0) pump(0);
#else
    if (g_present && g_pumpDepth == 0 && g_paintDepth == 0) pump(0);
    g_present = true;
#endif
}

void servicePaint() {
    if (g_repaint) { g_repaint = false; doPaint(); }
}


void pump(int64_t ms) {
    struct Depth { Depth() { g_pumpDepth++; } ~Depth() { g_pumpDepth--; } } depth;
    uint32_t deadline = millis() + (uint32_t)(ms < 0 ? 0 : ms);
    if (g_repaint) {
        g_repaint = false;
        doPaint();
    }
#ifdef GAME_FREE_RUNNING
    // The game paces itself (it measures each frame's time): show a finished frame at once (the copy
    // waits only when the previous frame has not reached the screen yet, so at most 60 fps), then
    // sleep for the time asked, a vertical blank at a time when it is longer than a frame.
    if (g_present) { present(); g_present = false;
#ifdef GAME_GPU
        g_present = gpu_more();
#endif
#ifdef JRT_PROFILE
        g_presents++;
#endif
    }
    plat_poll();
    pollInput();
    jrt_tone_tick();
    for (;;) {
        int32_t rem = (int32_t)(deadline - millis());
        if (rem <= 0) break;
        if (rem >= 17) { plat_wait_frame(); pollInput(); jrt_tone_tick(); }
        else plat_idle_ms(rem);
    }
    return;
#endif
#if defined(GAME_GPU) && defined(ARM9)   // (PC: the clock moves per frame waited, as before)
    // The 3D engine takes a frame at any time (it shows it from the next vblank): send it at once.
    // (Waiting for a vblank first cost the game up to a frame's time on every tick.)
    if (g_present) {
        present();
        g_present = gpu_more();
#ifdef JRT_PROFILE
        g_presents++;
#endif
    }
    plat_poll();                  // lid / power button: pump(0) never gets to plat_wait_frame() below
    pollInput();
    jrt_tone_tick();
#ifdef GAME_SLEEP_NEAREST
    // the game's frame time ends on the nearest vblank, not the one after it (70 ms: 4 frames, not 5)
    deadline -= 1000 / 120;
#endif
    while ((int32_t)(millis() - deadline) < 0) {
        plat_wait_frame();
        if (g_present) { present(); g_present = gpu_more(); }
        pollInput();
        jrt_tone_tick();
    }
    return;
#endif
    do {
        plat_wait_frame();
        if (g_present) {
            present();
            g_present = false;
#ifdef JRT_PROFILE
            g_presents++;
#endif
        }
        pollInput();
        jrt_tone_tick();
    } while ((int32_t)(millis() - deadline) < 0);
}

// Canvas.repaint() from a game loop: if the last painted frame was never shown (the game spent its
// whole frame time painting, so it never slept or yielded), show it now and read the keys, or the
// screen and the controls freeze while the game keeps running.
void repaintCatchUp() {
#ifndef ARM9
    static bool off = getenv("JRT_NOCATCHUP") != nullptr; if (off) return;
#endif
    if (g_present && g_pumpDepth == 0 && g_paintDepth == 0) pump(0);
}

// Thread.yield(): games that busy-wait on currentTimeMillis() between frames.
// Present a finished frame (waits one vblank); otherwise just keep time moving.
void yieldPump() {
    plat_poll();                  // lid / power button: a game that only yields and paints nothing never pumps
    {   // a game waiting in a yield() loop: the time between two yields with no paint between is waiting
        uint32_t now = plat_ticks();
        if (!perf::paintedSinceYield) perf::waitT += now - perf::yieldEnd;
        perf::paintedSinceYield = false;
        struct E { ~E() { perf::yieldEnd = plat_ticks(); } } e;
#ifdef JRT_PROFILE
    profIdleEnter();
    struct X { ~X() { profIdleExit(); } } x;
#endif
    {   // game ticks: a frame painted since the last yield started at that yield (the end of the game's wait)
        static uint32_t lastYield;
        if (!g_tickPeriod) g_tickPeriod = plat_tick_hz() / 25;
        if (g_present) {
            uint32_t d = lastYield - g_tickStart;
            if (d > plat_tick_hz() / 50 && d < plat_tick_hz() / 8) g_tickPeriod = (g_tickPeriod * 7 + d) / 8;
            g_tickStart = lastYield;
        }
        lastYield = now;
    }
    if (g_repaint || g_present) { pump(0); return; }
#if defined(GAME_TWEEN) && defined(ARM9)
    {   // time to spare before the next tick: a frame between this tick and the last
        uint32_t t = plat_ticks(), w = perf::waitT;
        if (gpu_tween()) presented(t, w);
    }
#endif
#ifndef ARM9
    pump(0);                      // host clock only advances per frame
#endif
    }
}

bool loadResource(const std::string& name0, std::vector<uint8_t>& out) {
    std::string name = name0;
    while (!name.empty() && name[0] == '/') name.erase(0, 1);
    for (const std::string& d : plat_resource_dirs())
        if (plat_read_file(d + "/" + name, out)) return true;
    return false;
}

int run_midlet() {
    plat_init();
    try {
        plat_log("class init...");
        game_clinit_all();
        plat_log("creating midlet...");
        g_midlet = game_new_midlet();
        plat_log("startApp...");
        g_midlet->startApp();
        plat_log("running...");
        if (g_current) g_current->showNotify();
        if (g_thread) {
            jref r = ((JThread*)g_thread.get())->runnable;
            if (!r) r = g_thread;
            r->run();
        } else {
            for (;;) pump(50);
        }
    } catch (JavaThrow& t) {
        char b[256];
        JThrowable* th = t.obj && dynamic_cast<JThrowable*>(t.obj.get()) ? (JThrowable*)t.obj.get() : nullptr;
        std::string msg;
        if (th) for (char16_t c : th->msg) msg += (char)c;
        snprintf(b, sizeof b, "Uncaught %s %s", t.obj ? t.obj->jclass() : "?", msg.c_str());
        plat_fatal(b);
    }
    plat_exit();
}

} // namespace jrt
void perf_wait_begin() { jrt::perfWaitBegin(); }
void perf_wait_end() { jrt::perfWaitEnd(); }
