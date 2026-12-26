#include <unordered_map>
#include <algorithm>
// Implementations of the library calls (rt_api.h) a translated game makes.
#include "midp.h"
#include "plat.h"
#include "hw_audio.hpp"
#include <cmath>
#include <set>
#include <map>
#include <dirent.h>
#include "game_config.h"
#include "rt_api.h"
#include <stdio.h>
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#define STBI_NO_LINEAR
#include "third_party/stb_image.h"   // (no libpng needed)

using namespace jrt;

#define SELF(T) ((T*)nn(self))

namespace jrt { void startThread(const jref& t); }

// ---------------------------------------------------------------- java.lang
void rt_java_lang_Object_init____V(const jref& self) {}
jref rt_java_lang_Object_getClass____Ljava_lang_Class_(const jref& self) { return classObject(nn(self)->jclass()); }
int32_t rt_java_lang_Math_abs__I__I(int32_t p0) { return p0 < 0 ? (int32_t)(0u - (uint32_t)p0) : p0; }
int64_t rt_java_lang_System_currentTimeMillis____J() { return (int64_t)millis() + 1000000000LL; }
void rt_java_lang_System_gc____V() {}

static jref g_out(new JPrintStream());
jref rt_static_java_lang_System_out() { return g_out; }
void rt_java_io_PrintStream_println__Ljava_lang_String___V(const jref& self, const jref& p0) {
    plat_log(p0 ? utf8(p0).c_str() : "null");
}

void rt_java_lang_String_init__Ljava_lang_String___V(const jref& self, const jref& p0) { SELF(JString)->s = sval(p0); }
void rt_java_lang_String_init__ABII__V(const jref& self, const jref& p0, int32_t off, int32_t len) {
    JArray<int8_t>* a = (JArray<int8_t>*)nn(p0);
    if (off < 0 || len < 0 || off + len > a->len) throwNew("java/lang/StringIndexOutOfBoundsException");
    std::u16string s;
    for (int32_t i = 0; i < len; i++) s += (char16_t)(uint8_t)a->data[off + i];
    SELF(JString)->s = s;
}
int32_t rt_java_lang_String_length____I(const jref& self) { return (int32_t)SELF(JString)->s.size(); }
int32_t rt_java_lang_String_charAt__I__C(const jref& self, int32_t i) {
    std::u16string& s = SELF(JString)->s;
    if (i < 0 || (size_t)i >= s.size()) throwNew("java/lang/StringIndexOutOfBoundsException");
    return s[i];
}
int32_t rt_java_lang_String_indexOf__II__I(const jref& self, int32_t ch, int32_t from) {
    std::u16string& s = SELF(JString)->s;
    if (from < 0) from = 0;
    for (size_t i = from; i < s.size(); i++) if (s[i] == ch) return (int32_t)i;
    return -1;
}

void rt_java_lang_StringBuffer_init____V(const jref& self) {}
jref rt_java_lang_StringBuffer_append__Ljava_lang_String___Ljava_lang_StringBuffer_(const jref& self, const jref& p0) {
    if (p0) SELF(JStringBuffer)->s += sval(p0);
    else SELF(JStringBuffer)->s += u"null";
    return self;
}
jref rt_java_lang_StringBuffer_append__I__Ljava_lang_StringBuffer_(const jref& self, int32_t v) {
    char b[16];
    snprintf(b, sizeof b, "%ld", (long)v);
    for (char* c = b; *c; c++) SELF(JStringBuffer)->s += (char16_t)*c;
    return self;
}

void rt_java_lang_Thread_init__Ljava_lang_Runnable___V(const jref& self, const jref& r) { SELF(JThread)->runnable = r; }
void rt_java_lang_Thread_start____V(const jref& self) { startThread(self); }
static jref g_mainThread(new JThread());
jref rt_java_lang_Thread_currentThread____Ljava_lang_Thread_() { return g_mainThread; }
void rt_java_lang_Thread_sleep__J__V(int64_t ms) { pump(ms); }

