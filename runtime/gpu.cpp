// GAME_GPU: the screen drawn by the DS's 3D engine (see gpu.h).
//
// Display list: each screen draw adds a command (rect, blit, convex polygon) with its clipped box.
// The screen keeps its contents between frames (MIDP games may redraw only part of it), so the list
// keeps older frames' commands until a frame covers the whole screen with opaque draws: coverage is
// kept per 8x8 cell of the screen (a cell counts when an opaque rectangle or an opaque part of a
// picture covers all of it), so the check costs a few instructions per draw. (Before, it was worked
// out per pixel, and on the DS that bookkeeping cost more than the drawing.)
//
// DS: images are cut into pieces of power-of-two size (at most 256x256), uploaded to texture VRAM
// (banks A-D, 512 KB, buddy allocator, least recently used pieces evicted) in the vertical-blank
// interrupt, when the rendering engine isn't reading it. Each command becomes quads / triangles,
// drawn in order (each one nearer than the one before), orthographic, 1:1 pixels. The list is sent
// to the 3D engine at once (no wait for a vertical blank) and flushed as soon as its uploads are in.
#include <map>
#include <set>
#include <string>
#include "midp.h"
#include "plat.h"
#include "game_config.h"
#ifndef GAME_LOGICAL_H
#define GAME_LOGICAL_H GAME_CANVAS_H   // the height the game sees (getHeight, screen clip)
#endif
#ifdef GAME_M3G
#include "m3g.h"
#endif
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <cmath>
#ifdef ARM9
#include <nds.h>
#endif

uint32_t g_gpuPerf[4];   // see plat.h
#ifdef TB_DBGUP   // test only: the last 16 images uploaded (w << 16 | h, bit 31: piece newly placed)
uint32_t g_dbgUp[17];
#define TB_DBGUP_REC g_dbgUp[1 + (g_dbgUp[0]++ & 15)] = ((uint32_t)im->w << 16) | (uint32_t)im->h | (p->ver == im->ver - 1 ? 0x80000000u : 0)
#else
#define TB_DBGUP_REC (void)0
#endif
uint32_t g_dbgT[4];      // JRT_DBG test builds: any four timings, shown on the readout

