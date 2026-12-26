// Headless PC platform for testing translated games.
// Env: JRT_RES=dir (resources), JRT_SAVE=dir, JRT_FRAMES=N (stop after N vblanks),
//      JRT_SHOTS="f1,f2,..." (write shot_<f>.ppm at those frames), JRT_KEYS="frame:mask,frame:mask,..."
//      JRT_TOUCH="frame:x:y,frame:-1,..." (touch held at x,y from that frame; -1 = let go)
#include "plat.h"
#include "jrt.h"
#include "game_config.h"
#include "hw_audio.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif
#include <set>
#include <map>

static uint64_t g_frame = 0;
extern void host_debug_frame(uint64_t f) __attribute__((weak));
static void audioFrame();
static void wavClose();
static std::set<uint64_t> g_shots;
static std::map<uint64_t, uint32_t> g_keys;
static std::map<uint64_t, std::pair<int,int>> g_touch;
static uint64_t g_maxFrames = 600;
static std::vector<uint16_t> g_last;
static int g_w = 0, g_h = 0;

static void dumpShot(uint64_t f) {
    char name[64];
    snprintf(name, sizeof name, "shot_%05llu.ppm", (unsigned long long)f);
    FILE* fp = fopen(name, "wb");
    if (!fp || g_w == 0) { if (fp) fclose(fp); return; }
    fprintf(fp, "P6\n%d %d\n255\n", g_w, g_h);
    for (uint16_t c : g_last) {
        unsigned char rgb[3] = {(unsigned char)((c & 31) << 3), (unsigned char)(((c >> 5) & 31) << 3), (unsigned char)(((c >> 10) & 31) << 3)};
        fwrite(rgb, 1, 3, fp);
    }
    fclose(fp);
}