// ---------------------------------------------------------------- java.util
void rt_java_util_Random_init____V(const jref& self) { SELF(JRandom)->setSeed((int64_t)millis() * 7919 + 12345); }
void rt_java_util_Random_setSeed__J__V(const jref& self, int64_t s) { SELF(JRandom)->setSeed(s); }
int32_t rt_java_util_Random_nextInt____I(const jref& self) { return SELF(JRandom)->next(32); }

void rt_java_util_Vector_init____V(const jref& self) {}
void rt_java_util_Vector_addElement__Ljava_lang_Object___V(const jref& self, const jref& o) { SELF(JVector)->v.push_back(o); }
int32_t rt_java_util_Vector_size____I(const jref& self) { return (int32_t)SELF(JVector)->v.size(); }
jref rt_java_util_Vector_elementAt__I__Ljava_lang_Object_(const jref& self, int32_t i) {
    auto& v = SELF(JVector)->v;
    if (i < 0 || (size_t)i >= v.size()) throwIndex(i);
    return v[i];
}
void rt_java_util_Vector_insertElementAt__Ljava_lang_Object_I__V(const jref& self, const jref& o, int32_t i) {
    auto& v = SELF(JVector)->v;
    if (i < 0 || (size_t)i > v.size()) throwIndex(i);
    v.insert(v.begin() + i, o);
}
void rt_java_util_Vector_removeAllElements____V(const jref& self) { SELF(JVector)->v.clear(); }
void rt_java_util_Vector_removeElementAt__I__V(const jref& self, int32_t i) {
    auto& v = SELF(JVector)->v;
    if (i < 0 || (size_t)i >= v.size()) throwIndex(i);
    v.erase(v.begin() + i);
}

// ---------------------------------------------------------------- java.io / resources
namespace jrt {
JInputStream* istream(const jref& self) {
    JInputStream* s = (JInputStream*)nn(self);
    while (s->inner) s = (JInputStream*)s->inner.get();
    return s;
}
}
jref rt_java_lang_Class_getResourceAsStream__Ljava_lang_String___Ljava_io_InputStream_(const jref& self, const jref& name) {
    JInputStream* s = new JInputStream();
    jref r(s);
    std::string n = utf8(name);
    if (!loadResource(n, s->data)) {
#ifdef JRT_NPEADDR
        { static int k = 0; if (k++ < 6) printf("no res %s\n", n.c_str()); }
#endif
        return jref();
    }
    s->name = n;
    return r;
}
int32_t rt_java_io_InputStream_read____I(const jref& self) {
    JInputStream* s = istream(self);
    return s->pos < s->data.size() ? s->data[s->pos++] : -1;
}
int32_t rt_java_io_InputStream_read__ABII__I(const jref& self, const jref& buf, int32_t off, int32_t len) {
    JInputStream* s = istream(self);
    JArray<int8_t>* a = (JArray<int8_t>*)nn(buf);
    if (off < 0 || len < 0 || off + len > a->len) throwIndex(off + len);
    if (len == 0) return 0;
    if (s->pos >= s->data.size()) return -1;
    size_t n = s->data.size() - s->pos;
    if ((size_t)len < n) n = len;
    memcpy(a->data + off, s->data.data() + s->pos, n);
    s->pos += n;
    return (int32_t)n;
}
int64_t rt_java_io_InputStream_skip__J__J(const jref& self, int64_t n) {
    JInputStream* s = istream(self);
    if (n <= 0) return 0;
    size_t left = s->data.size() - s->pos;
    if ((uint64_t)n > left) n = left;
    s->pos += n;
    return n;
}
void rt_java_io_InputStream_close____V(const jref& self) {}

// ---------------------------------------------------------------- midlet / display
void rt_javax_microedition_midlet_MIDlet_init____V(const jref& self) {}
void rt_javax_microedition_midlet_MIDlet_notifyDestroyed____V(const jref& self) { plat_exit(); }
static jref g_display(new JDisplay());
jref rt_javax_microedition_lcdui_Display_getDisplay__Ljavax_microedition_midlet_MIDlet___Ljavax_microedition_lcdui_Display_(const jref& m) { return g_display; }
void jrt_alertShow(const jref& a);   // midp2.cpp
void rt_javax_microedition_lcdui_Display_setCurrent__Ljavax_microedition_lcdui_Displayable___V(const jref& self, const jref& d) {
    if (d && d->isA("javax/microedition/lcdui/Alert")) { jrt_alertShow(d); return; }
    if (g_current.get() == d.get()) return;
    if (g_current) g_current->hideNotify();
    g_current = d;
    g_repaint = true;
}