namespace jrt {
#ifndef GAME_GPU
void gpu_image_freed(JImage*) {}
#else
#ifdef GAME_DUAL_SCREEN
// GAME_DUAL_SCREEN: a 256x384 canvas over both screens. The 3D engine draws one screen a frame: the
// list goes to it twice, once per half (each half's commands only), on two frames in a row; display
// capture keeps each half's picture for the other screen (see showHalf).
#ifdef GAME_SIDEWAYS
// GAME_SIDEWAYS (with GAME_DUAL_SCREEN): the console held like a book, turned a quarter to the left: a 384x256 canvas,
// columns 0-191 on the top (now left) screen, 192-383 on the touch (now right) one. The list stays in canvas
// coordinates; vtx() turns the corners: hardware x = 256 - canvas y, hardware y = canvas x.
static_assert(GAME_CANVAS_W == 384 && GAME_CANVAS_H == 256, "GAME_SIDEWAYS draws a 384x256 screen");
#define HALF_LO x0
#define HALF_HI x1
#else
static_assert(GAME_CANVAS_W == 256 && GAME_CANVAS_H == 384, "GAME_DUAL_SCREEN draws a 256x384 screen");
#define HALF_LO y0
#define HALF_HI y1
#endif
#else
static_assert(GAME_CANVAS_W == 256 && GAME_CANVAS_H == 192, "GAME_GPU draws a 256x192 screen");
#endif
constexpr int SW = GAME_CANVAS_W, SH = GAME_CANVAS_H;

struct GCmd {
    uint8_t kind, alpha, tr, n;      // kind: 0 rect, 1 blit, 2 polygon, 3 3D session (img: M3Session); alpha 0..31
    uint8_t a8;                      // alpha 0..255 (software drawing)
    uint16_t col;
    int16_t x0, y0, x1, y1;          // clipped screen box (polygon: bounding box)
    int16_t sx, sy, sw, sh, dx, dy;  // blit: source rectangle, unclipped destination top-left
    int16_t dw, dh;                  // blit: destination size when scaled (gpu_scale), 0: same as the source
    uint32_t pt;                     // polygon: its points in g_pts, screen coordinates
    jref img;
    GCmd() {}   // add() sets what each kind uses
};
// the list in drawing order: g_keep (older commands still showing), g_last (the frame shown last),
// g_dl (the frame being drawn)
static std::vector<GCmd> g_keep, g_last, g_dl;
bool gpu_more() { return false; }
static std::vector<int16_t> g_pts;   // polygon points (x, y pairs), GCmd::pt the first

// ---- per image: its texture pieces (DS)
struct ImgInfo {
    void* tex = nullptr;
    // source rectangle -> all opaque, and per row its longest run of opaque pixels (start | end << 16,
    // relative to the rectangle's left edge), for version opqVer
    struct Spans { bool full; std::vector<uint32_t> rows; };
    std::unordered_map<uint64_t, Spans> opq;
    uint32_t opqVer = 0;
};
static ImgInfo* info(JImage* im) { if (!im->gtex) im->gtex = new ImgInfo(); return (ImgInfo*)im->gtex; }
static void freeInfo(JImage* im);   // texture pieces (DS)
static const ImgInfo::Spans* spans(JImage* im, int sx, int sy, int sw, int sh) {
    if (sx < 0 || sy < 0 || sw <= 0 || sh <= 0 || sx + sw > im->w || sy + sh > im->h) return nullptr;
    ImgInfo* in = info(im);
    if (in->opqVer != im->ver) { in->opq.clear(); in->opqVer = im->ver; }
    uint64_t key = (uint64_t)(uint16_t)sx | (uint64_t)(uint16_t)sy << 16 | (uint64_t)(uint16_t)sw << 32 | (uint64_t)(uint16_t)sh << 48;
    auto it = in->opq.find(key);
    if (it != in->opq.end()) return &it->second;
    if (in->opq.size() > 4096) in->opq.clear();
    ImgInfo::Spans& r = in->opq[key];
    r.rows.resize(sh); r.full = true;
    for (int y = 0; y < sh; y++) {
        const uint16_t* q = im->px.data() + (sy + y) * im->w + sx;
        int best = 0, bs = 0, st = -1;
        for (int x = 0; x <= sw; x++) {
            if (x < sw && (q[x] & 0x8000)) { if (st < 0) st = x; continue; }
            if (st >= 0 && x - st > best) { best = x - st; bs = st; }
            st = -1;
        }
        r.rows[y] = (uint32_t)bs | (uint32_t)(bs + best) << 16;
        if (best != sw) r.full = false;
    }
    return &r;
}

void gpu_set_opaque(JImage* im) {
    ImgInfo* in = info(im);
    if (in->opqVer != im->ver) { in->opq.clear(); in->opqVer = im->ver; }
    uint64_t key = (uint64_t)(uint16_t)im->w << 32 | (uint64_t)(uint16_t)im->h << 48;
    ImgInfo::Spans& r = in->opq[key];
    r.rows.assign(im->h, (uint32_t)im->w << 16); r.full = true;
}
static int g_clears, g_flattens;
static void dropAll();
static void drawSoftware(uint16_t* dst, const std::vector<GCmd>& v);
// coverage of the frame being drawn: bit x of row y (8 words a row) = pixel (x, y) covered by an
// opaque draw (in fast memory on the DS)
#ifdef ARM9
__attribute__((section(".dtcm.bss")))   // (256x384: 12 KB of the 16; the main stack is in main RAM)
#endif
static uint32_t g_cov[SH][SW / 32];
static bool g_changed = false;   // commands added since the last present
static void cover(int x0, int y0, int x1, int y1) {   // a clipped box
    x0 = std::max(x0, 0); y0 = std::max(y0, 0); x1 = std::min(x1, SW); y1 = std::min(y1, SH);
    if (x1 <= x0 || y1 <= y0) return;
    int w0 = x0 >> 5, w1 = (x1 - 1) >> 5;
    uint32_t m0 = ~0u << (x0 & 31), m1 = ~0u >> (31 - ((x1 - 1) & 31));
    if (w0 == w1) { m0 &= m1; for (int y = y0; y < y1; y++) g_cov[y][w0] |= m0; return; }
    for (int y = y0; y < y1; y++) {
        uint32_t* r = g_cov[y];
        r[w0] |= m0;
        for (int w = w0 + 1; w < w1; w++) r[w] = ~0u;
        r[w1] |= m1;
    }
}
static void flushRun();
#if defined(GAME_DUAL_SCREEN) && defined(ARM9)
static bool g_botPending = false, g_inPresent = false;   // the bottom half waits to be sent
#ifdef J2_TRACE
volatile unsigned g_trc[512]; volatile unsigned g_trcN = 0; extern volatile uint32_t g_vblTrc;   // test builds: when things happen: vblank << 16 | line << 4 | what
void trc(int k) { g_trc[g_trcN++ & 511] = g_vblTrc << 16 | (REG_VCOUNT & 0x1ff) << 4 | k; }
#define TRC(k) trc(k)
#else
#define TRC(k)
#endif
void gpu_poll();
#endif
static GCmd& add(uint8_t kind, int x0, int y0, int x1, int y1, int alpha8, bool opaque) {
#if defined(GAME_DUAL_SCREEN) && defined(ARM9)
    if (g_botPending && !g_inPresent) gpu_poll();   // while the game draws its next frame
#endif
    flushRun();
    g_changed = true;
    if (opaque) {
        if (x0 <= 0 && y0 <= 0 && x1 >= SW && y1 >= SH) { dropAll(); g_clears++; }   // hides all drawn before it
    }
    g_dl.emplace_back();
    GCmd& c = g_dl.back();
    c.kind = kind; c.alpha = (uint8_t)((alpha8 * 31 + 127) / 255); c.a8 = (uint8_t)std::min(alpha8, 255); c.tr = 0; c.n = 0;
    c.x0 = x0; c.y0 = y0; c.x1 = x1; c.y1 = y1; c.dw = c.dh = 0;
    return c;
}
// gpu_scale: draws scaled by g_sn / g_sd about the top-left corner (0: off). A canvas coordinate v goes
// to the screen pixel edge round(v * g_sn / g_sd); shared edges round the same way, so nothing gaps.
static int g_sn = 0, g_sd = 0;
static inline int sc(int v) {
    long long a = 2LL * v * g_sn + g_sd, b = 2LL * g_sd;
    return (int)(a >= 0 ? a / b : -((-a + b - 1) / b));
}
static inline void scBox(int& x0, int& x1) { int a = sc(x0), b = sc(x1); if (b <= a) b = a + 1; x0 = a; x1 = b; }   // at least a pixel
void gpu_scale(int num, int den) {
    if (num == den) num = den = 0;
    if (num == g_sn && den == g_sd) return;
    flushRun();
    g_sn = num; g_sd = den;
}

// Runs of small opaque rectangles (pixels and short lines: line-drawn text, outlines) are drawn on
// the CPU into one small picture, a "patch", drawn as one textured quad; a patch that comes out the
// same as one of the last frame is that picture again (nothing to upload).
struct RunRect { int16_t x0, y0, x1, y1; uint16_t col; };
static std::vector<RunRect> g_run;
static int g_rx0, g_ry0, g_rx1, g_ry1;
static std::vector<jref> g_patches, g_patchesPrev;
static std::vector<uint64_t> g_runSig, g_runSigPrev;   // runs drawn as plain rectangles
static void flushRun() {
    if (g_run.empty()) return;
    static std::vector<RunRect> run; run.clear(); run.swap(g_run);
    if (run.size() <= 3) {
        for (const RunRect& r : run) { GCmd& c = add(0, r.x0, r.y0, r.x1, r.y1, 255, false); c.col = r.col; }
        return;
    }
    int w = g_rx1 - g_rx0, h = g_ry1 - g_ry0;
#ifndef ARM9
    if (getenv("JRT_RUNLOG")) { long a = 0; for (const RunRect& r : run) a += (r.x1 - r.x0) * (r.y1 - r.y0); fprintf(stderr, "RUN %zu rects area %ld box %d,%d %dx%d\n", run.size(), a, g_rx0, g_ry0, w, h); }
#endif
    static std::vector<uint16_t> px; px.assign((size_t)w * h, 0);
    for (const RunRect& r : run)
        for (int y = r.y0; y < r.y1; y++) { uint16_t* d = px.data() + (y - g_ry0) * w + (r.x0 - g_rx0); for (int x = r.x0; x < r.x1; x++) *d++ = r.col | 0x8000; }
    JImage* im = nullptr;
    for (jref& q : g_patchesPrev) {
        JImage* p = (JImage*)q.get();
        if (p && p->w == w && p->h == h && !memcmp(p->px.data(), px.data(), px.size() * 2)) { im = p; g_patches.push_back(q); q = jref(); break; }
    }
    if (!im) {
        // a run whose pixels change from frame to frame (sparkles, effects) would be a new picture to
        // upload every frame: small ones go out as plain rectangles until they come out the same
        // two frames running, then become a patch
        uint64_t sig = 1469598103934665603ull ^ ((uint64_t)(uint16_t)g_rx0 | (uint64_t)(uint16_t)g_ry0 << 16 | (uint64_t)w << 32 | (uint64_t)h << 48);
        for (uint16_t v : px) sig = (sig ^ v) * 1099511628211ull;
        bool seen = false;
        for (uint64_t q : g_runSigPrev) if (q == sig) { seen = true; break; }
        g_runSig.push_back(sig);
        if (!seen) {
            // neighbours drawn one after the other in one colour make one rectangle (rows of a
            // line, pixels of a column)
            static std::vector<RunRect> m; m.clear();
            for (const RunRect& r : run) {
                if (!m.empty()) {
                    RunRect& l = m.back();
                    if (l.col == r.col && l.x0 == r.x0 && l.x1 == r.x1 && l.y1 == r.y0) { l.y1 = r.y1; continue; }
                    if (l.col == r.col && l.y0 == r.y0 && l.y1 == r.y1 && l.x1 == r.x0) { l.x1 = r.x1; continue; }
                }
                m.push_back(r);
            }
#ifndef ARM9
            if (getenv("JRT_RUNLOG")) fprintf(stderr, "  merged %zu\n", m.size());
#endif
            if (m.size() <= 160) {
                for (const RunRect& r : m) { GCmd& c = add(0, r.x0, r.y0, r.x1, r.y1, 255, false); c.col = r.col; }
                return;
            }
        }
        im = new JImage(); g_patches.push_back(jref(im)); im->w = w; im->h = h; im->px = px;
    }
    GCmd& c = add(1, g_rx0, g_ry0, g_rx1, g_ry1, 255, false);
    c.tr = 0; c.sx = 0; c.sy = 0; c.sw = w; c.sh = h; c.dx = g_rx0; c.dy = g_ry0; c.img = jref(im);
}

// Bands: g_band holds g_nband triples (y0, y1, dy).
static int g_band[24], g_nband = 0;
void gpu_bands(const int* b, int n) {
    flushRun();
    g_nband = n > 8 ? 8 : n;
    for (int i = 0; i < g_nband * 3; i++) g_band[i] = b[i];
}
static void rectRaw(int x0, int y0, int x1, int y1, uint16_t col, int alpha8);
void gpu_rect(int x0, int y0, int x1, int y1, uint16_t col, int alpha8) {
    if (x1 <= x0 || y1 <= y0 || alpha8 <= 0) return;
    if (!g_nband) { rectRaw(x0, y0, x1, y1, col, alpha8); return; }
    for (int i = 0; i < g_nband; i++) {
        const int* b = g_band + i * 3;
        int a = std::max(y0, b[0]), e = std::min(y1, b[1]);
        if (a < e) rectRaw(x0, a + b[2], x1, e + b[2], col, alpha8);
    }
}
void gpu_clear_rows(int y0, int y1) { if (y1 > y0) rectRaw(0, y0, SW, y1, 0, 255); }
static void rectRaw(int x0, int y0, int x1, int y1, uint16_t col, int alpha8) {
    if (g_sd) { scBox(x0, x1); scBox(y0, y1); }
    if (alpha8 >= 250 && (x1 - x0) * (y1 - y0) <= 64) {
        if (g_run.empty()) { g_rx0 = x0; g_ry0 = y0; g_rx1 = x1; g_ry1 = y1; }
        int nx0 = std::min(g_rx0, x0), ny0 = std::min(g_ry0, y0), nx1 = std::max(g_rx1, x1), ny1 = std::max(g_ry1, y1);
        if ((nx1 - nx0) * (ny1 - ny0) > 128 * 64) { flushRun(); nx0 = x0; ny0 = y0; nx1 = x1; ny1 = y1; }   // keep patches small
        g_rx0 = nx0; g_ry0 = ny0; g_rx1 = nx1; g_ry1 = ny1;
        g_run.push_back({(int16_t)x0, (int16_t)y0, (int16_t)x1, (int16_t)y1, col});
        return;
    }
    // a run of 1-pixel rows of the same colour (span fills): grow the last rectangle instead
    if (!g_dl.empty()) {
        GCmd& l = g_dl.back();
        if (l.kind == 0 && l.col == col && l.alpha == (uint8_t)((alpha8 * 31 + 127) / 255) && l.x0 == x0 && l.x1 == x1 && l.y1 == y0 && alpha8 >= 250) {
            l.y1 = y1; return;
        }
    }
    GCmd& c = add(0, x0, y0, x1, y1, alpha8, alpha8 >= 250);
    c.col = col;
}

static void blitRaw(JImage* im, int sx, int sy, int sw, int sh, int tr, int x, int y, int x0, int y0, int x1, int y1, int alpha8);
void gpu_blit(JImage* im, int sx, int sy, int sw, int sh, int tr, int x, int y, int x0, int y0, int x1, int y1, int alpha8) {
    if (x1 <= x0 || y1 <= y0 || alpha8 <= 0) return;
    if (!g_nband) { blitRaw(im, sx, sy, sw, sh, tr, x, y, x0, y0, x1, y1, alpha8); return; }
    for (int i = 0; i < g_nband; i++) {
        const int* b = g_band + i * 3;
        int a = std::max(y0, b[0]), e = std::min(y1, b[1]);
        if (a < e) blitRaw(im, sx, sy, sw, sh, tr, x, y + b[2], x0, a + b[2], x1, e + b[2], alpha8);
    }
}
static void blitRaw(JImage* im, int sx, int sy, int sw, int sh, int tr, int x, int y, int x0, int y0, int x1, int y1, int alpha8) {
    int dw = 0, dh = 0;
    if (g_sd) {   // the destination box and the clip box, scaled
        int W = tr <= 3 ? sw : sh, H = tr <= 3 ? sh : sw;
        int X0 = x, X1 = x + W, Y0 = y, Y1 = y + H;
        scBox(X0, X1); scBox(Y0, Y1);
        int cx0 = x0 <= x ? X0 : sc(x0), cx1 = x1 >= x + W ? X1 : sc(x1);
        int cy0 = y0 <= y ? Y0 : sc(y0), cy1 = y1 >= y + H ? Y1 : sc(y1);
        x0 = std::max(cx0, X0); x1 = std::min(cx1, X1); y0 = std::max(cy0, Y0); y1 = std::min(cy1, Y1);
        if (x1 <= x0 || y1 <= y0) return;
        x = X0; y = Y0; dw = X1 - X0; dh = Y1 - Y0;
        if (dw == W && dh == H) dw = dh = 0;
    }
    // a fully opaque source rectangle (checked once per rectangle and image version)
    const ImgInfo::Spans* sp = alpha8 >= 250 && tr <= 3 ? spans(im, sx, sy, sw, sh) : nullptr;
    bool op = sp && sp->full;
    GCmd& c = add(1, x0, y0, x1, y1, alpha8, op);
    c.n = op;   // (blits: 1 = opaque source)
    c.tr = tr; c.sx = sx; c.sy = sy; c.sw = sw; c.sh = sh; c.dx = x; c.dy = y; c.dw = dw; c.dh = dh;
    c.img = jref(im);
}

// Convex polygon: clipped against the clip box (Sutherland-Hodgman) into one command.
// Sutherland-Hodgman against [L,R]x[T,B]; returns the point count (out: up to n+4 points)
static int clipPoly(const int* ix, const int* iy, int n, int L, int T, int R, int B, int* ox, int* oy) {
    bool in = true;
    for (int i = 0; i < n; i++) if (ix[i] < L || ix[i] > R || iy[i] < T || iy[i] > B) { in = false; break; }
    if (in) { if (ox != ix) { memcpy(ox, ix, sizeof(int) * n); memcpy(oy, iy, sizeof(int) * n); } return n; }
    int ax[32], ay[32], bx[32], by[32], m = n;
    memcpy(ax, ix, sizeof(int) * n); memcpy(ay, iy, sizeof(int) * n);
    for (int pl = 0; pl < 4 && m > 0; pl++) {
        int k = 0;
        for (int i = 0; i < m; i++) {
            int j = i + 1 == m ? 0 : i + 1;
            int px0 = ax[i], py0 = ay[i], px1 = ax[j], py1 = ay[j];
            auto in = [&](int px, int py) { return pl == 0 ? px >= L : pl == 1 ? px <= R : pl == 2 ? py >= T : py <= B; };
            bool i0 = in(px0, py0), i1 = in(px1, py1);
            if (i0) { bx[k] = px0; by[k] = py0; k++; }
            if (i0 != i1) {
                int e = pl == 0 ? L : pl == 1 ? R : pl == 2 ? T : B;
                if (pl < 2) { bx[k] = e; by[k] = py0 + (int)((long long)(py1 - py0) * (e - px0) / (px1 - px0)); }
                else { by[k] = e; bx[k] = px0 + (int)((long long)(px1 - px0) * (e - py0) / (py1 - py0)); }
                k++;
            }
        }
        m = k; memcpy(ax, bx, sizeof(int) * m); memcpy(ay, by, sizeof(int) * m);
    }
    memcpy(ox, ax, sizeof(int) * m); memcpy(oy, ay, sizeof(int) * m);
    return m;
}
static bool polyCmd(int* ax, int* ay, int n, int L, int T, int R, int B, uint16_t col, int alpha8);
bool gpu_poly(JGraphics* g, const int* xs, const int* ys, int n, uint16_t col, int alpha8) {
    if (n < 3 || n > 28) return false;
    // Drawn as a fan of triangles from the first point. That fills the same pixels when every fan
    // triangle turns the same way and the outline goes round once (x and y each change direction
    // at most twice): convex polygons, and arc outlines whose rounded points dent by a pixel.
    int sign = 0, xch = 0, ych = 0, pdx = 0, pdy = 0;
    bool small = true;
    for (int i = 0; i < n; i++) if (xs[i] < -8000 || xs[i] > 8000 || ys[i] < -8000 || ys[i] > 8000) { small = false; break; }
    for (int i = 1; i + 1 < n; i++) {
        int dx0 = xs[i] - xs[0], dy0 = ys[i] - ys[0], dx1 = xs[i + 1] - xs[0], dy1 = ys[i + 1] - ys[0];
        int s;
        if (small) { int cr = dx0 * dy1 - dy0 * dx1; s = cr > 0 ? 1 : cr < 0 ? -1 : 0; }
        else { long long cr = (long long)dx0 * dy1 - (long long)dy0 * dx1; s = cr > 0 ? 1 : cr < 0 ? -1 : 0; }
        if (s) { if (sign && s != sign) return false; sign = s; }
    }
    for (int i = 0; i < n; i++) {
        int j = i + 1 == n ? 0 : i + 1;
        int ax = xs[j] - xs[i], ay = ys[j] - ys[i];
        if (ax) { if (pdx && (ax > 0) != (pdx > 0)) xch++; pdx = ax; }
        if (ay) { if (pdy && (ay > 0) != (pdy > 0)) ych++; pdy = ay; }
    }
    if (!sign) return true;            // all points on a line: nothing to fill
    if (xch > 2 || ych > 2) return false;
    int ax[32], ay[32];
    for (int i = 0; i < n; i++) { ax[i] = xs[i] + g->tx; ay[i] = ys[i] + g->ty; }
    int L = g->cx, T = g->cy, R = g->cx + g->cw, B = g->cy + g->ch;
    if (g_sd) { for (int i = 0; i < n; i++) { ax[i] = sc(ax[i]); ay[i] = sc(ay[i]); } L = sc(L); T = sc(T); R = sc(R); B = sc(B); }
    if (g_nband) {   // each band's part: its rows as the clip box, moved by its dy
        int sx[32], sy[32], nb = g_nband; bool ok = true;
        memcpy(sx, ax, sizeof(int) * n); memcpy(sy, ay, sizeof(int) * n);
        g_nband = 0;
        for (int i = 0; i < nb && ok; i++) {
            const int* b = g_band + i * 3;
            int t = std::max(T, b[0]), e = std::min(B, b[1]);
            if (t >= e) continue;
            for (int k = 0; k < n; k++) { ax[k] = sx[k]; ay[k] = sy[k] + b[2]; }
            ok = polyCmd(ax, ay, n, L, t + b[2], R, e + b[2], col, alpha8);
        }
        g_nband = nb;
        return ok;
    }
    return polyCmd(ax, ay, n, L, T, R, B, col, alpha8);
}
static bool polyCmd(int* ax, int* ay, int n, int L, int T, int R, int B, uint16_t col, int alpha8) {
    int bx[32], by[32], m = n;
    int ox[28], oy[28];
    memcpy(ox, ax, sizeof(int) * n); memcpy(oy, ay, sizeof(int) * n);
    m = clipPoly(ax, ay, m, L, T, R, B, bx, by);
    memcpy(ax, bx, sizeof(int) * m); memcpy(ay, by, sizeof(int) * m);
    if (m < 3) return true;
    if (m > 32) return false;
    int x0 = ax[0], x1 = ax[0], y0 = ay[0], y1 = ay[0];
    for (int i = 1; i < m; i++) { x0 = std::min(x0, ax[i]); x1 = std::max(x1, ax[i]); y0 = std::min(y0, ay[i]); y1 = std::max(y1, ay[i]); }
    if (x1 <= x0 || y1 <= y0) return true;
    for (int i = 0; i < n; i++) if (ox[i] < -16000 || ox[i] > 16000 || oy[i] < -16000 || oy[i] > 16000) return false;
    GCmd& c = add(2, x0, y0, x1, y1, alpha8, false);
    // the polygon as given, with its clip rectangle (software drawing then fills exactly the same pixels)
    c.col = col; c.tr = 1; c.n = n; c.sx = L; c.sy = T; c.sw = R - L; c.sh = B - T;
    c.pt = (uint32_t)g_pts.size();
    for (int i = 0; i < n; i++) { g_pts.push_back((int16_t)ox[i]); g_pts.push_back((int16_t)oy[i]); }
    return true;
}

// start of a frame's list: the patches of the frame before stay comparable for one frame
// the frame drawn since the last present: when it covered the whole screen, the commands before it
// are hidden. false: nothing new to show.
static std::vector<jref> g_dropped;   // images of dropped commands (DS: the hardware may still draw them)
// keep the unmarked commands of v (in order) at the end of out, the marked ones dropped
static void keepUnmarked(std::vector<GCmd>& v, const uint8_t* marks, std::vector<GCmd>& out) {
    if (&v == &out) {
        size_t w = 0;
        for (size_t i = 0; i < v.size(); i++) {
            if (marks[i]) { if (v[i].img) g_dropped.push_back(std::move(v[i].img)); continue; }
            if (w != i) v[w] = std::move(v[i]);
            w++;
        }
        v.resize(w);
        return;
    }
    for (size_t i = 0; i < v.size(); i++) {
        if (marks[i]) { if (v[i].img) g_dropped.push_back(std::move(v[i].img)); }
        else out.push_back(std::move(v[i]));
    }
    v.clear();
}
static void dropList(std::vector<GCmd>& v) { for (GCmd& c : v) if (c.img) g_dropped.push_back(std::move(c.img)); v.clear(); }
static void dropAll() { dropList(g_keep); dropList(g_last); dropList(g_dl); }
// polygon points of dropped commands: rebuilt now and then
static void compactPts() {
    static size_t limit = 8192;
    if (g_pts.size() < limit) return;
    std::vector<int16_t> pts;
    for (auto* v : {&g_keep, &g_last, &g_dl})
        for (GCmd& c : *v) if (c.kind == 2) { uint32_t p = (uint32_t)pts.size(); pts.insert(pts.end(), g_pts.begin() + c.pt, g_pts.begin() + c.pt + 2 * c.n); c.pt = p; }
    g_pts.swap(pts);
    limit = std::max<size_t>(8192, 2 * g_pts.size());
}
static bool boxCovered(const GCmd& c) {
    int x0 = std::max<int>(c.x0, 0), y0 = std::max<int>(c.y0, 0), x1 = std::min<int>(c.x1, SW), y1 = std::min<int>(c.y1, SH);
    if (x1 <= x0 || y1 <= y0) return true;
    int w0 = x0 >> 5, w1 = (x1 - 1) >> 5;
    uint32_t m0 = ~0u << (x0 & 31), m1 = ~0u >> (31 - ((x1 - 1) & 31));
    if (w0 == w1) m0 &= m1;
    for (int y = y0; y < y1; y++) {
        const uint32_t* r = g_cov[y];
        if ((r[w0] & m0) != m0) return false;
        if (w1 > w0) {
            for (int w = w0 + 1; w < w1; w++) if (r[w] != ~0u) return false;
            if ((r[w1] & m1) != m1) return false;
        }
    }
    return true;
}
// the same opaque draw again: the later one sets the same pixels to the same values
static uint64_t cmdHash(const GCmd& c) {
    uint64_t h = (uint64_t)c.kind | (uint64_t)c.tr << 8 | (uint64_t)(uint16_t)c.x0 << 16 | (uint64_t)(uint16_t)c.y0 << 32 | (uint64_t)(uint16_t)c.x1 << 48;
    uint64_t col = c.kind == 0 ? c.col : 0;
    h ^= ((uint64_t)(uint16_t)c.y1 | col << 16 | (c.kind ? (uint64_t)(uint16_t)c.sx << 32 | (uint64_t)(uint16_t)c.sy << 48 : 0)) * 0x9E3779B97F4A7C15ull;
    if (c.kind) h ^= ((uint64_t)(uintptr_t)c.img.get() + ((uint64_t)(uint16_t)c.dx << 40) + ((uint64_t)(uint16_t)c.dy << 52)) * 0xC2B2AE3D27D4EB4Full;
    return h;
}
static bool sameCmd(const GCmd& a, const GCmd& b) {
    if (a.kind != b.kind || a.alpha != b.alpha || a.x0 != b.x0 || a.y0 != b.y0 || a.x1 != b.x1 || a.y1 != b.y1) return false;
    if (a.kind == 0) return a.col == b.col;
    return a.img.get() == b.img.get() && a.tr == b.tr && a.sx == b.sx && a.sy == b.sy && a.sw == b.sw && a.sh == b.sh && a.dx == b.dx && a.dy == b.dy && a.dw == b.dw && a.dh == b.dh;
}
// older commands hidden by the frame drawn since the last present: drawn again by it, or under its
// opaque pixels (opaque rectangles and fully opaque pictures first; pictures with transparent
// pixels, per row, only where older commands are still left). If many older ones are left, they
// are drawn into one picture.
struct Again { uint64_t h; uint32_t gen, i; };
static Again g_again[1024];
static uint32_t g_againGen = 0;
static void coverSpans(const GCmd& c, int Y0, int Y1) {   // a blit with transparent pixels, rows [Y0, Y1)
    JImage* im = (JImage*)c.img.get();
    const ImgInfo::Spans* sp = spans(im, c.sx, c.sy, c.sw, c.sh);
    if (!sp) return;
    int y0 = std::max<int>(c.y0, Y0), y1 = std::min<int>(c.y1, Y1);
    for (int y = y0; y < y1; y++) {
        int r = (c.tr & 1) ? c.sh - 1 - (y - c.dy) : y - c.dy;
        if (r < 0 || r >= c.sh) continue;
        int a = sp->rows[r] & 0xffff, b = sp->rows[r] >> 16;
        if (b <= a) continue;
        int X0 = (c.tr & 2) ? c.dx + c.sw - b : c.dx + a, X1 = (c.tr & 2) ? c.dx + c.sw - a : c.dx + b;
        X0 = std::max<int>(X0, c.x0); X1 = std::min<int>(X1, c.x1);
        if (X1 > X0) cover(X0, y, X1, y + 1);
    }
}
static void pruneOld() {
    size_t nk = g_keep.size(), nl = g_last.size(), nOld = nk + nl, n = g_dl.size();
    if (!nOld) return;
    auto old = [&](size_t i) -> const GCmd& { return i < nk ? g_keep[i] : g_last[i - nk]; };
    // 1. drawn again
    if (++g_againGen == 0) { memset(g_again, 0, sizeof g_again); g_againGen = 1; }
    for (size_t i = 0; i < n; i++) {
        const GCmd& c = g_dl[i];
        if (c.alpha != 31 || c.kind > 1) continue;
        uint64_t h = cmdHash(c);
        for (uint32_t k = (uint32_t)h & 1023, t = 0; t < 8; t++, k = (k + 1) & 1023)
            if (g_again[k].gen != g_againGen) { g_again[k] = {h, g_againGen, (uint32_t)i}; break; }
    }
    static std::vector<uint8_t> marks;
    marks.assign(nOld, 0);
    size_t left = 0;
    for (size_t i = 0; i < nOld; i++) {
        const GCmd& c = old(i);
        bool again = false;
        if (c.alpha == 31 && c.kind < 2) {
            uint64_t h = cmdHash(c);
            for (uint32_t k = (uint32_t)h & 1023, t = 0; t < 8 && g_again[k].gen == g_againGen; t++, k = (k + 1) & 1023)
                if (g_again[k].h == h && sameCmd(c, g_dl[g_again[k].i])) { again = true; break; }
        }
        if (again) marks[i] = 1; else left++;
    }
    // 2. under opaque rectangles and opaque pictures
    if (left) {
        memset(g_cov, 0, sizeof g_cov);
        for (size_t i = 0; i < n; i++) {
            const GCmd& c = g_dl[i];
            if (c.alpha == 31 && (c.kind == 0 || (c.kind == 1 && c.n == 1))) cover(c.x0, c.y0, c.x1, c.y1);
        }
        int Y0 = SH, Y1 = 0, X0 = SW, X1 = 0;
        left = 0;
        for (size_t i = 0; i < nOld; i++) {
            if (marks[i]) continue;
            const GCmd& c = old(i);
            if (boxCovered(c)) { marks[i] = 1; continue; }
            left++; Y0 = std::min<int>(Y0, c.y0); Y1 = std::max<int>(Y1, c.y1); X0 = std::min<int>(X0, c.x0); X1 = std::max<int>(X1, c.x1);
        }
        // 3. under the opaque parts of pictures with transparent pixels, near what is left
        if (left) {
            Y0 = std::max(Y0, 0); Y1 = std::min(Y1, SH);
            for (size_t i = 0; i < n; i++) {
                const GCmd& c = g_dl[i];
                if (c.alpha != 31 || c.kind != 1 || c.n == 1 || c.tr > 3 || c.dw) continue;
                if (c.y1 <= Y0 || c.y0 >= Y1 || c.x1 <= X0 || c.x0 >= X1) continue;
                coverSpans(c, Y0, Y1);
            }
            for (size_t i = 0; i < nOld; i++) if (!marks[i] && boxCovered(old(i))) marks[i] = 1;
        }
    }
    keepUnmarked(g_keep, marks.data(), g_keep);
    keepUnmarked(g_last, marks.data() + nk, g_keep);
    if (g_keep.size() > 600) {   // flatten: the older commands drawn once, on the CPU, into one picture
        JImage* im = new JImage(); im->w = SW; im->h = SH; im->px.assign(SW * SH, 0x8000);
        drawSoftware(im->px.data(), g_keep);
        dropList(g_keep);
        GCmd c; c.kind = 1; c.alpha = 31; c.a8 = 255; c.tr = 0; c.n = 1; c.x0 = 0; c.y0 = 0; c.x1 = SW; c.y1 = SH;
        c.col = 0; c.pt = 0; c.sx = 0; c.sy = 0; c.sw = SW; c.sh = SH; c.dx = 0; c.dy = 0; c.dw = c.dh = 0; c.img = jref(im);
        g_keep.push_back(std::move(c));
        g_flattens++;
    }
}
void gpu_freeze_rows(int y0, int y1) {
    y0 = std::max(y0, 0); y1 = std::min(y1, SH);
    if (y1 <= y0) return;
    flushRun();
    std::vector<uint16_t> buf(SW * SH, 0x8000);
    drawSoftware(buf.data(), g_keep); drawSoftware(buf.data(), g_last);
    JImage* im = new JImage(); im->w = SW; im->h = y1 - y0;
    im->px.assign(buf.begin() + y0 * SW, buf.begin() + y1 * SW);
    auto strip = [&](std::vector<GCmd>& v) {
        std::vector<GCmd> k;
        for (GCmd& c : v) {
            if (c.y0 >= y0 && c.y1 <= y1) { if (c.img) g_dropped.push_back(std::move(c.img)); }
            else k.push_back(std::move(c));
        }
        v.swap(k);
    };
    strip(g_keep); strip(g_last);
    GCmd c; c.kind = 1; c.alpha = 31; c.a8 = 255; c.tr = 0; c.n = 1; c.x0 = 0; c.y0 = y0; c.x1 = SW; c.y1 = y1;
    c.col = 0; c.pt = 0; c.sx = 0; c.sy = 0; c.sw = SW; c.sh = y1 - y0; c.dx = 0; c.dy = y0; c.dw = c.dh = 0; c.img = jref(im);
    g_keep.insert(g_keep.begin(), std::move(c));
    g_changed = true;
}
// GAME_TWEEN: the frame before g_last, as drawn (no references: matching only)
struct GLite { uint8_t kind, alpha, tr, n, a8; uint16_t col; int16_t x0, y0, x1, y1, sx, sy, sw, sh, dx, dy; uint32_t pt; JImage* img; };
static std::vector<GLite> g_prev;
static void tweenMatch();
#ifdef J2_TRACE
volatile uint32_t g_vblTrc = 0;
#endif
static bool beginList() {
    flushRun();
    g_patchesPrev.swap(g_patches); g_patches.clear(); g_runSigPrev.swap(g_runSig); g_runSig.clear();
    if (!g_changed) return false;
    g_changed = false;
#ifdef GAME_TWEEN
    g_prev.resize(g_last.size());
    for (size_t i = 0; i < g_last.size(); i++) {
        const GCmd& c = g_last[i]; GLite& l = g_prev[i];
        l = {c.kind, c.alpha, c.tr, c.n, c.a8, c.col, c.x0, c.y0, c.x1, c.y1, c.sx, c.sy, c.sw, c.sh, c.dx, c.dy, c.pt, (JImage*)c.img.get()};
    }
#endif
    pruneOld();
    dropList(g_last);   // (moved-from: empty)
    g_last.swap(g_dl);
    compactPts();
#ifdef GAME_TWEEN
    tweenMatch();
#endif
    return true;
}
// ---- in-between frames (GAME_TWEEN): the game moves things once per tick (25 a second for a 40 ms tick). The
// screen can show more: between two ticks' lists, each picture (or rectangle) found in both is drawn
// part of the way from where it was to where it is now. Pictures are matched by what they show
// (image, source rectangle, flip, alpha); pictures shown many times (tiles, letters) by the movement
// most of them share (one scrolling layer). Shown one tick late, so the movement is never guessed.
struct TMove {
    int16_t mx, my;          // movement from the frame before (g_last: added to the place then)
    int16_t L, T, R, B;      // clip edges known from either frame
    bool moves;
};
struct TLeave { int after; int prev; int16_t mx, my; };
static JImage* imgOf(const GCmd& c) { return (JImage*)c.img.get(); }
static JImage* imgOf(const GLite& c) { return c.img; }   // a picture gone since: drawn moving on, after g_last[after]
static std::vector<TMove> g_tmove;
static std::vector<TLeave> g_tleave;
static bool g_tween;          // in-between frames make sense for this list
static int g_tweenMatched, g_tweenCmds;
template <class C> static uint64_t tkey(const C& c) {
    uint64_t h;
    if (c.kind == 1) h = (uint64_t)(uintptr_t)imgOf(c) * 0x9E3779B97F4A7C15ull ^ ((uint64_t)(uint16_t)c.sx << 1) ^ ((uint64_t)(uint16_t)c.sy << 17) ^ ((uint64_t)(uint16_t)c.sw << 33) ^ ((uint64_t)(uint16_t)c.sh << 47) ^ ((uint64_t)c.tr << 61);
    else h = 0x51ED27ull ^ ((uint64_t)c.col << 8) ^ ((uint64_t)(uint16_t)(c.x1 - c.x0) << 24) ^ ((uint64_t)(uint16_t)(c.y1 - c.y0) << 40);
    return (h ^ ((uint64_t)c.alpha << 56) ^ c.kind) * 0xff51afd7ed558ccdull;
}
template <class C> static void tpos(const C& c, int& x, int& y) { if (c.kind == 1) { x = c.dx; y = c.dy; } else { x = c.x0; y = c.y0; } }
template <class C> static void tsize(const C& c, int& w, int& h) { if (c.kind != 1) { w = c.x1 - c.x0; h = c.y1 - c.y0; } else if (c.tr <= 3) { w = c.sw; h = c.sh; } else { w = c.sh; h = c.sw; } }
template <class C> static void tclip(const C& c, TMove& m) {   // clip edges this command shows (blits: box smaller than the picture)
    if (c.kind != 1) return;
    int w, h; tsize(c, w, h);
    if (c.x0 > c.dx) m.L = std::max<int>(m.L, c.x0);
    if (c.y0 > c.dy) m.T = std::max<int>(m.T, c.y0);
    if (c.x1 < c.dx + w) m.R = std::min<int>(m.R, c.x1);
    if (c.y1 < c.dy + h) m.B = std::min<int>(m.B, c.y1);
}
static std::vector<GCmd> g_leaveCmd;   // the pictures gone since, as commands (parallel to g_tleave)
static void tweenMatch() {
    const size_t n = g_last.size(), np = g_prev.size();
    g_tmove.assign(n, TMove{0, 0, -32768, -32768, 32767, 32767, false});
    g_tleave.clear(); g_leaveCmd.clear();
    g_tween = false; g_tweenMatched = 0; g_tweenCmds = (int)n;
    if (!n || !np) return;
    struct KI { uint64_t k; int i; };
    struct PI { uint32_t pos; int i; };   // a picture of the frame before by place (y, x biased), in one group
    static std::vector<KI> cur, prv;
    static std::vector<PI> pp;
    static std::vector<int> pmatch;   // prev -> cur
    static std::vector<uint8_t> used, got;
    cur.clear(); prv.clear();
    for (size_t i = 0; i < n; i++) if (g_last[i].kind <= 1) cur.push_back({tkey(g_last[i]), (int)i});
    for (size_t i = 0; i < np; i++) if (g_prev[i].kind <= 1) prv.push_back({tkey(g_prev[i]), (int)i});
    auto byKey = [](const KI& a, const KI& b) { return a.k < b.k || (a.k == b.k && a.i < b.i); };
    std::sort(cur.begin(), cur.end(), byKey); std::sort(prv.begin(), prv.end(), byKey);
    pmatch.assign(np, -1); used.assign(np, 0); got.assign(n, 0);
    auto pk = [](int x, int y) { return (uint32_t)(y + 32768) << 16 | (uint32_t)(x + 32768); };
    int matched = 0, moving = 0;
    size_t a = 0, b = 0;
    while (a < cur.size()) {
        size_t a1 = a; while (a1 < cur.size() && cur[a1].k == cur[a].k) a1++;
        while (b < prv.size() && prv[b].k < cur[a].k) b++;
        size_t b1 = b; while (b1 < prv.size() && prv[b1].k == cur[a].k) b1++;
        if (b1 > b) {
            const int nc = (int)(a1 - a), npg = (int)(b1 - b);
            pp.clear();
            for (size_t j = b; j < b1; j++) { int px, py; tpos(g_prev[prv[j].i], px, py); pp.push_back({pk(px, py), prv[j].i}); }
            std::sort(pp.begin(), pp.end(), [](const PI& x, const PI& y) { return x.pos < y.pos; });
            auto find = [&](int x, int y) -> int {   // an unused one of the frame before exactly at (x, y)
                uint32_t k = pk(x, y);
                auto it = std::lower_bound(pp.begin(), pp.end(), k, [](const PI& e, uint32_t v) { return e.pos < v; });
                for (; it != pp.end() && it->pos == k; ++it) if (!used[it->i]) return it->i;
                return -1;
            };
            // the movement most of the group shares: nearest in the frame before, for up to 12 of them
            int bestN = 0, gx = 0, gy = 0;
            {
                uint32_t ds[12]; int nd = 0;
                for (size_t i = a; i < a1 && nd < 12; i++) {
                    int x, y; tpos(g_last[cur[i].i], x, y);
                    int bd = 1 << 30, bx = 0, by = 0;
                    for (const PI& e : pp) { int px = (int)(e.pos & 0xffff) - 32768, py = (int)(e.pos >> 16) - 32768; int d = abs(x - px) + abs(y - py); if (d < bd) { bd = d; bx = x - px; by = y - py; } }
                    ds[nd++] = (uint32_t)(uint16_t)bx << 16 | (uint16_t)by;
                }
                std::sort(ds, ds + nd);
                for (int i = 0; i < nd;) {
                    int j = i; while (j < nd && ds[j] == ds[i]) j++;
                    int cx = (int16_t)(ds[i] >> 16), cy = (int16_t)ds[i];
                    if (j - i > bestN || (j - i == bestN && abs(cx) + abs(cy) < abs(gx) + abs(gy))) { bestN = j - i; gx = cx; gy = cy; }
                    i = j;
                }
            }
            bool layer = bestN >= 2 && nc >= 2;   // many alike moving together: tiles of one layer
            for (size_t i = a; i < a1; i++) {
                const GCmd& c = g_last[cur[i].i];
                int x, y; tpos(c, x, y);
                int pick = find(x - gx, y - gy);
                for (int r = 1; r <= 2 && pick < 0; r++)   // near the shared movement
                    for (int ddy = -r; ddy <= r && pick < 0; ddy++) for (int ddx = -r; ddx <= r && pick < 0; ddx++)
                        if (abs(ddx) == r || abs(ddy) == r) pick = find(x - gx + ddx, y - gy + ddy);
                if (pick < 0 && (!layer || nc <= 4)) {   // few alike: the nearest, if near enough
                    int best = 1 << 30;
                    for (const PI& e : pp) {
                        if (used[e.i]) continue;
                        int mx = x - ((int)(e.pos & 0xffff) - 32768), my = y - ((int)(e.pos >> 16) - 32768);
                        if (abs(mx) > 40 || abs(my) > 40) continue;
                        if (abs(mx) + abs(my) < best) { best = abs(mx) + abs(my); pick = e.i; }
                    }
                }
                TMove& m = g_tmove[cur[i].i];
                if (pick >= 0) {
                    used[pick] = 1; pmatch[pick] = cur[i].i; got[cur[i].i] = 1;
                    int px, py; tpos(g_prev[pick], px, py);
                    m.mx = (int16_t)(x - px); m.my = (int16_t)(y - py);
                    tclip(c, m); tclip(g_prev[pick], m);
                    m.moves = m.mx || m.my; matched++;
                } else if (layer && (gx || gy)) {   // come into view with its layer
                    m.mx = (int16_t)gx; m.my = (int16_t)gy; tclip(c, m); m.moves = true; matched++;
                }
                if (m.moves) moving++;
            }
            if (layer && (gx || gy))   // gone out of view with its layer: keep moving it out
                for (size_t j = b; j < b1; j++) if (!used[prv[j].i]) g_tleave.push_back({-1, prv[j].i, (int16_t)gx, (int16_t)gy});
            (void)npg;
        }
        a = a1; b = b1;
    }
    // animation: a picture now showing another frame of the same image (sprite sheet), near where one
    // was: matched by its bottom middle (where sprites stand)
    {
        static std::vector<int> uc, up;
        uc.clear(); up.clear();
        for (size_t i = 0; i < n; i++) if (!got[i] && !g_tmove[i].moves && g_last[i].kind == 1) uc.push_back((int)i);
        for (size_t j = 0; j < np; j++) if (!used[j] && g_prev[j].kind == 1) up.push_back((int)j);
        auto foot = [](auto& c, int& x, int& y) { int w, h; tsize(c, w, h); x = c.dx + w / 2; y = c.dy + h; };
        for (int i : uc) {
            const GCmd& c = g_last[i];
            JImage* im = imgOf(c);
            int x, y; foot(c, x, y);
            int pick = -1, best = 1 << 30, bx = 0, by = 0;
            for (int j : up) {
                const GLite& p = g_prev[j];
                if (used[j] || p.img != im || p.alpha != c.alpha) continue;
                int px, py; foot(p, px, py);
                int mx = x - px, my = y - py;
                if (abs(mx) > 24 || abs(my) > 24) continue;
                if (abs(mx) + abs(my) < best) { best = abs(mx) + abs(my); pick = j; bx = mx; by = my; }
            }
            if (pick < 0) continue;
            used[pick] = 1; pmatch[pick] = i; matched++;
            TMove& m = g_tmove[i];
            m.mx = (int16_t)bx; m.my = (int16_t)by; tclip(c, m); tclip(g_prev[pick], m);
            m.moves = bx || by;
            if (m.moves) moving++;
        }
    }
    g_tweenMatched = matched;
    g_tween = moving > 0 && matched * 10 >= (int)n * 6;   // mostly the same scene, and something moved
    if (!g_tween) { g_tleave.clear(); return; }
    // where the pictures gone since go in the drawing order: after the one matched just before them
    g_tleave.erase(std::remove_if(g_tleave.begin(), g_tleave.end(), [&](const TLeave& l) { return pmatch[l.prev] >= 0; }), g_tleave.end());
    for (TLeave& l : g_tleave)
        for (int j = l.prev - 1; j >= 0; j--) if (pmatch[j] >= 0) { l.after = pmatch[j]; break; }
    std::stable_sort(g_tleave.begin(), g_tleave.end(), [](const TLeave& x, const TLeave& y) { return x.after < y.after; });
    for (const TLeave& l : g_tleave) {   // (their images are kept by these until the next tick)
        const GLite& p = g_prev[l.prev];
        g_leaveCmd.emplace_back();
        GCmd& c = g_leaveCmd.back();
        c.kind = p.kind; c.alpha = p.alpha; c.tr = p.tr; c.n = p.n; c.a8 = p.a8; c.col = p.col;
        c.x0 = p.x0; c.y0 = p.y0; c.x1 = p.x1; c.y1 = p.y1; c.sx = p.sx; c.sy = p.sy; c.sw = p.sw; c.sh = p.sh; c.dx = p.dx; c.dy = p.dy; c.pt = p.pt;
        if (p.img) c.img = jref(p.img);
    }
}
// Walk the list as drawn at t8 (0 = the frame before, 256 = this one): fn(cmd, ox, oy, L, T, R, B, shifted).
template <class F> static void tweenWalk(int t8, F fn) {
    for (GCmd& c : g_keep) fn(c, 0, 0, false, TMove{});
    size_t li = 0;
    auto leaves = [&](int after) {
        if (t8 >= 256) { while (li < g_tleave.size() && g_tleave[li].after <= after) li++; return; }
        for (; li < g_tleave.size() && g_tleave[li].after <= after; li++) {
            const TLeave& l = g_tleave[li];
            GCmd& c = g_leaveCmd[li];
            TMove m{0, 0, -32768, -32768, 32767, 32767, true}; tclip(c, m);
            fn(c, (l.mx * t8 + 128) >> 8, (l.my * t8 + 128) >> 8, true, m);
        }
    };
    leaves(-1);
    for (size_t i = 0; i < g_last.size(); i++) {
        const TMove& m = g_tmove[i];
        if (m.moves && t8 < 256) fn(g_last[i], -((m.mx * (256 - t8) + 128) >> 8), -((m.my * (256 - t8) + 128) >> 8), true, m);
        else fn(g_last[i], 0, 0, false, m);
        leaves((int)i);
    }
}
// Move a command by (ox, oy) in place, clipped by its known clip edges and the screen; false: off screen.
struct TSaved { int16_t dx, dy, x0, y0, x1, y1; };
static bool tshift(GCmd& c, int ox, int oy, const TMove& m, TSaved& sv) {
    sv = {c.dx, c.dy, c.x0, c.y0, c.x1, c.y1};
    int x, y, w, h; tpos(c, x, y); tsize(c, w, h);
    x += ox; y += oy;
    int X0 = std::max({x, (int)m.L, 0}), Y0 = std::max({y, (int)m.T, 0}), X1 = std::min({x + w, (int)m.R, SW}), Y1 = std::min({y + h, (int)m.B, SH});
    if (X1 <= X0 || Y1 <= Y0) return false;
    if (c.kind == 1) { c.dx = (int16_t)x; c.dy = (int16_t)y; }
    c.x0 = (int16_t)X0; c.y0 = (int16_t)Y0; c.x1 = (int16_t)X1; c.y1 = (int16_t)Y1;
    return true;
}
static void tunshift(GCmd& c, const TSaved& sv) { c.dx = sv.dx; c.dy = sv.dy; c.x0 = sv.x0; c.y0 = sv.y0; c.x1 = sv.x1; c.y1 = sv.y1; }
// polygons and vertices a command takes in the 3D engine
static int cmdPolys(const GCmd& c) {
#ifdef GAME_M3G
    if (c.kind == 3) return ((M3Session*)c.img.get())->tris;
#endif
    return c.kind == 2 ? c.n - 2 : 1;
}
static int cmdVerts(const GCmd& c) {
#ifdef GAME_M3G
    if (c.kind == 3) return ((M3Session*)c.img.get())->verts;
#endif
    return c.kind == 2 ? 3 * (c.n - 2) : 4;
}
#ifdef GAME_M3G
void gpu_m3g(const jref& session) {
    M3Session* s = (M3Session*)session.get();
    int x0 = std::max(0, s->cx0), y0 = std::max(0, s->cy0), x1 = std::min(SW, s->cx1), y1 = std::min(SH, s->cy1);
    if (x1 <= x0 || y1 <= y0) return;
    GCmd& c = add(3, x0, y0, x1, y1, 255, false);
    c.col = 0; c.pt = 0; c.sx = c.sy = c.sw = c.sh = c.dx = c.dy = 0;
    c.img = session;
}
#endif
// ---- software drawing of the list (PC test build every frame; DS: when the list is too big)
static void drawSoftCmd(uint16_t* dst, const GCmd& c) {
    JGraphics g; g.dst = dst; g.w = SW; g.h = SH; g.cx = g.cy = 0; g.cw = SW; g.ch = SH;
    {
        int a8 = c.a8;
        if (c.kind == 0) {
            for (int y = c.y0; y < c.y1; y++)
                if (c.a8 >= 255) jrt_spanFill(dst + y * SW + c.x0, c.x1 - c.x0, c.col);
                else jrt_spanBlend(dst + y * SW + c.x0, c.x1 - c.x0, c.col, a8);
        } else if (c.kind == 1 && c.dw) {   // scaled: nearest texel at each pixel's centre
            JImage* im = (JImage*)c.img.get();
            int W = c.tr <= 3 ? c.sw : c.sh, H = c.tr <= 3 ? c.sh : c.sw;
            for (int y = c.y0; y < c.y1; y++) {
                int ly = ((y - c.dy) * 2 + 1) * H / (2 * c.dh);
                for (int x = c.x0; x < c.x1; x++) {
                    int lx = ((x - c.dx) * 2 + 1) * W / (2 * c.dw), a, b;
                    switch (c.tr) {
                    case 0: a = lx; b = ly; break;
                    case 2: a = c.sw - 1 - lx; b = ly; break;
                    case 1: a = lx; b = c.sh - 1 - ly; break;
                    case 3: a = c.sw - 1 - lx; b = c.sh - 1 - ly; break;
                    case 5: a = ly; b = c.sh - 1 - lx; break;
                    case 6: a = c.sw - 1 - ly; b = lx; break;
                    case 4: a = c.sw - 1 - ly; b = c.sh - 1 - lx; break;
                    default: a = ly; b = lx; break;
                    }
                    uint16_t px = im->px[(c.sy + b) * im->w + c.sx + a];
                    if (!(px & 0x8000)) continue;
                    if (a8 >= 255) dst[y * SW + x] = px; else jrt_spanBlend(dst + y * SW + x, 1, px, a8);
                }
            }
        } else if (c.kind == 1) {
            JImage* im = (JImage*)c.img.get();
            if (c.a8 >= 255) { jrt_drawRegionRows(dst, SW, im->px.data(), im->w, c.sx, c.sy, c.sw, c.sh, c.tr, c.dx, c.dy, c.x0, c.y0, c.x1, c.y1); return; }
            // translucent picture (drawRGB with one alpha): blend each opaque pixel
            static std::vector<uint16_t> tmp; tmp.assign(SW * SH, 0);
            jrt_drawRegionRows(tmp.data(), SW, im->px.data(), im->w, c.sx, c.sy, c.sw, c.sh, c.tr, c.dx, c.dy, c.x0, c.y0, c.x1, c.y1);
            for (int y = c.y0; y < c.y1; y++) for (int x = c.x0; x < c.x1; x++)
                if (tmp[y * SW + x] & 0x8000) jrt_spanBlend(dst + y * SW + x, 1, tmp[y * SW + x], a8);
#ifdef GAME_M3G
        } else if (c.kind == 3) {
            m3g_soft((const M3Session*)c.img.get(), dst, SW, SH);
#endif
        } else {
            int xs[32], ys[32];
            const int16_t* q = &g_pts[c.pt];
            for (int i = 0; i < c.n; i++) { xs[i] = q[2 * i]; ys[i] = q[2 * i + 1]; }
            g.cx = std::max(0, (int)c.sx); g.cy = std::max(0, (int)c.sy);
            g.cw = std::min(SW, c.sx + c.sw) - g.cx; g.ch = std::min(SH, c.sy + c.sh) - g.cy;
            if (g.cw > 0 && g.ch > 0) jrt_fillPoly(&g, xs, ys, c.n, c.col, a8);
        }
    }
}
static void drawSoftware(uint16_t* dst, const std::vector<GCmd>& v) { for (const GCmd& c : v) drawSoftCmd(dst, c); }   // over what dst holds
void gpu_image_freed(JImage* im) { freeInfo(im); delete (ImgInfo*)im->gtex; im->gtex = nullptr; }

#ifdef JRT_PROFILE
uint32_t g_gpuStats[8];   // commands, quads, bytes uploaded, flattens, upload ticks, texture-room retries
#endif

static int ilog2(int v) { int l = 0; while ((1 << l) < v) l++; return l; }
// sizes of the pieces along one side: powers of two of at most 256, the last one rounded up when
// that wastes little (a whole piece is better than two quads per tile)
static std::vector<int> cuts(int n) {
    std::vector<int> v;
    while (n > 0) {
        int c = n >= 256 ? 256 : 1 << ilog2(n);
        if (c < 8) c = 8;
#ifdef GAME_TIGHT_CUTS
        if (c > n && c > 16) c >>= 1;   // round down: split instead (less texture memory, more pieces)
#else
        if (c > n && n * 3 < c * 2 && c > 16) c >>= 1;   // round down: split instead
#endif
        v.push_back(c); n -= c;
    }
    return v;
}

#ifndef ARM9
// ---------------------------------------------------------------- PC: draw the list in software
void gpu_init() {}
static void freeInfo(JImage*) {}
void gpu_present() {
    static std::vector<uint16_t> screen(SW * SH, 0x8000);
    bool changed = beginList();
    g_dropped.clear();
    int polys = 0, verts = 0;
    size_t ncmd = g_keep.size() + g_last.size();
    for (auto* v : {&g_keep, &g_last}) for (const GCmd& c : *v) { polys += cmdPolys(c); verts += cmdVerts(c); }
    { static int df = getenv("JRT_DUMPCMDS") ? atoi(getenv("JRT_DUMPCMDS")) : -1; static int fr = 0; fr++;
      if (fr == df || fr == df + 1) for (auto* v : {&g_keep, &g_last}) for (const GCmd& c : *v) fprintf(stderr, "C%d k%d a%d box %d,%d-%d,%d src %d,%d %dx%d img %dx%d polys %d\n", fr, c.kind, c.alpha, c.x0, c.y0, c.x1, c.y1, c.sx, c.sy, c.sw, c.sh, c.kind == 1 ? ((JImage*)c.img.get())->w : 0, c.kind == 1 ? ((JImage*)c.img.get())->h : 0, cmdPolys(c)); }
    if (getenv("JRT_GPUSTATS")) {
        static int frame = 0, maxCmds = 0; frame++;
        if ((int)ncmd > maxCmds) maxCmds = (int)ncmd;
        // texture use: images drawn this frame (padded to powers of two) and those changed since last drawn
        static std::map<JImage*, uint32_t> seen; static long ws = 0, chg = 0, wsMax = 0; static std::map<std::string, long> who;
        std::set<JImage*> u; long w = 0;
        for (auto* v : {&g_keep, &g_last}) for (const GCmd& c : *v) if (c.kind == 1) { JImage* im = (JImage*)c.img.get(); if (u.insert(im).second) {
            long b = 2L * (1 << ilog2(im->w)) * (1 << ilog2(im->h)); w += b;
            auto it = seen.find(im); if (it == seen.end() || it->second != im->ver) { chg += 2L * im->w * im->h; char k[64]; snprintf(k, 64, "%dx%d%s", im->w, im->h, im->mutable_ ? "m" : ""); who[k] += 2L * im->w * im->h; }
            seen[im] = im->ver; } }
        ws += w; if (w > wsMax) wsMax = w;
        static int nclr = 0; if (g_clears) nclr++; g_clears = 0;
        if (frame % 50 == 0) { fprintf(stderr, "flat %d ", g_flattens); g_flattens = 0; nclr = 0; fprintf(stderr, "gpu frame %d: cmds %d (max %d) polys %d verts %d  tex/frame %ldK (max %ldK) changed %ldK/50f:", frame, (int)ncmd, maxCmds, polys, verts, ws / 50 / 1024, wsMax / 1024, chg / 1024);
            for (auto& kv : who) if (kv.second > 8192) fprintf(stderr, " %s:%ldK", kv.first.c_str(), kv.second / 1024);
            fprintf(stderr, "\n"); maxCmds = 0; ws = chg = wsMax = 0; who.clear(); }
    }
    if (changed) {   // the whole list, from black (as the 3D engine does)
        std::fill(screen.begin(), screen.end(), 0x8000);
#ifdef GAME_TWEEN
        static int tw = getenv("JRT_TWEEN") ? atoi(getenv("JRT_TWEEN")) : -1;   // test: show every frame at this point between ticks (0..256)
        static int ntw = 0, nfr = 0; nfr++; if (g_tween) ntw++;
        if (getenv("JRT_GPUSTATS") && nfr % 50 == 0) { fprintf(stderr, "tween %d/50 frames, last: matched %d/%d, leaving %d\n", ntw, g_tweenMatched, g_tweenCmds, (int)g_tleave.size()); ntw = 0; }
        if (tw >= 0 && g_tween) {
            tweenWalk(tw, [&](GCmd& c, int ox, int oy, bool sh, const TMove& m) {
                if (!sh) { drawSoftCmd(screen.data(), c); return; }
                TSaved sv; if (tshift(c, ox, oy, m, sv)) drawSoftCmd(screen.data(), c); tunshift(c, sv);
            });
        } else
#endif
        { drawSoftware(screen.data(), g_keep); drawSoftware(screen.data(), g_last); }
    }
    plat_present(screen.data(), SW, SH);
}
#else
// ---------------------------------------------------------------- DS: 3D engine
void plat_gpu_frame();   // plat_nds.cpp: first frame shown
namespace {
// texture VRAM: banks A-D as texture slots 0-3, 512 KB; buddy blocks of 2^7 (8x8) .. 2^17 (256x256) bytes
constexpr int MINO = 7, MAXO = 17, NO = MAXO - MINO + 1;
#ifdef GAME_DUAL_SCREEN
constexpr uint32_t VRAM_BYTES = 256 * 1024;   // banks A-B; C and D hold the captured screens
#else
constexpr uint32_t VRAM_BYTES = 512 * 1024;
#endif
std::vector<uint32_t> g_free[NO];
bool takeFree(int o, uint32_t off) {
    auto& v = g_free[o - MINO];
    auto it = std::find(v.begin(), v.end(), off);
    if (it == v.end()) return false;
    *it = v.back(); v.pop_back(); return true;
}
int64_t balloc(int o) {
    for (int k = o; k <= MAXO; k++) {
        auto& v = g_free[k - MINO];
        if (v.empty()) continue;
        uint32_t off = v.back(); v.pop_back();
        while (k > o) { k--; g_free[k - MINO].push_back(off + (1u << k)); }
        return off;
    }
    return -1;
}
void bfree(uint32_t off, int o) {
    while (o < MAXO) {
        uint32_t bud = off ^ (1u << o);
        if (!takeFree(o, bud)) break;
        off &= ~(1u << o); o++;
    }
    g_free[o - MINO].push_back(off);
}

// Pictures of at most 256 colours are stored with a palette: 1 byte a texel, or half a byte for at most 16 colours, instead
// of 2. The palettes are in banks F and G (32 KB), allocated in steps of 32 bytes. (Pictures the game draws into: 2 bytes.)
struct Pal {
    JImage* im; int bits; bool clear;      // clear: colour 0 is "no pixel"
    std::vector<uint8_t> idx; std::vector<uint16_t> col;
    int off = -1; uint32_t used = 0;       // place in steps of 32 bytes, last frame drawn
};
constexpr int PAL_STEPS = 1024;
uint8_t g_palUse[PAL_STEPS];
std::vector<Pal*> g_pals, g_palUps;        // resident; to be uploaded
int palSteps(const Pal* p) { return ((int)p->col.size() + 15) / 16; }
void palEvict(Pal* p) {
    if (p->off < 0) return;
    memset(g_palUse + p->off, 0, palSteps(p)); p->off = -1;
    g_pals.erase(std::find(g_pals.begin(), g_pals.end(), p));
    auto u = std::find(g_palUps.begin(), g_palUps.end(), p); if (u != g_palUps.end()) g_palUps.erase(u);
}
Pal* makePal(JImage* im) {
    if (im->mutable_) return nullptr;
    static std::vector<int16_t> at(32768, -1);
    std::vector<uint16_t> col; bool clear = false;
    for (uint16_t c : im->px) if (!(c & 0x8000)) { clear = true; break; }
    if (clear) col.push_back(0);
    bool ok = true;
    for (uint16_t c : im->px) if ((c & 0x8000) && at[c & 0x7fff] < 0) {
        if (col.size() == 256) { ok = false; break; }
        at[c & 0x7fff] = (int16_t)col.size(); col.push_back(c);
    }
    Pal* p = nullptr;
    if (ok && !col.empty()) {
        p = new Pal(); p->im = im; p->bits = col.size() <= 16 ? 4 : 8; p->clear = clear;
        p->idx.resize(im->px.size());
        for (size_t i = 0; i < im->px.size(); i++) { uint16_t c = im->px[i]; p->idx[i] = c & 0x8000 ? (uint8_t)at[c & 0x7fff] : 0; }
    }
    for (size_t i = clear; i < col.size(); i++) at[col[i] & 0x7fff] = -1;
    if (p) p->col.swap(col);
    return p;
}

struct Piece {
    Pal* pal;
    JImage* im; int u0, v0, w, h;  // image texels it holds
    int lw, lh;                    // log2 of the texture size
    int64_t off = -1;              // VRAM offset, -1 = not resident
    uint32_t ver = 0, used = 0;    // image version uploaded, last frame drawn
};
int order(const Piece* p) { return std::max(MINO, p->lw + p->lh + (!p->pal ? 1 : p->pal->bits == 8 ? 0 : -1)); }   // log2 of its bytes
int bytesOf(const Piece* p) { return p->w * p->h * (p->pal ? p->pal->bits : 16) / 8; }
struct Tex { Pal* pal; std::vector<Piece*> pieces; int nx, ny; std::vector<int> xs, ys; };   // grid of pieces
std::vector<Piece*> g_resident;
uint32_t g_frame = 1;

Tex* texOf(JImage* im) {
    ImgInfo* in = info(im);
    if (in->tex) return (Tex*)in->tex;
    Tex* t = new Tex();
    t->pal = makePal(im);
    std::vector<int> cw = cuts(im->w), ch = cuts(im->h);
    t->nx = cw.size(); t->ny = ch.size();
    int u = 0; for (int c : cw) { t->xs.push_back(u); u += c; } t->xs.push_back(u);
    int v = 0; for (int c : ch) { t->ys.push_back(v); v += c; } t->ys.push_back(v);
    for (int j = 0; j < t->ny; j++)
        for (int i = 0; i < t->nx; i++) {
            Piece* p = new Piece();
            p->pal = t->pal; p->im = im; p->u0 = t->xs[i]; p->v0 = t->ys[j];
            p->w = std::min(cw[i], im->w - p->u0); p->h = std::min(ch[j], im->h - p->v0);
            p->lw = ilog2(cw[i]); p->lh = ilog2(ch[j]);
            t->pieces.push_back(p);
        }
    in->tex = t;
    return t;
}
void evict(Piece* p) {
    if (p->off < 0) return;
    bfree((uint32_t)p->off, order(p));
    p->off = -1;
    g_resident.erase(std::find(g_resident.begin(), g_resident.end(), p));
}
// room for a piece: evict the least recently drawn pieces that this frame doesn't use
bool place(Piece* p, bool allowPrev) {
    int o = order(p);
    for (;;) {
        int64_t off = balloc(o);
        if (off >= 0) { p->off = off; g_resident.push_back(p); return true; }
        Piece* best = nullptr;
        for (Piece* q : g_resident)
            if (q->used < g_frame - (allowPrev ? 0 : 1) && (!best || q->used < best->used)) best = q;
        if (!best) return false;
        evict(best);
    }
}

// uploads, done by the vertical-blank interrupt (lines 192-208: the rendering engine starts on the
// next frame at line 214), banks A-D switched to the CPU meanwhile; the frame that needs them is
// flushed to the 3D engine after they are done.
bool palPlace(Pal* p, bool allowPrev) {
    const int n = palSteps(p);
    for (;;) {
        for (int i = 0, run = 0; i < PAL_STEPS; i++) {
            run = g_palUse[i] ? 0 : run + 1;
            if (run == n) { p->off = i - n + 1; memset(g_palUse + p->off, 1, n); g_pals.push_back(p); g_palUps.push_back(p); return true; }
        }
        Pal* best = nullptr;
        for (Pal* q : g_pals) if (q->used < g_frame - (allowPrev ? 0 : 1) && (!best || q->used < best->used)) best = q;
        if (!best) return false;
        palEvict(best);
    }
}
void palsToVram() {
    if (g_palUps.empty()) return;
    VRAM_F_CR = VRAM_ENABLE | VRAM_F_LCD; VRAM_G_CR = VRAM_ENABLE | VRAM_G_LCD;
    for (Pal* p : g_palUps) { uint16_t* d = (uint16_t*)0x06890000 + p->off * 16; for (size_t i = 0; i < p->col.size(); i++) d[i] = p->col[i]; }
    VRAM_F_CR = VRAM_ENABLE | VRAM_F_TEX_PALETTE_SLOT0; VRAM_G_CR = VRAM_ENABLE | VRAM_G_TEX_PALETTE_SLOT1;
    g_palUps.clear();
}
// row r of a piece to its place in video memory (banks A, B at the CPU)
inline void rowToVram(const Piece* p, int r) {
    if (!p->pal) {
        const uint16_t* s = p->im->px.data() + (p->v0 + r) * p->im->w + p->u0;
        uint16_t* d = (uint16_t*)((uint8_t*)VRAM_A + p->off) + (r << p->lw);
        if (((uintptr_t)s & 3) == 0 && !(p->w & 1)) { const uint32_t* s4 = (const uint32_t*)s; uint32_t* d4 = (uint32_t*)d; for (int i = 0; i < p->w / 2; i++) d4[i] = s4[i]; }
        else for (int i = 0; i < p->w; i++) d[i] = s[i];
        return;
    }
    const uint8_t* s = p->pal->idx.data() + (p->v0 + r) * p->im->w + p->u0;
    const int w = p->w;
    if (p->pal->bits == 8) {
        uint16_t* d = (uint16_t*)((uint8_t*)VRAM_A + p->off + (r << p->lw));
        int i = 0; for (; i + 1 < w; i += 2) *d++ = s[i] | s[i + 1] << 8;
        if (i < w) *d = s[i];
    } else {
        uint16_t* d = (uint16_t*)((uint8_t*)VRAM_A + p->off + (r << (p->lw - 1)));
        int i = 0; for (; i + 3 < w; i += 4) *d++ = s[i] | s[i + 1] << 4 | s[i + 2] << 8 | s[i + 3] << 12;
        if (i < w) { int v = 0; for (int k = 0; i < w; i++, k += 4) v |= s[i] << k; *d = v; }
    }
}
struct Up { Piece* p; int row; };
std::vector<Up> g_ups;
size_t g_upK = 0; int g_upRow = 0;
uint32_t g_upBytes;
volatile bool g_upPending = false;
std::vector<jref> g_upRefs;   // the images being uploaded
void dropUploads() {   // the queued pieces keep their old texels: upload them when next drawn
    for (Up& u : g_ups) u.p->ver = u.p->im->ver - 1;
    while (!g_palUps.empty()) palEvict(g_palUps.back());
    g_ups.clear(); g_upBytes = 0;
}
void uploadsIrq() {   // in the vblank interrupt
    palsToVram();
    VRAM_A_CR = VRAM_ENABLE | VRAM_A_LCD; VRAM_B_CR = VRAM_ENABLE | VRAM_B_LCD;
#ifndef GAME_DUAL_SCREEN
    VRAM_C_CR = VRAM_ENABLE | VRAM_C_LCD; VRAM_D_CR = VRAM_ENABLE | VRAM_D_LCD;
#endif
    while (g_upK < g_ups.size() && REG_VCOUNT >= 192 && REG_VCOUNT <= 208) {
        Piece* p = g_ups[g_upK].p;
        for (int n = 0; n < 8 && g_upRow < p->h; n++, g_upRow++) rowToVram(p, g_upRow);
        if (g_upRow >= p->h) { g_upK++; g_upRow = 0; }
    }
    VRAM_A_CR = VRAM_ENABLE | VRAM_A_TEXTURE_SLOT0; VRAM_B_CR = VRAM_ENABLE | VRAM_B_TEXTURE_SLOT1;
#ifndef GAME_DUAL_SCREEN
    VRAM_C_CR = VRAM_ENABLE | VRAM_C_TEXTURE_SLOT2; VRAM_D_CR = VRAM_ENABLE | VRAM_D_TEXTURE_SLOT3;
#endif
    if (g_upK >= g_ups.size()) g_upPending = false;
}

// frame hand-over to the 3D engine, kept by the vblank interrupt
volatile uint32_t g_vbl = 0;          // vertical blanks so far
volatile uint32_t g_swapAt = 0;       // the vblank at which the flushed list goes on (0: none waiting)
volatile bool g_flushPending = false; // a list is sent and waits for its uploads / a quiet engine
inline bool gxIdle() { return !(GFX_STATUS & (1u << 27)); }
#ifdef GAME_DUAL_SCREEN
int g_oy = 0;                         // canvas row (GAME_SIDEWAYS: column) at the start of the half being sent (0 or 192)
volatile int g_flushHalf = 0;         // the half of the flushed list
volatile int g_sentHalf = 0;          // the half of the list sent last (flushed now or by the vblank interrupt)
// In the vblank at which a list for half h goes on: the main engine (the 3D picture) moves to that
// half's screen and its frame is captured; the sub engine shows the other half's last capture on the
// other screen: bank C (bottom half) as a bitmap background, bank D (top half) as 12 bitmap sprites.
// The bank being captured into is the CPU's meanwhile, so the sub engine's layer on it shows nothing.
#ifdef GAME_DUAL_FREEZE
// GAME_DUAL_FREEZE: once the bottom half is on and captured (bank C), the main engine shows that
// capture as a plain framebuffer on the bottom screen, so the 3D engine's picture is not shown and
// the texture banks are free: the next top half's pictures go to VRAM at once, not a little per vblank.
volatile int g_onHalf = -1;           // the half of the list the 3D engine draws now
volatile bool g_frozen = false;       // bottom half shown from its capture
volatile uint32_t g_onVbl = 0;
#endif
void showHalf(int h) {
#ifdef GAME_DUAL_FREEZE
    g_onHalf = h; g_frozen = false; g_onVbl = g_vbl;
    REG_DISPCNT = (REG_DISPCNT & ~0x000F0000u) | 0x00010000u;   // the engines' picture again
#endif
    if (h == 0) {
        lcdMainOnTop();
        VRAM_D_CR = VRAM_ENABLE | VRAM_D_LCD; VRAM_C_CR = VRAM_ENABLE | VRAM_C_SUB_BG;
        REG_DISPCAPCNT = DCAP_ENABLE | DCAP_BANK(3) | DCAP_SIZE(3);
    } else {
        lcdMainOnBottom();
        VRAM_C_CR = VRAM_ENABLE | VRAM_C_LCD; VRAM_D_CR = VRAM_ENABLE | VRAM_D_SUB_SPRITE;
        REG_DISPCAPCNT = DCAP_ENABLE | DCAP_BANK(2) | DCAP_SIZE(3);
    }
}
#else
constexpr int g_oy = 0;
#endif
void flushNow() {   // translucent polygons in the order sent
    GFX_FLUSH = 1; g_swapAt = g_vbl + 1; g_flushPending = false;
#ifdef GAME_DUAL_SCREEN
    g_flushHalf = g_sentHalf;   // (not g_oy: the interrupt may flush a list sent for the other half)
#endif
}
void gpuVblank() {
    g_vbl++;
#ifdef J2_TRACE
    jrt::g_vblTrc = g_vbl;
#endif
#ifdef GAME_DUAL_FREEZE
    if (g_onHalf >= 0 && !g_frozen && g_vbl > g_onVbl && !(REG_DISPCAPCNT & DCAP_ENABLE)) {
        // the half on is captured: its capture as the framebuffer (bottom: bank C, top: bank D)
        REG_DISPCNT = (REG_DISPCNT & ~0x000F0000u) | 0x00020000u | ((g_onHalf ? 2u : 3u) << 18);
        g_frozen = true;
    }
#endif
    if (g_swapAt && g_vbl == g_swapAt) {   // the flushed list is on
        g_swapAt = 0;
#ifdef GAME_DUAL_SCREEN
        showHalf(g_flushHalf);
#endif
    }
    if (g_upPending) uploadsIrq();
    if (g_flushPending && !g_upPending && !g_swapAt && gxIdle()) flushNow();
}

// make the pieces a blit draws resident; false: no room
bool needPieces(const GCmd& c, bool allowPrev) {
    JImage* im = (JImage*)c.img.get();
    Tex* t = texOf(im);
    // source rectangle actually shown
    int u0, v0, u1, v1;
    {
        int lx0 = c.x0 - c.dx, lx1 = c.x1 - c.dx, ly0 = c.y0 - c.dy, ly1 = c.y1 - c.dy;
        if (c.dw) {   // scaled: back to texels (outwards)
            int W = c.tr <= 3 ? c.sw : c.sh, H = c.tr <= 3 ? c.sh : c.sw;
            lx0 = lx0 * W / c.dw; lx1 = (lx1 * W + c.dw - 1) / c.dw; ly0 = ly0 * H / c.dh; ly1 = (ly1 * H + c.dh - 1) / c.dh;
            lx1 = std::min(lx1, W); ly1 = std::min(ly1, H);
        }
        int a0, a1, b0, b1;   // ranges along the source axes, relative to sx / sy
        switch (c.tr) {
        case 0: a0 = lx0; a1 = lx1; b0 = ly0; b1 = ly1; break;
        case 2: a0 = c.sw - lx1; a1 = c.sw - lx0; b0 = ly0; b1 = ly1; break;
        case 1: a0 = lx0; a1 = lx1; b0 = c.sh - ly1; b1 = c.sh - ly0; break;
        case 3: a0 = c.sw - lx1; a1 = c.sw - lx0; b0 = c.sh - ly1; b1 = c.sh - ly0; break;
        case 5: a0 = ly0; a1 = ly1; b0 = c.sh - lx1; b1 = c.sh - lx0; break;
        case 6: a0 = c.sw - ly1; a1 = c.sw - ly0; b0 = lx0; b1 = lx1; break;
        case 4: a0 = c.sw - ly1; a1 = c.sw - ly0; b0 = c.sh - lx1; b1 = c.sh - lx0; break;
        default: a0 = ly0; a1 = ly1; b0 = lx0; b1 = lx1; break;   // 7
        }
        u0 = c.sx + a0; u1 = c.sx + a1; v0 = c.sy + b0; v1 = c.sy + b1;
    }
    if (t->pal && t->pal->used != g_frame) {
        if (t->pal->off < 0 && !palPlace(t->pal, allowPrev)) return false;
        t->pal->used = g_frame;
    }
    for (int j = 0; j < t->ny; j++) {
        if (t->ys[j + 1] <= v0 || t->ys[j] >= v1) continue;
        for (int i = 0; i < t->nx; i++) {
            if (t->xs[i + 1] <= u0 || t->xs[i] >= u1) continue;
            Piece* p = t->pieces[j * t->nx + i];
            if (p->used != g_frame) {
                if (p->off < 0) { if (!place(p, allowPrev)) return false; p->ver = im->ver - 1; }
                if (p->ver != im->ver) { TB_DBGUP_REC; g_ups.push_back({p, 0}); g_upBytes += bytesOf(p); p->ver = im->ver; }
                p->used = g_frame;
            }
        }
    }
    return true;
}

// Geometry commands straight to the FIFO ports. (A DMA-fed command list was tried: the DMA's bus
// use slowed the game more than it saved.)
#ifdef GAME_SIDEWAYS
#define TURN(x, y) { int t_ = x; x = 256 - y; y = t_; }
#else
#define TURN(x, y)
#endif
inline void vtx(int x, int y) { TURN(x, y) GFX_VERTEX_XY = (uint32_t)(x & 0xffff) | ((uint32_t)(y & 0xffff) << 16); }
inline void tc(int u, int v) { GFX_TEX_COORD = (uint32_t)(u & 0xffff) | ((uint32_t)(v & 0xffff) << 16); }   // 1/16 texel
inline void color(uint32_t c) { GFX_COLOR = c; }
int g_depth, g_polyId;
void begin(int prim, int alpha, uint32_t tex) {
    int id = 0;
    if (alpha < 31) { g_polyId = g_polyId % 62 + 1; id = g_polyId; }
    GFX_POLY_FORMAT = POLY_ALPHA(alpha) | POLY_CULL_NONE | POLY_ID(id) | (1u << 13) | (1u << 12);   // 1-dot polygons always, no far-plane drop
    GFX_TEX_FORMAT = tex;
    GFX_BEGIN = prim;
    // first vertex with z: VTX_16 needs two words; later ones keep z
}
inline void vtxz(int x, int y) { TURN(x, y) GFX_VERTEX16 = (uint32_t)(x & 0xffff) | ((uint32_t)(y & 0xffff) << 16); GFX_VERTEX16 = (uint32_t)((g_depth < 4090 ? g_depth : 4090) & 0xffff); }   // past the box: nearest step

void drawBlit(const GCmd& c) {
    JImage* im = (JImage*)c.img.get();
    Tex* t = (Tex*)((ImgInfo*)im->gtex)->tex;
    color(0x7fff);
    // destination box of a source rectangle (texels, relative to sx/sy) and the texel at each corner
    for (Piece* p : t->pieces) {
        if (p->used != g_frame || p->off < 0) continue;
        // part of the source shown that lies in this piece
        int pu0 = p->u0 - c.sx, pu1 = p->u0 + p->w - c.sx, pv0 = p->v0 - c.sy, pv1 = p->v0 + p->h - c.sy;
        if (pu0 < 0) pu0 = 0; if (pv0 < 0) pv0 = 0; if (pu1 > c.sw) pu1 = c.sw; if (pv1 > c.sh) pv1 = c.sh;
        if (pu1 <= pu0 || pv1 <= pv0) continue;
        // its destination box
        int lx0, lx1, ly0, ly1;
        switch (c.tr) {
        case 0: lx0 = pu0; lx1 = pu1; ly0 = pv0; ly1 = pv1; break;
        case 2: lx0 = c.sw - pu1; lx1 = c.sw - pu0; ly0 = pv0; ly1 = pv1; break;
        case 1: lx0 = pu0; lx1 = pu1; ly0 = c.sh - pv1; ly1 = c.sh - pv0; break;
        case 3: lx0 = c.sw - pu1; lx1 = c.sw - pu0; ly0 = c.sh - pv1; ly1 = c.sh - pv0; break;
        case 5: ly0 = pu0; ly1 = pu1; lx0 = c.sh - pv1; lx1 = c.sh - pv0; break;
        case 6: ly0 = c.sw - pu1; ly1 = c.sw - pu0; lx0 = pv0; lx1 = pv1; break;
        case 4: ly0 = c.sw - pu1; ly1 = c.sw - pu0; lx0 = c.sh - pv1; lx1 = c.sh - pv0; break;
        default: ly0 = pu0; ly1 = pu1; lx0 = pv0; lx1 = pv1; break;
        }
        // scaled: texel edge l at pixel edge l * dw / W (the same edge for both pieces beside it)
        int W = c.tr <= 3 ? c.sw : c.sh, H = c.tr <= 3 ? c.sh : c.sw;
        if (c.dw) { lx0 = lx0 * c.dw / W; lx1 = lx1 * c.dw / W; ly0 = ly0 * c.dh / H; ly1 = ly1 * c.dh / H; }
        int X0 = std::max<int>(c.dx + lx0, c.x0), X1 = std::min<int>(c.dx + lx1, c.x1);
        int Y0 = std::max<int>(c.dy + ly0, c.y0), Y1 = std::min<int>(c.dy + ly1, c.y1);
#ifdef GAME_DUAL_SCREEN   // cut at the edge of the screen here: the hardware's own cut rounds the texture position (rows a pixel off)
#ifdef GAME_SIDEWAYS
        X0 = std::max(X0, g_oy); X1 = std::min(X1, g_oy + 192);
#else
        Y0 = std::max(Y0, g_oy); Y1 = std::min(Y1, g_oy + 192);
#endif
#endif
        if (X1 <= X0 || Y1 <= Y0) continue;
        // texel (piece-relative, edges, 1/16 texel) at a destination corner
        int sw = c.sw << 4, sh = c.sh << 4;
        auto uv = [&](int X, int Y, int& u, int& v) {
            int lx = (X - c.dx) << 4, ly = (Y - c.dy) << 4, a, b;
            if (c.dw) { lx = (X - c.dx) * W * 16 / c.dw; ly = (Y - c.dy) * H * 16 / c.dh; }
            switch (c.tr) {
            case 0: a = lx; b = ly; break;
            case 2: a = sw - lx; b = ly; break;
            case 1: a = lx; b = sh - ly; break;
            case 3: a = sw - lx; b = sh - ly; break;
            case 5: a = ly; b = sh - lx; break;
            case 6: a = sw - ly; b = lx; break;
            case 4: a = sw - ly; b = sh - lx; break;
            default: a = ly; b = lx; break;
            }
            u = ((c.sx - p->u0) << 4) + a; v = ((c.sy - p->v0) << 4) + b;
#ifdef GAME_SIDEWAYS   // the hardware reads a texel at each pixel's upper left corner: half a texel into the pixel, whichever way u and v run
            if (!c.dw) {   // (one texel per pixel) canvas offset (+1/2, -1/2): hardware x runs against canvas y
                switch (c.tr) {
                case 0: u += 8; v -= 8; break;
                case 2: u -= 8; v -= 8; break;
                case 1: u += 8; v += 8; break;
                case 3: u -= 8; v += 8; break;
                case 5: u -= 8; v -= 8; break;
                case 6: u += 8; v += 8; break;
                case 4: u += 8; v -= 8; break;
                default: u -= 8; v += 8; break;
                }
            }
#endif
        };
        if (p->pal) GFX_PAL_FORMAT = p->pal->off * 2;
        uint32_t tex = (!p->pal ? 7u << 26 : (p->pal->bits == 8 ? 4u << 26 : 3u << 26) | (p->pal->clear ? 1u << 29 : 0)) | ((uint32_t)(p->off >> 3) & 0xffff) | ((uint32_t)(p->lw - 3) << 20) | ((uint32_t)(p->lh - 3) << 23);
        begin(GL_QUADS, c.alpha, tex);
        int u, v;
        uv(X0, Y0, u, v); tc(u, v); vtxz(X0, Y0);
        uv(X0, Y1, u, v); tc(u, v); vtx(X0, Y1);
        uv(X1, Y1, u, v); tc(u, v); vtx(X1, Y1);
        uv(X1, Y0, u, v); tc(u, v); vtx(X1, Y0);
        g_depth++;
    }
}

#ifdef GAME_M3G
// The 2D commands' depth: z = g_depth / 4096 in an orthographic box of z -1..1, so clip z =
// -g_depth / 4096: each command one 4.12 step nearer than the one before, g_depth from -ZSTART up
// (the hardware keeps clip z to 12 fraction bits, so any finer steps would give several commands the
// same depth, and the console then draws those in its own order: a flicker like z-fighting).
constexpr int ZBOX = 1;
constexpr int ZSTART = 4080;
// a texture for a whole M3G image (one piece of power-of-two size); false: no room or not one piece
bool needImage(JImage* im, bool allowPrev, Piece*& out) {
    out = nullptr;
    Tex* t = texOf(im);
    if (t->pieces.size() != 1) return true;   // drawn without texture
    Piece* p = t->pieces[0];
    if (p->w != (1 << p->lw) || p->h != (1 << p->lh)) return true;
    if (p->used != g_frame) {
        if (p->off < 0) { if (!place(p, allowPrev)) return false; p->ver = im->ver - 1; }
        if (p->ver != im->ver) { TB_DBGUP_REC; g_ups.push_back({p, 0}); g_upBytes += bytesOf(p); p->ver = im->ver; }
        p->used = g_frame;
    }
    out = p;
    return true;
}
JImage* texImage(M3Appearance* ap) {
    if (!ap || ap->tex.empty() || !ap->tex[0]) return nullptr;
    M3Image* mi = (M3Image*)((M3Texture*)ap->tex[0].get())->image.get();
    return mi ? (JImage*)mi->img.get() : nullptr;
}
bool needSession(const GCmd& c, bool allowPrev) {
    M3Session* s = (M3Session*)c.img.get();
    for (const M3Draw& d : s->draws) {
        M3Mesh* m = (M3Mesh*)d.mesh.get();
        for (const jref& a : m->apps) {
            JImage* im = texImage((M3Appearance*)a.get());
            Piece* p;
            if (im && !needImage(im, allowPrev, p)) return false;
        }
    }
    return true;
}
// load a row-major matrix (column vectors) into the current DS matrix (row vectors: its transpose)
void loadMatrix(const float* c) {
    for (int k = 0; k < 16; k++) {
        float v = c[(k & 3) * 4 + (k >> 2)] * 4096.f;
        v = std::max(-2147483000.f, std::min(2147483000.f, v));
        MATRIX_LOAD4x4 = (int32_t)lrintf(v);
    }
}
// a 3D session: its own perspective and viewport, its depth squeezed into a slab of K steps of the
// 2D depth, nearer than all commands before it and farther than all after it
void drawSession(const GCmd& c, int K) {
    const M3Session* s = (const M3Session*)c.img.get();
    int d0 = g_depth + 2;   // margins for rounding in the matrices
    // clip z' = a z + b w: z/w = -1 (near) -> -(d0 + K) / 4096, z/w = 1 (far) -> -d0 / 4096
    float a = K / 8192.f, b = -(d0 + K / 2) / 4096.f;
    float P[16]; memcpy(P, s->proj, sizeof P);
    // depth: the camera's near..far (10..10000 here) leaves the scene only a few dozen depth steps, so
    // the meshes' own range is used: clip w (eye distance) wmin..wmax over their bounding boxes -> z/w -1..1
    // (also: which draws are on this screen at all; the others are not sent)
    static std::vector<uint8_t> vis;
    vis.assign(s->draws.size(), 1);
    int r0v = std::max(s->vy, g_oy), r1v = std::min(s->vy + s->vh, g_oy + 192);
    {
        float wmin = 1e30f, wmax = -1e30f;
        size_t di = 0;
        for (const M3Draw& d : s->draws) {
            size_t dn = di++;
            M3Mesh* m = (M3Mesh*)d.mesh.get();
            M3VertexBuffer* vb = (M3VertexBuffer*)m->vb.get();
            if (!vb || !vb->pos) continue;
            M3VertexArray* pa = (M3VertexArray*)vb->pos.get();
            if (pa->ccount < 3 || pa->n == 0) continue;
            m3g_box(pa);
            float ymin = 1e30f, ymax = -1e30f, xmin = 1e30f, xmax = -1e30f;
            bool behind = false;
            for (int k = 0; k < 8; k++) {
                float x = ((k & 1) ? pa->bmax[0] : pa->bmin[0]) * vb->pscale + vb->pbias[0];
                float y = ((k & 2) ? pa->bmax[1] : pa->bmin[1]) * vb->pscale + vb->pbias[1];
                float z = ((k & 4) ? pa->bmax[2] : pa->bmin[2]) * vb->pscale + vb->pbias[2];
                float e[4];
                for (int i = 0; i < 4; i++) e[i] = d.mv[i * 4] * x + d.mv[i * 4 + 1] * y + d.mv[i * 4 + 2] * z + d.mv[i * 4 + 3];
                float w = s->proj[12] * e[0] + s->proj[13] * e[1] + s->proj[14] * e[2] + s->proj[15] * e[3];
                wmin = std::min(wmin, w); wmax = std::max(wmax, w);
                if (w <= 0.001f) { behind = true; continue; }
                float yc = (s->proj[4] * e[0] + s->proj[5] * e[1] + s->proj[6] * e[2] + s->proj[7] * e[3]) / w;
                float xc = (s->proj[0] * e[0] + s->proj[1] * e[1] + s->proj[2] * e[2] + s->proj[3] * e[3]) / w;
                ymin = std::min(ymin, yc); ymax = std::max(ymax, yc); xmin = std::min(xmin, xc); xmax = std::max(xmax, xc);
            }
            if (!behind) {   // canvas rows Y = vy + (1 - y) / 2 * vh, columns X = vx + (1 + x) / 2 * vw
                float Ytop = s->vy + (1.f - ymax) * 0.5f * s->vh, Ybot = s->vy + (1.f - ymin) * 0.5f * s->vh;
                float Xl = s->vx + (1.f + xmin) * 0.5f * s->vw, Xr = s->vx + (1.f + xmax) * 0.5f * s->vw;
                if (Ybot < r0v - 2 || Ytop > r1v + 2 || Xr < -2 || Xl > SW + 2) vis[dn] = 0;
            }
        }
        // only for a perspective camera (w = -z) whose scene is in front of it
        bool persp = s->proj[12] == 0 && s->proj[13] == 0 && s->proj[15] == 0 && s->proj[14] != 0;
        if (persp && wmax > wmin && wmin > 0) {
            float n = s->proj[11] != 0 ? s->proj[11] / (s->proj[10] - 1) : 1.f;   // the camera's near plane
            wmin = std::max(wmin * 0.97f - 1.f, std::max(n, 0.5f)); wmax = wmax * 1.03f + 1.f;
            if (wmax > wmin) {
                float al = (wmax + wmin) / (wmax - wmin), be = -2.f * wmin * wmax / (wmax - wmin);
                for (int j = 0; j < 4; j++) P[8 + j] = al * s->proj[12 + j] + (j == 3 ? be : 0.f);
            }
        }
    }
    float Z[4]; memcpy(Z, P + 8, sizeof Z);
    for (int j = 0; j < 4; j++) P[8 + j] = a * Z[j] + b * P[12 + j];
    // viewport (DS: y from the bottom): the part of the session's viewport on this screen (canvas rows
    // g_oy .. g_oy + 191); pixels outside it are clipped by the hardware. When that is only part of
    // the viewport, clip y is mapped so the viewport's rows land where they belong: canvas row
    // Y = vy + (1 - yn) / 2 * vh, hardware yh = 1 - 2 (Y - r0) / (r1 - r0) for the rows r0 .. r1 shown.
    int r0 = std::max(s->vy, g_oy), r1 = std::min(s->vy + s->vh, g_oy + 192);
    int x1 = std::max(0, s->vx), x2 = std::min(255, s->vx + s->vw - 1);
    int y1 = 192 - (r1 - g_oy), y2 = 191 - (r0 - g_oy);
    if (x2 < x1 || r1 <= r0) { g_depth = d0 + K + 2; return; }
    if (r0 != s->vy || r1 != s->vy + s->vh) {
        float H = (float)(r1 - r0), A = s->vh / H, B = 1.f - (2.f * (s->vy - r0) + s->vh) / H;
        for (int j = 0; j < 4; j++) P[4 + j] = A * P[4 + j] + B * P[12 + j];
    }
    GFX_VIEWPORT = (uint32_t)x1 | (uint32_t)y1 << 8 | (uint32_t)x2 << 16 | (uint32_t)y2 << 24;
    MATRIX_CONTROL = 0; loadMatrix(P);
    MATRIX_CONTROL = 1;
    size_t di = 0;
    for (const M3Draw& d : s->draws) {
        if (!vis[di++]) continue;
        M3Mesh* m = (M3Mesh*)d.mesh.get();
        M3VertexBuffer* vb = (M3VertexBuffer*)m->vb.get();
        if (!vb || !vb->pos) continue;
        M3VertexArray* pa = (M3VertexArray*)vb->pos.get();
        if (pa->ccount < 3) continue;
        // model: position = scale * raw + bias, the raw shorts sent as 4.12 (raw / 4096)
        float M[16], S[16] = {vb->pscale * 4096, 0, 0, vb->pbias[0], 0, vb->pscale * 4096, 0, vb->pbias[1], 0, 0, vb->pscale * 4096, vb->pbias[2], 0, 0, 0, 1};
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                M[i * 4 + j] = d.mv[i * 4] * S[j] + d.mv[i * 4 + 1] * S[4 + j] + d.mv[i * 4 + 2] * S[8 + j] + d.mv[i * 4 + 3] * S[12 + j];
        loadMatrix(M);
        for (size_t k = 0; k < m->strips.size(); k++) {
            M3Strips* st = (M3Strips*)m->strips[k].get();
            M3Appearance* ap = (M3Appearance*)m->apps[k].get();
            if (!st || !ap) continue;
            JImage* im = texImage(ap);
            Piece* p = nullptr;
            if (im) { needImage(im, true, p); if (p && (p->used != g_frame || p->off < 0)) p = nullptr; }
            M3Texture* tx = p ? (M3Texture*)ap->tex[0].get() : nullptr;
            M3PolygonMode* pm = (M3PolygonMode*)ap->poly.get();
            int cull = pm ? pm->culling : 160;
            bool ccw = !pm || pm->winding == 168;
            // DS: front faces as set by M3G_DS_FRONT_CW (clockwise on screen) or counter-clockwise
#ifdef M3G_DS_FRONT_CW
            bool flip = ccw;
#else
            bool flip = !ccw;
#endif
            uint32_t cullBits = cull == 162 ? POLY_CULL_NONE : ((cull == 160) != flip ? POLY_CULL_BACK : POLY_CULL_FRONT);
            GFX_POLY_FORMAT = POLY_ALPHA(31) | cullBits | POLY_ID(0) | (1u << 13) | (1u << 12);
            if (p) {
                GFX_TEX_FORMAT = (7u << 26) | ((uint32_t)(p->off >> 3) & 0xffff) | ((uint32_t)(p->lw - 3) << 20) | ((uint32_t)(p->lh - 3) << 23)
                               | (tx->wrapS == 241 ? 1u << 16 : 0) | (tx->wrapT == 241 ? 1u << 17 : 0);
                color(0x7fff);
                m3g_texcoords(vb, im->w, im->h);
            } else {
                GFX_TEX_FORMAT = 0;
                uint32_t dc = vb->defColor;
                color(((dc >> 19) & 0x1f) | (((dc >> 11) & 0x1f) << 5) | (((dc >> 3) & 0x1f) << 10));
            }
            // per-vertex colours (no lighting: the game drops the materials), untextured parts only
            const std::vector<uint16_t>* vc = p ? nullptr : m3g_colors(vb);
            const uint16_t* vcs = vc ? vc->data() : nullptr;
            int nvc = vc ? (int)vc->size() : 0;
            const int16_t* tcs = p ? vb->tcFix.data() : nullptr;
            const int16_t* pos = pa->d.data();
            int cc = pa->ccount, nv = pa->n, ntc = p ? (int)vb->tcFix.size() / 2 : 0;
            size_t o = 0;
            for (int len : st->lens) {
                if (len >= 3) {
                    GFX_BEGIN = GL_TRIANGLE_STRIP;
                    for (int j = 0; j < len; j++) {
                        int i = st->idx[o + j];
                        if (i >= nv) i = 0;
                        if (tcs && i < ntc) GFX_TEX_COORD = (uint32_t)(uint16_t)tcs[2 * i] | (uint32_t)(uint16_t)tcs[2 * i + 1] << 16;
                        if (vcs && i < nvc) GFX_COLOR = vcs[i];
                        const int16_t* q = pos + (size_t)i * cc;
                        GFX_VERTEX16 = (uint32_t)(uint16_t)q[0] | (uint32_t)(uint16_t)q[1] << 16;
                        GFX_VERTEX16 = (uint32_t)(uint16_t)q[2];
                    }
                    GFX_END = 0;
                }
                o += len;
            }
        }
    }
    // back to the 2D setup
    GFX_VIEWPORT = 0 | (0 << 8) | (255u << 16) | (191u << 24);
    MATRIX_CONTROL = 0; MATRIX_IDENTITY = 0;
    glOrthof32(0, SW, g_oy + 192, g_oy, -(ZBOX << 12), ZBOX << 12);
    MATRIX_CONTROL = 2; MATRIX_IDENTITY = 0;
    g_depth = d0 + K + 2;
}
#else
constexpr int ZBOX = 1;
inline bool needSession(const GCmd&, bool) { return true; }
#endif
}  // namespace

void gpu_init() {
    irqSet(IRQ_VBLANK, gpuVblank);
    irqEnable(IRQ_VBLANK);
    for (auto& v : g_free) v.clear();
    for (uint32_t off = 0; off < VRAM_BYTES; off += 1u << MAXO) g_free[NO - 1].push_back(off);
    glInit();
    vramSetBankF(VRAM_F_TEX_PALETTE_SLOT0); vramSetBankG(VRAM_G_TEX_PALETTE_SLOT1);
    glEnable(GL_TEXTURE_2D | GL_BLEND);
    glDisable(GL_ANTIALIAS | GL_OUTLINE | GL_FOG);
    glClearColor(0, 0, 0, 31);
    glClearPolyID(63);
    glClearDepth(GL_MAX_DEPTH);
    glViewport(0, 0, 255, 191);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    glOrthof32(0, SW, SH, 0, -(ZBOX << 12), ZBOX << 12);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    glMatrixMode(GL_TEXTURE); glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
}

static void freeInfo(JImage* im) {
    Tex* t = (Tex*)((ImgInfo*)im->gtex)->tex;
    if (!t) return;
    for (Piece* p : t->pieces) { evict(p); delete p; }
    if (t->pal) { palEvict(t->pal); delete t->pal; }
    delete t;
}

struct Item { GCmd* c; int16_t ox, oy; bool sh; TMove m; };
#ifdef J2_TEXLIST
char g_texList[4096];
#endif
static uint32_t g_sendCost;    // plat ticks a send takes (average)
#ifdef GAME_TWEEN
static int g_tweenShown = 256; // t8 of the frame last sent for this list
static uint32_t g_tweenLag;    // shown this long after the tick's start, plus a tick (plat ticks)
#endif
// Send the list (at t8 between the last two ticks: 256 = the last tick as it is) to the 3D engine.
// (GAME_DUAL_SCREEN: src = the bottom half's commands, copied when the top half was sent, with their
// polygon points srcPts.)
#ifdef GAME_DUAL_FREEZE
static bool g_lastPartial = false;
#endif
static void sendList(int t8, std::vector<GCmd>* src = nullptr, const int16_t* srcPts = nullptr) {
    const int16_t* pts = src ? srcPts : g_pts.data();
    uint32_t t0 = plat_ticks();
    static std::vector<jref> keep[2];   // images of dropped commands the hardware may still draw
    g_frame++;
    keep[g_frame & 1].clear();          // dropped before the frame on screen: unused now
    for (jref& r : g_dropped) keep[g_frame & 1].push_back(std::move(r));
    g_dropped.clear();
    g_upRefs.clear(); g_ups.clear(); g_upK = 0; g_upRow = 0;
    g_upBytes = 0;
    static std::vector<Item> items;
    items.clear();
#ifdef GAME_TWEEN
    if (g_tween && t8 < 256)
        tweenWalk(t8, [&](GCmd& c, int ox, int oy, bool sh, const TMove& m) { items.push_back({&c, (int16_t)ox, (int16_t)oy, sh && (ox || oy), m}); });
    else
#endif
    if (src) { for (GCmd& c : *src) items.push_back({&c, 0, 0, false, {}}); }
    else {
        for (auto* v : {&g_keep, &g_last})
            for (GCmd& c : *v) {
#ifdef GAME_DUAL_SCREEN
                if (c.HALF_HI <= g_oy || c.HALF_LO >= g_oy + 192) continue;   // not on this screen
#endif
                items.push_back({&c, 0, 0, false, {}});
            }
    }
    // as much of the list as the hardware takes in one frame (more is dropped: drawn the next time it fits)
    const size_t nall = items.size();
    size_t n = 0; int polys = 0, verts = 0;
    bool retried = false;
    for (; n < nall; n++) {
        const GCmd& c = *items[n].c;
        int cp = cmdPolys(c), cv = cmdVerts(c);
        if (polys + cp > 1700 || verts + cv > 5600) break;
        if ((c.kind == 1 && !needPieces(c, false))
#ifdef GAME_M3G
            || (c.kind == 3 && !needSession(c, false))
#endif
            ) {
            // maybe evicting what the frame on screen uses makes room (it may show garbage for a frame)
            if (retried || !(c.kind == 1 ? needPieces(c, true) : needSession(c, true))) break;
            retried = true;
#ifdef JRT_PROFILE
            g_gpuStats[5]++;
#endif
        }
        polys += cp; verts += cv;   // pieces split few blits
    }
    if (n == 0 && nall) n = 1;
#ifdef GAME_DUAL_FREEZE
    g_lastPartial = n < nall;
#endif
#ifdef JRT_TEXDBG
    if (n < nall) { static int shown = 0; if (shown++ < 2) {
        std::set<JImage*> seen; unsigned tot = 0;
        for (size_t k = 0; k < nall; k++) { const GCmd& c = *items[k].c; if (c.kind != 1) continue; JImage* im = (JImage*)c.img.get(); if (!seen.insert(im).second) continue;
            Tex* t = texOf(im); unsigned b = 0; for (Piece* p : t->pieces) b += 1u << order(p);
            tot += b; if (b >= 16384) printf("%dx%d %uK%s\n", im->w, im->h, b >> 10, k >= n ? " *" : ""); }
        printf("n %u/%u tex %uK\n", (unsigned)n, (unsigned)nall, tot >> 10); } }
#endif
    g_gpuPerf[0] += n; g_gpuPerf[1] += g_upBytes; g_gpuPerf[2] += n < nall;
#ifdef J2_TEXLIST
    if (n < nall || g_upBytes) {   // test builds: the pictures of a list that did not fit, for the debugger
        std::set<JImage*> seen; int o = 0; unsigned tot = 0;
        for (size_t k = 0; k < nall; k++) { const GCmd& c = *items[k].c; if (c.kind != 1) continue; JImage* im = (JImage*)c.img.get(); if (!seen.insert(im).second) continue;
            Tex* t = texOf(im); unsigned b = 0, u = 0; for (Piece* p : t->pieces) { b += 1u << order(p); if (p->used == g_frame) u += 1u << order(p); }
            tot += b; if (o < 3900) o += snprintf(g_texList + o, 100, "%dx%d %uK used %uK pieces %d at %d,%d%s\n", im->w, im->h, b >> 10, u >> 10, (int)t->pieces.size(), c.dx, c.dy, k >= n ? " *" : ""); }
        snprintf(g_texList + o, 90, "half %d n %u/%u total %uK copied %uK", g_oy, (unsigned)n, (unsigned)nall, tot >> 10, (unsigned)g_upBytes >> 10); }
#endif
#ifdef JRT_PROFILE
    g_gpuStats[0] += n; g_gpuStats[2] += g_upBytes;
    if (n < nall) g_gpuStats[3]++;
#endif
#ifdef GAME_DUAL_FREEZE
    if (g_upBytes >= 4096) {   // big pictures: straight to VRAM once the half on screen shows from its capture
        if (!src) { JPROF(JP_VBLANK); perf_wait_begin(); while (g_onHalf >= 0 && !g_frozen && !g_flushPending && !g_swapAt) swiWaitForVBlank(); perf_wait_end(); }
        if (g_frozen && !g_flushPending && !g_swapAt && !g_upPending) {
            VRAM_A_CR = VRAM_ENABLE | VRAM_A_LCD; VRAM_B_CR = VRAM_ENABLE | VRAM_B_LCD;
            for (Up& u : g_ups) for (int r = 0; r < u.p->h; r++) rowToVram(u.p, r);
            palsToVram();
            VRAM_A_CR = VRAM_ENABLE | VRAM_A_TEXTURE_SLOT0; VRAM_B_CR = VRAM_ENABLE | VRAM_B_TEXTURE_SLOT1;
            g_ups.clear();
        }
    }
#endif
    if (!g_ups.empty() || !g_palUps.empty()) {
        for (Up& u : g_ups) g_upRefs.push_back(jref(u.p->im));
        for (Pal* p : g_palUps) g_upRefs.push_back(jref(p->im));
        g_upPending = true;
    }
    g_depth = 0;
#ifdef GAME_DUAL_SCREEN
    MATRIX_CONTROL = 0; MATRIX_IDENTITY = 0;
    glOrthof32(0, 256, g_oy + 192, g_oy, -(ZBOX << 12), ZBOX << 12);
    MATRIX_CONTROL = 2; MATRIX_IDENTITY = 0;
#endif
#ifdef GAME_M3G
    int nsess = 0;
    for (size_t i = 0; i < n; i++) if (items[i].c->kind == 3) nsess++;
    int slabK = nsess ? std::min(6000, (int)((2 * ZSTART - 16 - (int)n - 4 * nsess) / nsess)) : 0;
    if (nsess && slabK < 64) slabK = 64;
    g_depth = -ZSTART;
#endif
    for (size_t i = 0; i < n; i++) {
        Item& it = items[i];
        TSaved sv;
        if (it.sh && !tshift(*it.c, it.ox, it.oy, it.m, sv)) continue;
        struct Un { Item& it; TSaved& sv; ~Un() { if (it.sh) tunshift(*it.c, sv); } } un{it, sv};
        const GCmd& c = *it.c;
        if (c.alpha == 0) continue;
        if (c.kind == 0) {
            begin(GL_QUADS, c.alpha, 0);
            color(c.col & 0x7fff);
            vtxz(c.x0, c.y0); vtx(c.x0, c.y1); vtx(c.x1, c.y1); vtx(c.x1, c.y0);
            g_depth++;
        } else if (c.kind == 1) {
            drawBlit(c);
#ifdef GAME_M3G
        } else if (c.kind == 3) {
            drawSession(c, slabK);
#endif
        } else {
            int L = std::max(0, (int)c.sx), T = std::max(0, (int)c.sy), R = std::min(SW, c.sx + c.sw), B = std::min(SH, c.sy + c.sh);
            bool inside = true;
            const int16_t* q = pts + c.pt;
            for (int i = 0; i < c.n; i++) if (q[2 * i] < L || q[2 * i] > R || q[2 * i + 1] < T || q[2 * i + 1] > B) inside = false;
            // the screen edges clip in hardware; any other clip rectangle in software, triangle by triangle
            bool soft = !inside && (L > 0 || T > 0 || R < SW || B < SH);
            begin(GL_TRIANGLES, c.alpha, 0);
            color(c.col & 0x7fff);
            bool first = true;
            for (int i = 1; i + 1 < c.n; i++) {
                int xs[8] = {q[0], q[2 * i], q[2 * i + 2]}, ys[8] = {q[1], q[2 * i + 1], q[2 * i + 3]}, k = 3;
                if (soft) k = clipPoly(xs, ys, 3, L, T, R, B, xs, ys);
                for (int j = 1; j + 1 < k; j++) {
                    if (first) vtxz(xs[0], ys[0]); else vtx(xs[0], ys[0]);
                    first = false;
                    vtx(xs[j], ys[j]); vtx(xs[j + 1], ys[j + 1]);
                }
            }
            g_depth++;
        }
    }
#ifdef JRT_PROFILE
    g_gpuStats[1] += g_depth;
#endif
    // Flush now if the engine is done and the swap can still make this vblank; otherwise the vblank
    // interrupt flushes (after the uploads).
    // (GAME_DUAL_SCREEN, lines 194-262: the vblank interrupt has run, so the swap is at the next one too.)
#ifdef GAME_DUAL_SCREEN
    g_sentHalf = g_oy ? 1 : 0;
#endif
    g_flushPending = true;
#ifdef GAME_DUAL_SCREEN
    auto inTime = [] { int vc = REG_VCOUNT; return vc < 186 || vc >= 194; };
    while (REG_VCOUNT == 192 || REG_VCOUNT == 193) {}   // a short list sent right at the vblank: two lines' wait, not a whole frame's
#else
    auto inTime = [] { return REG_VCOUNT < 186; };
#endif
    while (!g_upPending && !gxIdle() && inTime()) {}
    ArmIrqState st = armIrqLockByPsr();
    if (g_flushPending && !g_upPending && !g_swapAt && gxIdle() && inTime()) flushNow();
    armIrqUnlockByPsr(st);
    uint32_t c = plat_ticks() - t0;
    g_sendCost = g_sendCost ? (g_sendCost * 3 + c) / 4 : c;
    plat_gpu_frame();
}
#ifdef GAME_TWEEN
// the vblank at which a list sent at time t would go on (plat ticks)
static uint32_t shownAt(uint32_t t) {
    const uint32_t line = plat_tick_hz() / 15734, frame = line * 263;   // 263 lines a frame, 59.83 a second
    uint32_t now = plat_ticks();
    int vc = REG_VCOUNT;
    uint32_t v = now + (uint32_t)(vc < 192 ? 192 - vc : 263 - vc + 192) * line;   // next vblank
    while ((int32_t)(v - t) < 0) v += frame;
    return v + frame;   // sent before it, on from the one after
}
static int tweenAt(uint32_t shown) {   // where between the two ticks a frame shown then is
    int32_t s = (int32_t)(shown - g_tickStart - g_tweenLag);
    if (s <= 0) return 0;
    if ((uint32_t)s >= g_tickPeriod) return 256;
    return (int)((uint64_t)s * 256 / g_tickPeriod);
}
bool gpu_tween() {
    if (!g_tween || g_tweenShown >= 256) return false;
    if (g_flushPending || g_swapAt || g_upPending) return false;   // the last one is not on yet
    uint32_t now = plat_ticks(), margin = plat_tick_hz() / 500;
    if ((int32_t)(g_tickStart + g_tickPeriod - (now + g_sendCost + margin)) < 0) return false;   // the game's next tick would wait
    int t8 = tweenAt(shownAt(now + g_sendCost));
    if (t8 <= g_tweenShown) return false;
    if (t8 > 240) t8 = 256;
    g_tweenShown = t8;
    sendList(t8);
    return true;
}
#endif

#ifdef GAME_DUAL_SCREEN
static std::vector<GCmd> g_bot;      // the bottom half's commands (copies) and their polygon points
static std::vector<int16_t> g_botPts;
// the bottom half, once the top half is on screen
#ifdef GAME_DUAL_FREEZE
// the bottom half as sent last: when it is the same again, its capture still shows it
static std::vector<GCmd> g_botPrev; static std::vector<int16_t> g_botPrevPts; static std::vector<uint32_t> g_botPrevVer;
static bool g_botPrevOk = false;
static bool sameCmd(const GCmd& a, const int16_t* ap, const GCmd& b, const int16_t* bp, uint32_t bver) {
    if (a.kind != b.kind || a.alpha != b.alpha || a.tr != b.tr || a.n != b.n || a.a8 != b.a8 || a.col != b.col) return false;
    if (a.x0 != b.x0 || a.y0 != b.y0 || a.x1 != b.x1 || a.y1 != b.y1) return false;
    if (a.kind == 3) return false;
    if (a.kind == 1) {
        if (a.img.get() != b.img.get() || ((JImage*)a.img.get())->ver != bver) return false;
        if (a.sx != b.sx || a.sy != b.sy || a.sw != b.sw || a.sh != b.sh || a.dx != b.dx || a.dy != b.dy || a.dw != b.dw || a.dh != b.dh) return false;
    }
    if (a.kind == 2) for (int i = 0; i < 2 * a.n; i++) if (ap[a.pt + i] != bp[b.pt + i]) return false;
    return true;
}
static bool botSame() {
    if (!g_botPrevOk || g_bot.size() != g_botPrev.size()) return false;
    for (size_t i = 0; i < g_bot.size(); i++)
        if (!sameCmd(g_bot[i], g_botPts.data(), g_botPrev[i], g_botPrevPts.data(), g_botPrevVer[i])) return false;
    return true;
}
#endif
void gpu_poll() {
    if (!g_botPending || g_flushPending || g_swapAt) return;
    g_botPending = false;
#ifdef GAME_DUAL_FREEZE
    if (botSame()) return;   // the bottom screen shows its capture as it is
    g_botPrev = g_bot; g_botPrevPts = g_botPts; g_botPrevVer.clear();
    for (const GCmd& c : g_bot) g_botPrevVer.push_back(c.kind == 1 ? ((JImage*)c.img.get())->ver : 0);
#endif
    int keepOy = g_oy;
    TRC(5); g_oy = 192; sendList(256, &g_bot, g_botPts.data()); TRC(6);
    g_oy = keepOy;
#ifdef GAME_DUAL_FREEZE
    g_botPrevOk = !g_lastPartial;
#endif
}
#endif
// Before sleep mode: let the list under way go on screen and its capture finish (a few vblanks at most), or a capture
// cut in half would stay on a screen that is not drawn again. A waiting bottom half is sent after waking up.
void gpu_settle() {
    for (int i = 0; i < 12; i++) {
        bool busy = g_flushPending || g_swapAt || g_upPending || (REG_DISPCAPCNT & DCAP_ENABLE);
#ifdef GAME_DUAL_FREEZE
        busy = busy || (g_onHalf >= 0 && !g_frozen);
#endif
        if (!busy) break;
        swiWaitForVBlank();
    }
}
#ifdef J2_GPUCHECK
// test builds: both screens' captures (what the 3D engine drew) against the same list drawn in software
volatile unsigned g_chk[8];   // frames checked, wrong pixels in the last one, in all, the last frame's first wrong one: x, y, is, should be; opaque lists cut
const void* volatile g_chkPtr[2];   // the two pictures compared last: software, hardware
static std::vector<uint16_t> g_chkSoft;   // the frame being checked, drawn in software when it was sent (empty: none)
static void gpuCheckNew() {
    static unsigned nth = 0; if (++nth % 6) return;
    g_chkSoft.assign(SW * SH, 0x8000); drawSoftware(g_chkSoft.data(), g_keep); drawSoftware(g_chkSoft.data(), g_last);
}
static void gpuCheck() {
    if (g_chkSoft.empty()) return;
    while (g_flushPending || g_swapAt) swiWaitForVBlank();
    static std::vector<uint16_t> soft, cap; soft.swap(g_chkSoft); g_chkSoft.clear(); cap.assign(256 * 384, 0);
    for (int i = 0; i < 3; i++) swiWaitForVBlank();   // the bottom half drawn and captured
    uint8_t d = VRAM_D_CR, c = VRAM_C_CR;
    VRAM_C_CR = VRAM_ENABLE | VRAM_C_LCD; VRAM_D_CR = VRAM_ENABLE | VRAM_D_LCD;
    memcpy(cap.data(), (void*)VRAM_D, 256 * 192 * 2); memcpy(cap.data() + 256 * 192, (void*)VRAM_C, 256 * 192 * 2);
    VRAM_C_CR = c; VRAM_D_CR = d;
    unsigned bad = 0;
    for (int y = 0; y < SH; y++) for (int x = 0; x < SW; x++) {
#ifdef GAME_SIDEWAYS
        uint16_t h = cap[x * 256 + 255 - y];
#else
        uint16_t h = cap[y * 256 + x];
#endif
        uint16_t s = soft[y * SW + x];
        int dr = abs((h & 31) - (s & 31)), dg = abs((h >> 5 & 31) - (s >> 5 & 31)), db = abs((h >> 10 & 31) - (s >> 10 & 31));
        if (dr > 2 || dg > 2 || db > 2) { if (!bad++) { g_chk[3] = x; g_chk[4] = y; g_chk[5] = h; g_chk[6] = s; } }
    }
    g_chkPtr[0] = soft.data(); g_chkPtr[1] = cap.data();
    g_chk[0]++; g_chk[1] = bad; g_chk[2] += bad;
}
#endif
void gpu_present() {
#ifdef GAME_DUAL_SCREEN
    TRC(1);
    { JPROF(JP_VBLANK); perf_wait_begin(); while (g_botPending && (g_flushPending || g_swapAt)) swiWaitForVBlank(); perf_wait_end(); }
    gpu_poll();
#ifdef J2_GPUCHECK
    gpuCheck();
#endif
    g_inPresent = true;
    if (!beginList()) { g_inPresent = false; return; }
#ifdef J2_GPUCHECK
    gpuCheckNew();
#endif
#else
    if (!beginList()) return;   // nothing new: the 3D engine keeps drawing the last list
#endif
    // The frame before must be on before this one is sent: one frame per vertical blank. Usually it is long since; otherwise wait (the CPU would stall on the FIFO anyway).
    { JPROF(JP_VBLANK); perf_wait_begin(); while (g_flushPending || g_swapAt) swiWaitForVBlank(); perf_wait_end(); }
    JPROF(JP_PRESENT);
    g_gpuPerf[3]++;
    int t8 = 256;
#ifdef GAME_TWEEN
    if (g_tween) {
        // shown a tick late plus the time to get a tick on screen, so frames between follow at an even pace
        uint32_t shown = shownAt(plat_ticks() + g_sendCost);
        uint32_t lag = shown - g_tickStart;
        if (lag > plat_tick_hz() / 10) lag = plat_tick_hz() / 10;
        g_tweenLag = g_tweenLag ? (g_tweenLag * 7 + lag) / 8 : lag;
        t8 = tweenAt(shown);
        if (t8 > 240) t8 = 256;
    }
    g_tweenShown = t8;
#endif
#ifdef GAME_DUAL_SCREEN
    // The top half now; the bottom half once the top one is on (the next vblank), sent by gpu_poll
    // while the game makes its next frame: its commands are copied, as the game's drawing changes the
    // list. The bottom one stays on (the 3D engine keeps drawing it, the top screen shows its
    // capture) until the next list.
    TRC(2); g_oy = 0; sendList(t8); TRC(3);
    g_bot.clear(); g_botPts.clear();
    for (auto* v : {&g_keep, &g_last})
        for (const GCmd& c : *v) {
            if (c.HALF_HI <= 192) continue;
            g_bot.push_back(c);
            if (c.kind == 2) { g_bot.back().pt = (uint32_t)g_botPts.size(); g_botPts.insert(g_botPts.end(), g_pts.begin() + c.pt, g_pts.begin() + c.pt + 2 * c.n); }
        }
    g_botPending = true;
    g_inPresent = false;
#else
    sendList(t8);
#endif
}
#endif
#endif
}  // namespace jrt