void plat_init() {
    if (const char* s = getenv("JRT_FRAMES")) g_maxFrames = strtoull(s, 0, 10);
    if (const char* s = getenv("JRT_SHOTS")) {
        std::string v = s; size_t p = 0;
        while (p < v.size()) { g_shots.insert(strtoull(v.c_str() + p, 0, 10)); p = v.find(',', p); if (p == std::string::npos) break; p++; }
    }
    if (const char* s = getenv("JRT_KEYS")) {
        std::string v = s; size_t p = 0;
        while (p < v.size()) {
            uint64_t f = strtoull(v.c_str() + p, 0, 10);
            size_t c = v.find(':', p);
            uint32_t m = strtoul(v.c_str() + c + 1, 0, 0);
            g_keys[f] = m;
            p = v.find(',', p); if (p == std::string::npos) break; p++;
        }
    }
    if (const char* s = getenv("JRT_TOUCH")) {
        std::string v = s; size_t p = 0;
        while (p < v.size()) {
            uint64_t f = strtoull(v.c_str() + p, 0, 10);
            size_t c = v.find(':', p);
            int x = (int)strtol(v.c_str() + c + 1, 0, 10), y = -1;
            size_t c2 = v.find(':', c + 1), n = v.find(',', p);
            if (c2 != std::string::npos && (n == std::string::npos || c2 < n)) y = (int)strtol(v.c_str() + c2 + 1, 0, 10);
            g_touch[f] = {x, y};
            p = n; if (p == std::string::npos) break; p++;
        }
    }
}
static uint32_t g_extraMs = 0;
void plat_host_add_ms(int ms) { g_extraMs += ms; }
uint32_t plat_millis() { return (uint32_t)(g_frame * 1000 / 60) + g_extraMs; }
uint32_t plat_ticks() { return plat_millis() * 1000; }
uint32_t plat_tick_hz() { return 1000000; }
int plat_cpu_mhz() { return 0; }
void plat_perf_text(const char* t) { if (t && getenv("JRT_PERF")) fprintf(stderr, "%s\n", t); }
void plat_wait_frame() {
    g_frame++;
    if (host_debug_frame) host_debug_frame(g_frame);
    audioFrame();
    if (g_shots.count(g_frame)) dumpShot(g_frame);
    if (g_frame >= g_maxFrames) { dumpShot(g_frame); printf("frames done\n"); wavClose(); exit(0); }
}
void plat_poll() {}
void plat_idle_ms(int ms) { g_extraMs += ms; }
void plat_present(const uint16_t* px, int w, int h) {
    g_last.assign(px, px + w * h); g_w = w; g_h = h;
#ifdef GAME_FREE_RUNNING
    plat_wait_frame();                // host: one frame per shown frame
#endif
}
bool plat_touch_xy(int* x, int* y) {
    std::pair<int,int> t{-1, -1};
    for (auto& e : g_touch) if (e.first <= g_frame) t = e.second;
    if (t.first < 0) return false;
    *x = t.first; *y = t.second; return true;
}
uint32_t plat_keys() {
    uint32_t k = 0;
    for (auto& e : g_keys) if (e.first <= g_frame) k = e.second;
    int tx, ty;
    if (plat_touch_xy(&tx, &ty)) k |= PK_TOUCH;
    return k;
}
bool plat_read_file(const std::string& path, std::vector<uint8_t>& out) {
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return false;
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    out.resize(n);
    size_t r = n ? fread(out.data(), 1, n, f) : 0;
    fclose(f);
    return r == (size_t)n;
}
bool plat_write_file(const std::string& path, const std::vector<uint8_t>& d) {
    printf("[save] f=%llu %s %zu\n", (unsigned long long)g_frame, path.c_str(), d.size());
    FILE* f = fopen(path.c_str(), "wb");
    if (!f) return false;
    fwrite(d.data(), 1, d.size(), f); fclose(f); return true;
}
bool plat_delete_file(const std::string& path) { return remove(path.c_str()) == 0; }
std::string plat_save_dir() { const char* s = getenv("JRT_SAVE"); std::string d = s ? s : "save"; mkdir(d.c_str()); return d; }
std::vector<std::string> plat_resource_dirs() { const char* s = getenv("JRT_RES"); return {s ? s : "res"}; }
void plat_fatal(const char* m) { fprintf(stderr, "FATAL at frame %llu: %s\n", (unsigned long long)g_frame, m); dumpShot(g_frame); exit(2); }
void plat_exit() { printf("app exited at frame %llu\n", (unsigned long long)g_frame); exit(0); }
void plat_log(const char* m) { fprintf(stderr, "[log] %s\n", m); }
// audio: hw_audio on the software channel model; JRT_SF2=soundfont, JRT_WAV=file to record the mix to
static HwEmu g_emu;
static HwAudio* g_aud = nullptr;
static FILE* g_wav = nullptr;
static uint32_t g_wavFrames = 0;
HwAudio* plat_audio() {
    static bool init = false;
    if (!init) {
        init = true;
        g_aud = new HwAudio(&g_emu);
        const char* sf = getenv("JRT_SF2");
        if (!sf || !g_aud->load_soundfont(sf)) fprintf(stderr, "[audio] no soundfont\n");
        if (const char* w = getenv("JRT_WAV")) { g_wav = fopen(w, "wb"); if (g_wav) { char h[44] = {}; fwrite(h, 1, 44, g_wav); } }
    }
    return g_aud;
}
static void audioFrame() {
    if (!g_aud) return;
    for (int i = 0; i < 4; i++) g_aud->tick(16667 / 4);
    if (!g_wav) return;
    const int rate = 32000, n = rate / 60;
    static float buf[2 * 600];
    memset(buf, 0, sizeof buf);
    g_emu.render(buf, n, rate);
    for (int i = 0; i < n * 2; i++) { float v = buf[i] * 32767.f; int16_t s = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v); fwrite(&s, 2, 1, g_wav); }
    g_wavFrames += n;
}
static void wavClose() {
    if (!g_wav) return;
    uint32_t data = g_wavFrames * 4, rate = 32000;
    unsigned char h[44];
    memcpy(h, "RIFF", 4); uint32_t v = 36 + data; memcpy(h + 4, &v, 4); memcpy(h + 8, "WAVEfmt ", 8);
    v = 16; memcpy(h + 16, &v, 4); uint16_t s = 1; memcpy(h + 20, &s, 2); s = 2; memcpy(h + 22, &s, 2);
    memcpy(h + 24, &rate, 4); v = rate * 4; memcpy(h + 28, &v, 4); s = 4; memcpy(h + 32, &s, 2); s = 16; memcpy(h + 34, &s, 2);
    memcpy(h + 36, "data", 4); memcpy(h + 40, &data, 4);
    fseek(g_wav, 0, SEEK_SET); fwrite(h, 1, 44, g_wav); fclose(g_wav); g_wav = nullptr;
}

int main() { return jrt::run_midlet(); }