void rt_javax_microedition_lcdui_Canvas_init____V(const jref& self) {}
int32_t rt_javax_microedition_lcdui_Displayable_isShown____Z(const jref& self) { return nn(self) == g_current.get(); }
void rt_javax_microedition_lcdui_Canvas_repaint____V(const jref& self) { if (self.get() == g_current.get()) { repaintCatchUp(); g_repaint = true; } }
int32_t rt_javax_microedition_lcdui_Canvas_getGameAction__I__I(const jref& self, int32_t k) {
    switch (k) {
    case -1: case '2': return 1;   // UP
    case -2: case '8': return 6;   // DOWN
    case -3: case '4': return 2;   // LEFT
    case -4: case '6': return 5;   // RIGHT
    case -5: case '5': return 8;   // FIRE
    case '1': return 9;            // GAME_A
    case '3': return 10;           // GAME_B
    case '7': return 11;           // GAME_C
    case '9': return 12;           // GAME_D
    }
    return 0;
}
void rt_javax_microedition_lcdui_Command_init__Ljava_lang_String_II__V(const jref& self, const jref& label, int32_t type, int32_t prio) {
    JCommand* c = SELF(JCommand);
    c->label = label; c->type = type; c->priority = prio;
}
void rt_javax_microedition_lcdui_Displayable_addCommand__Ljavax_microedition_lcdui_Command___V(const jref& self, const jref& c) {
    auto& v = SELF(JDisplayable)->commands;
    for (auto& x : v) if (x.get() == c.get()) return;
    v.push_back(c);
}
void rt_javax_microedition_lcdui_Displayable_removeCommand__Ljavax_microedition_lcdui_Command___V(const jref& self, const jref& c) {
    auto& v = SELF(JDisplayable)->commands;
    for (size_t i = 0; i < v.size(); i++) if (v[i].get() == c.get()) { v.erase(v.begin() + i); return; }
}
void rt_javax_microedition_lcdui_Displayable_setCommandListener__Ljavax_microedition_lcdui_CommandListener___V(const jref& self, const jref& l) {
    SELF(JDisplayable)->listener = l;
}

// ---------------------------------------------------------------- graphics
static inline uint16_t to555(uint32_t rgb) {
    return 0x8000 | ((rgb >> 19) & 0x1f) | (((rgb >> 11) & 0x1f) << 5) | (((rgb >> 3) & 0x1f) << 10);
}

namespace jrt {
void JGraphics::setColor(uint32_t c) { rgb = c & 0xffffff; col = to555(rgb); }

JImage::~JImage() { if (gtex) gpu_image_freed(this); }

void JGraphics::plot(int x, int y) {
    if (x >= cx && y >= cy && x < cx + cw && y < cy + ch) {
#ifdef GAME_GPU
        if (gpu) { gpu_rect(x, y, x + 1, y + 1, col, 255); return; }
#endif
        dst[y * w + x] = col;
    }
}

void JGraphics::fillRect(int x, int y, int ww, int hh) {
    x += tx; y += ty;
    int x0 = x > cx ? x : cx, y0 = y > cy ? y : cy;
    int x1 = x + ww < cx + cw ? x + ww : cx + cw, y1 = y + hh < cy + ch ? y + hh : cy + ch;
    if (x1 <= x0 || y1 <= y0) return;
#ifdef GAME_GPU
    if (gpu) { gpu_rect(x0, y0, x1, y1, col, 255); return; }
#endif
    touch();
    for (int yy = y0; yy < y1; yy++) jrt_spanFill(dst + yy * w + x0, x1 - x0, col);
}

void JGraphics::drawLine(int x1, int y1, int x2, int y2) {
    x1 += tx; y1 += ty; x2 += tx; y2 += ty;
    touch();
    if (x1 == x2 || y1 == y2) {   // straight line: one rectangle
        int xa = x1 < x2 ? x1 : x2, xb = x1 < x2 ? x2 : x1, ya = y1 < y2 ? y1 : y2, yb = y1 < y2 ? y2 : y1;
        int ox = tx, oy = ty; tx = ty = 0;
        fillRect(xa, ya, xb - xa + 1, yb - ya + 1);
        tx = ox; ty = oy;
        return;
    }
    int dx = x2 > x1 ? x2 - x1 : x1 - x2, sx = x1 < x2 ? 1 : -1;
    int dy = y2 > y1 ? y1 - y2 : y2 - y1, sy = y1 < y2 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        plot(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

void JGraphics::drawImage(JImage* img, int x, int y, int anchor) {
    if (anchor == 0) anchor = 20;
    if (anchor & 1) x -= img->w / 2; else if (anchor & 8) x -= img->w;
    if (anchor & 2) y -= img->h / 2; else if (anchor & 32) y -= img->h;
    x += tx; y += ty;
    int x0 = x > cx ? x : cx, y0 = y > cy ? y : cy;
    int x1 = x + img->w < cx + cw ? x + img->w : cx + cw;
    int y1 = y + img->h < cy + ch ? y + img->h : cy + ch;
    if (x1 <= x0 || y1 <= y0) return;
#ifdef GAME_GPU
    if (gpu) { gpu_blit(img, 0, 0, img->w, img->h, 0, x, y, x0, y0, x1, y1, 255); return; }
#endif
    touch();
    for (int yy = y0; yy < y1; yy++) {
        const uint16_t* s = img->px.data() + (yy - y) * img->w + (x0 - x);
        uint16_t* d = dst + yy * w + x0;
        for (int xx = x0; xx < x1; xx++, s++, d++)
            if (*s & 0x8000) *d = *s;
    }
}
} // namespace jrt

void rt_javax_microedition_lcdui_Graphics_setColor__I__V(const jref& self, int32_t c) { SELF(JGraphics)->setColor((uint32_t)c); }
void rt_javax_microedition_lcdui_Graphics_fillRect__IIII__V(const jref& self, int32_t x, int32_t y, int32_t w, int32_t h) { JPROF(JP_RECT); SELF(JGraphics)->fillRect(x, y, w, h); }
void rt_javax_microedition_lcdui_Graphics_drawLine__IIII__V(const jref& self, int32_t a, int32_t b, int32_t c, int32_t d) { SELF(JGraphics)->drawLine(a, b, c, d); }
void rt_javax_microedition_lcdui_Graphics_setClip__IIII__V(const jref& self, int32_t x, int32_t y, int32_t w, int32_t h) {
    JGraphics* g = SELF(JGraphics);
    x += g->tx; y += g->ty;
    int x0 = x < 0 ? 0 : x, y0 = y < 0 ? 0 : y;
    int x1 = x + w > g->w ? g->w : x + w, y1 = y + h > g->h ? g->h : y + h;
    g->cx = x0; g->cy = y0;
    g->cw = x1 > x0 ? x1 - x0 : 0; g->ch = y1 > y0 ? y1 - y0 : 0;
}
// Game patches: the screen's Graphics treated as a w x h canvas drawn scaled by num/den (GAME_GPU only;
// num == den: back to normal). The game sets its clip again after this.
void jrt_screen_view(const jref& self, int w, int h, int num, int den) {
    JGraphics* g = (JGraphics*)self.get();
    if (!g || !g->gpu) return;
    g->w = w; g->h = h;
#ifdef GAME_GPU
    jrt::gpu_scale(num, den);
#endif
}
void rt_javax_microedition_lcdui_Graphics_drawImage__Ljavax_microedition_lcdui_Image_III__V(const jref& self, const jref& img, int32_t x, int32_t y, int32_t a) { JPROF(JP_IMAGE);
    SELF(JGraphics)->drawImage((JImage*)nn(img), x, y, a);
}

jref rt_javax_microedition_lcdui_Image_createImage__II__Ljavax_microedition_lcdui_Image_(int32_t w, int32_t h) {
    if (w <= 0 || h <= 0) throwNew("java/lang/IllegalArgumentException");
    JImage* im = new JImage();
    im->w = w; im->h = h; im->mutable_ = true;
    im->px.assign(w * h, 0xffff);
    return jref(im);
}

// A picture with a few colours more than a palette holds (gpu.cpp: 256 with "no pixel"): its rarest colours become the
// nearest of the others. (Four pictures here, one of them the map's tiles: 259 colours.)
static void fewColours(JImage* im) {
    std::unordered_map<uint16_t, int> n; bool clear = false;
    for (uint16_t c : im->px) if (c & 0x8000) { n[c]++; if (n.size() > 512) return; } else clear = true;
    size_t most = clear ? 255 : 256;
    if (n.size() <= most) return;
    std::vector<std::pair<int, uint16_t>> v; for (auto& k : n) v.push_back({-k.second, k.first});
    std::sort(v.begin(), v.end());
    std::unordered_map<uint16_t, uint16_t> to;
    for (size_t i = most; i < v.size(); i++) {
        int best = 1 << 30; uint16_t b = 0, c = v[i].second;
        for (size_t j = 0; j < most; j++) {
            uint16_t q = v[j].second; int d = 0;
            for (int sh = 0; sh < 15; sh += 5) { int e = (c >> sh & 31) - (q >> sh & 31); d += e * e; }
            if (d < best) { best = d; b = q; }
        }
        to[c] = b;
    }
    for (uint16_t& c : im->px) { auto it = to.find(c); if (it != to.end()) c = it->second; }
}
bool jrt_decode_png(const std::vector<uint8_t>& data, JImage* im) {
    int w, h, n;
    stbi_uc* rgba = stbi_load_from_memory(data.data(), (int)data.size(), &w, &h, &n, 4);
    if (!rgba) {   // damaged data (one 4x4 blank picture of the game): phones show nothing
        if (data.size() < 33 || memcmp(data.data(), "\x89PNG", 4)) return false;
        w = data[18] << 8 | data[19]; h = data[22] << 8 | data[23];
        if (w <= 0 || h <= 0 || w * h > 256) return false;
        im->w = w; im->h = h; im->px.assign(w * h, 0); return true;
    }
    im->w = w; im->h = h;
    im->px.resize(w * h);
    for (int i = 0; i < w * h; i++) {
        const uint8_t* p = &rgba[i * 4];
        im->px[i] = p[3] >= 128 ? to555((p[0] << 16) | (p[1] << 8) | p[2]) : 0;
    }
    stbi_image_free(rgba);
    fewColours(im);
    return true;
}

jref rt_javax_microedition_lcdui_Image_createImage__Ljava_lang_String___Ljavax_microedition_lcdui_Image_(const jref& name) {
    std::vector<uint8_t> data;
    std::string n = utf8(name);
    if (!loadResource(n, data)) throwNew("java/io/IOException", n.c_str());
    JImage* im = new JImage();
    jref r(im);
    if (!jrt_decode_png(data, im)) throwNew("java/io/IOException", "bad image");
    return r;
}

jref rt_javax_microedition_lcdui_Image_getGraphics____Ljavax_microedition_lcdui_Graphics_(const jref& self) {
    JImage* im = SELF(JImage);
    if (!im->mutable_) throwNew("java/lang/IllegalStateException");
    JGraphics* g = new JGraphics();
    g->target = self; g->timg = im; g->dst = im->px.data(); g->w = im->w; g->h = im->h;
    g->reset();
    return jref(g);
}

// ---------------------------------------------------------------- media
// Players run on hw_audio: MIDI is sequenced onto the sound channels with the SoundFont, WAV plays as is.
JPlayer::~JPlayer() { if (handle >= 0 && plat_audio()) plat_audio()->release(handle); }

jref rt_javax_microedition_media_Manager_createPlayer__Ljava_io_InputStream_Ljava_lang_String___Ljavax_microedition_media_Player_(const jref& stream, const jref& type) {
    JInputStream* s = (JInputStream*)nn(stream);
    JPlayer* p = new JPlayer();
    jref r(p);
    p->src = s->name;
    p->data.assign(s->data.begin() + s->pos, s->data.end());
    s->pos = (int)s->data.size();
    return r;
}
static void playerLoad(JPlayer* p) {
    if (p->handle < 0 && !p->data.empty() && plat_audio()) {
        p->handle = plat_audio()->load(p->data, "");
        std::vector<uint8_t>().swap(p->data);
    }
}
void rt_javax_microedition_media_Player_realize____V(const jref& self) { JPlayer* p = SELF(JPlayer); if (p->state < 200) p->state = 200; }
void rt_javax_microedition_media_Player_prefetch____V(const jref& self) { JPlayer* p = SELF(JPlayer); playerLoad(p); if (p->state < 300) p->state = 300; }
void rt_javax_microedition_media_Player_setLoopCount__I__V(const jref& self, int32_t n) { SELF(JPlayer)->loops = n; }
void rt_javax_microedition_media_Player_start____V(const jref& self) {
    JPlayer* p = SELF(JPlayer);
    playerLoad(p);
    p->state = 400;
    if (p->handle >= 0 && kMusicOn) plat_audio()->play(p->handle, p->loops, MUSIC_VOLUME * p->volume / 100);
}
void rt_javax_microedition_media_Player_stop____V(const jref& self) {
    JPlayer* p = SELF(JPlayer);
    if (p->handle >= 0) plat_audio()->stop(p->handle);
    if (p->state == 400) p->state = 300;
}
int32_t rt_javax_microedition_media_Player_getState____I(const jref& self) {
    JPlayer* p = SELF(JPlayer);
    // STARTED until the sound has played to its end (a silent player ends at once)
    if (p->state == 400 && (p->handle < 0 || !kMusicOn || !plat_audio()->playing(p->handle))) p->state = 300;
    return p->state;
}

// Manager.playTone: a square wave, made once per (note, duration) as a WAV for hw_audio
void jrt_tone_tick() {}
void rt_javax_microedition_media_Manager_playTone__III__V(int32_t note, int32_t dur, int32_t vol) {
    if (note < 0 || note > 127 || dur <= 0) throwNew("java/lang/IllegalArgumentException");
    if (!kSoundFxOn || !plat_audio()) return;
    static std::map<int64_t, int> cache;
    int64_t key = (int64_t)note << 32 | (uint32_t)dur;
    auto it = cache.find(key);
    int h;
    if (it != cache.end()) h = it->second;
    else {
        const int rate = 32768;
        double f = 440.0 * pow(2.0, (note - 69) / 12.0);
        uint32_t n = (uint32_t)((int64_t)rate * dur / 1000);
        if (n < 64) n = 64;
        n = (n + 1) & ~1u;
        std::vector<uint8_t> w(44 + n * 2);
        auto put32 = [&](int o, uint32_t v) { memcpy(&w[o], &v, 4); };
        auto put16 = [&](int o, uint16_t v) { memcpy(&w[o], &v, 2); };
        memcpy(&w[0], "RIFF", 4); put32(4, 36 + n * 2); memcpy(&w[8], "WAVEfmt ", 8);
        put32(16, 16); put16(20, 1); put16(22, 1); put32(24, rate); put32(28, rate * 2); put16(32, 2); put16(34, 16);
        memcpy(&w[36], "data", 4); put32(40, n * 2);
        double period = rate / f;
        for (uint32_t i = 0; i < n; i++) {
            int16_t v = fmod((double)i, period) < period / 2 ? 9000 : -9000;
            if (i < 32) v = v * (int)i / 32;                    // soft edges: no click
            if (n - i < 64) v = v * (int)(n - i) / 64;
            put16(44 + i * 2, (uint16_t)v);
        }
        h = plat_audio()->load(w, "audio/x-wav");
        cache[key] = h;
    }
    int v = vol < 0 ? 0 : vol > 100 ? 100 : vol;
    if (h >= 0) { plat_audio()->stop(h); plat_audio()->play(h, 1, v * TONE_VOLUME / 100); }
}

// ---------------------------------------------------------------- rms
static std::string storePath(const std::string& name) {
    std::string safe;
    for (char c : name) safe += (isalnum((unsigned char)c) || c == '_' || c == '-') ? c : '_';
    return plat_save_dir() + "/" + safe + ".rms";
}
static void put32(std::vector<uint8_t>& v, uint32_t x) { for (int i = 0; i < 4; i++) v.push_back((x >> (8 * i)) & 0xff); }
static uint32_t get32(const std::vector<uint8_t>& v, size_t& p) {
    if (p + 4 > v.size()) { p = v.size() + 1; return 0; }
    uint32_t x = v[p] | (v[p + 1] << 8) | (v[p + 2] << 16) | ((uint32_t)v[p + 3] << 24);
    p += 4;
    return x;
}
// Stores are kept in memory too, so the game still works when the save folder can't be written
// (no SD access): progress then lasts until the console is switched off.
static std::map<std::string, std::vector<uint8_t>> g_rmsMem;
static std::set<std::string> g_rmsDeleted;
static bool readStore(const std::string& n, std::vector<uint8_t>& v) {
    auto it = g_rmsMem.find(n);
    if (it != g_rmsMem.end()) { v = it->second; return true; }
    if (g_rmsDeleted.count(n)) return false;
    return plat_read_file(storePath(n), v);
}
static void saveStore(JRecordStore* rs) {
    std::vector<uint8_t> v;
    v.insert(v.end(), {'J', 'R', 'M', 'S'});
    put32(v, rs->nextId);
    put32(v, rs->recs.size());
    for (auto& r : rs->recs) {
        put32(v, r.first);
        put32(v, r.second.size());
        v.insert(v.end(), r.second.begin(), r.second.end());
    }
    g_rmsMem[rs->name] = v;
    g_rmsDeleted.erase(rs->name);
    static bool warned = false;
    if (!plat_write_file(storePath(rs->name), v) && !warned) { warned = true; plat_log("RMS: can't write saves; keeping them in memory"); }
}
jref rt_javax_microedition_rms_RecordStore_openRecordStore__Ljava_lang_String_Z__Ljavax_microedition_rms_RecordStore_(const jref& name, int32_t create) {
    std::string n = utf8(name);
    JRecordStore* rs = new JRecordStore();
    jref r(rs);
    rs->name = n;
    std::vector<uint8_t> v;
    if (readStore(n, v) && v.size() >= 12 && memcmp(v.data(), "JRMS", 4) == 0) {
        size_t p = 4;
        rs->nextId = get32(v, p);
        uint32_t cnt = get32(v, p);
        for (uint32_t i = 0; i < cnt && p <= v.size(); i++) {
            int32_t id = get32(v, p);
            uint32_t len = get32(v, p);
            if (p + len > v.size()) break;
            rs->recs[id] = std::vector<uint8_t>(v.begin() + p, v.begin() + p + len);
            p += len;
        }
    } else if (!create) {
        throwNew("javax/microedition/rms/RecordStoreNotFoundException", n.c_str());
    } else {
        saveStore(rs);
    }
    return r;
}
void rt_javax_microedition_rms_RecordStore_closeRecordStore____V(const jref& self) { SELF(JRecordStore)->open = false; }
void rt_javax_microedition_rms_RecordStore_deleteRecordStore__Ljava_lang_String___V(const jref& name) {
    std::string n = utf8(name);
    std::vector<uint8_t> v;
    if (!readStore(n, v)) throwNew("javax/microedition/rms/RecordStoreNotFoundException", n.c_str());
    g_rmsMem.erase(n);
    g_rmsDeleted.insert(n);
    plat_delete_file(storePath(n));
}
int32_t rt_javax_microedition_rms_RecordStore_addRecord__ABII__I(const jref& self, const jref& data, int32_t off, int32_t len) {
    JRecordStore* rs = SELF(JRecordStore);
    if (!rs->open) throwNew("javax/microedition/rms/RecordStoreNotOpenException");
    std::vector<uint8_t> rec;
    if (data) {
        JArray<int8_t>* a = (JArray<int8_t>*)data.get();
        if (off < 0 || len < 0 || off + len > a->len) throwIndex(off + len);
        rec.assign((uint8_t*)a->data + off, (uint8_t*)a->data + off + len);
    }
    int32_t id = rs->nextId++;
    rs->recs[id] = rec;
    saveStore(rs);
    return id;
}
int32_t rt_javax_microedition_rms_RecordStore_getNumRecords____I(const jref& self) { return (int32_t)SELF(JRecordStore)->recs.size(); }
jref rt_javax_microedition_rms_RecordStore_getRecord__I__AB(const jref& self, int32_t id) {
    JRecordStore* rs = SELF(JRecordStore);
    auto it = rs->recs.find(id);
    if (it == rs->recs.end()) throwNew("javax/microedition/rms/InvalidRecordIDException");
    if (it->second.empty()) return jref();
    jref a = newArray<int8_t>((int32_t)it->second.size(), "[B");
    memcpy(adata<int8_t>(a), it->second.data(), it->second.size());
    return a;
}
jref rt_javax_microedition_rms_RecordStore_enumerateRecords__Ljavax_microedition_rms_RecordFilter_Ljavax_microedition_rms_RecordComparator_Z__Ljavax_microedition_rms_RecordEnumeration_(const jref& self, const jref& f, const jref& c, int32_t keep) {
    JRecordStore* rs = SELF(JRecordStore);
    if (f || c) plat_log("RecordStore filter/comparator ignored");
    JRecordEnumeration* e = new JRecordEnumeration();
    jref r(e);
    e->store = self;
    // Phones commonly enumerate newest first; most games rely on single-record stores.
    for (auto it = rs->recs.rbegin(); it != rs->recs.rend(); ++it) e->ids.push_back(it->first);
    return r;
}
int32_t rt_javax_microedition_rms_RecordEnumeration_nextRecordId____I(const jref& self) {
    JRecordEnumeration* e = SELF(JRecordEnumeration);
    if (e->pos >= e->ids.size()) throwNew("javax/microedition/rms/InvalidRecordIDException");
    return e->ids[e->pos++];
}
void rt_javax_microedition_rms_RecordStore_setRecord__IABII__V(const jref& self, int32_t id, const jref& data, int32_t off, int32_t len) {
    JRecordStore* rs = SELF(JRecordStore);
    if (!rs->open) throwNew("javax/microedition/rms/RecordStoreNotOpenException");
    auto it = rs->recs.find(id);
    if (it == rs->recs.end()) throwNew("javax/microedition/rms/InvalidRecordIDException");
    std::vector<uint8_t> rec;
    if (data) {
        JArray<int8_t>* a = (JArray<int8_t>*)data.get();
        if (off < 0 || len < 0 || off + len > a->len) throwIndex(off + len);
        rec.assign((uint8_t*)a->data + off, (uint8_t*)a->data + off + len);
    }
    it->second = rec;
    saveStore(rs);
}

// ---------------------------------------------------------------- added for Doom RPG
jref rt_javax_microedition_rms_RecordStore_listRecordStores____ALjava_lang_String_() {
    std::set<std::string> names;
    for (auto& e : g_rmsMem) names.insert(e.first);
    if (DIR* d = opendir(plat_save_dir().c_str())) {
        while (dirent* e = readdir(d)) {
            std::string f = e->d_name;
            if (f.size() > 4 && f.compare(f.size() - 4, 4, ".rms") == 0) {
                std::string n = f.substr(0, f.size() - 4);
                if (!g_rmsDeleted.count(n)) names.insert(n);
            }
        }
        closedir(d);
    }
    if (names.empty()) return jref();
    jref a = newArray<jref>((int32_t)names.size(), "[Ljava/lang/String;");
    int i = 0;
    for (auto& n : names) ((JArray<jref>*)a.get())->data[i++] = jstr(n.c_str());
    return a;
}
