// GAME_M3G: Mobile 3D Graphics (JSR-184) subset, see m3g.h.
#include "m3g.h"
#include "plat.h"
#include "game_config.h"
#include "rt_api.h"
#include "gpu.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <string>
#include "third_party/stb_image.h"   // (its zlib decoder: no libz needed)

using namespace jrt;
#define SELF(T) ((T*)nn(self))


namespace {
// ---------------------------------------------------------------- matrices (row-major, column vectors)
void mmul(const float* a, const float* b, float* r) {
    float t[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j] + a[i * 4 + 3] * b[12 + j];
    memcpy(r, t, sizeof t);
}
void mident(float* m) { for (int i = 0; i < 16; i++) m[i] = (i % 5) == 0 ? 1.f : 0.f; }
bool minvert(const float* m, float* out) {
    float inv[16];
    inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
    float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    if (det == 0) return false;
    det = 1.f / det;
    for (int i = 0; i < 16; i++) out[i] = inv[i] * det;
    return true;
}
void mrotate(float* m, float angleDeg, float ax, float ay, float az) {   // m = m * R
    float len = sqrtf(ax * ax + ay * ay + az * az);
    if (angleDeg == 0 || len == 0) return;
    ax /= len; ay /= len; az /= len;
    float a = angleDeg * 3.14159265358979f / 180.f, c = cosf(a), s = sinf(a), t = 1 - c;
    float r[16] = {t * ax * ax + c, t * ax * ay - s * az, t * ax * az + s * ay, 0,
                   t * ax * ay + s * az, t * ay * ay + c, t * ay * az - s * ax, 0,
                   t * ax * az - s * ay, t * ay * az + s * ax, t * az * az + c, 0,
                   0, 0, 0, 1};
    mmul(m, r, m);
}

// ---------------------------------------------------------------- .m3g file loader
struct Reader {
    const uint8_t* p; size_t n, o = 0;
    bool ok = true;
    uint8_t u8() { if (o + 1 > n) { ok = false; return 0; } return p[o++]; }
    uint16_t u16() { uint16_t a = u8(); return a | (uint16_t)(u8() << 8); }
    uint32_t u32() { uint32_t a = u16(); return a | ((uint32_t)u16() << 16); }
    float f32() { uint32_t v = u32(); float f; memcpy(&f, &v, 4); return f; }
    void skip(size_t k) { if (o + k > n) { ok = false; o = n; } else o += k; }
};
struct Loader {
    std::vector<jref> objs;   // index 0 = null, then the file's objects in order (header included)
    jref ref(uint32_t i) { return i < objs.size() ? objs[i] : jref(); }
    void object3d(Reader& r, M3Obj* o) {
        o->uid = (int32_t)r.u32();
        uint32_t n = r.u32(); r.skip(4 * n);   // animation tracks
        n = r.u32();
        for (uint32_t i = 0; i < n && r.ok; i++) { r.u32(); uint32_t len = r.u32(); r.skip(len); }   // user parameters
    }
    void transformable(Reader& r, float* m) {
        mident(m);
        if (r.u8()) {
            float tx = r.f32(), ty = r.f32(), tz = r.f32(), sx = r.f32(), sy = r.f32(), sz = r.f32();
            float ang = r.f32(), ax = r.f32(), ay = r.f32(), az = r.f32();
            m[3] = tx; m[7] = ty; m[11] = tz;
            mrotate(m, ang, ax, ay, az);
            float s[16]; mident(s); s[0] = sx; s[5] = sy; s[10] = sz;
            mmul(m, s, m);
        }
        if (r.u8()) {
            float g[16]; for (float& v : g) v = r.f32();
            mmul(m, g, m);
        }
    }
    void node(Reader& r, M3Node* nd) {
        transformable(r, nd->local);
        nd->render = r.u8() != 0;
        r.u8(); r.u8(); r.u32();   // picking, alpha factor, scope
        if (r.u8()) r.skip(10);    // alignment
    }
    jref make(int type, Reader& r) {
        switch (type) {
        case 3: {   // Appearance
            M3Appearance* a = new M3Appearance(); jref o(a); object3d(r, a);
            a->layer = (int8_t)r.u8();
            a->comp = ref(r.u32()); r.u32(); a->poly = ref(r.u32()); a->material = ref(r.u32());
            uint32_t n = r.u32();
            for (uint32_t i = 0; i < n && r.ok; i++) a->tex.push_back(ref(r.u32()));
            return o;
        }
        case 4: {   // Background
            M3Background* b = new M3Background(); jref o(b); object3d(r, b);
            uint8_t c[4]; for (auto& v : c) v = r.u8();
            b->color = (uint32_t)c[3] << 24 | (uint32_t)c[0] << 16 | (uint32_t)c[1] << 8 | c[2];
            r.u32(); r.u8(); r.u8(); r.skip(16);
            b->depthClear = r.u8() != 0; b->colorClear = r.u8() != 0;
            return o;
        }
        case 5: {   // Camera
            M3Camera* c = new M3Camera(); jref o(c); object3d(r, c); node(r, c);
            c->type = r.u8();
            if (c->type == 48) { for (float& v : c->proj) v = r.f32(); }
            else {
                float fovy = r.f32(), aspect = r.f32(), nearZ = r.f32(), farZ = r.f32();
                m3gPerspective(c, fovy, aspect, nearZ, farZ);
            }
            return o;
        }
        case 6: {   // CompositingMode
            M3Compositing* c = new M3Compositing(); jref o(c); object3d(r, c);
            c->depthTest = r.u8(); c->depthWrite = r.u8(); c->colorWrite = r.u8(); r.u8();
            c->blending = r.u8(); c->alphaThreshold = r.u8();
            return o;
        }
        case 8: {   // PolygonMode
            M3PolygonMode* p = new M3PolygonMode(); jref o(p); object3d(r, p);
            p->culling = r.u8(); r.u8(); p->winding = r.u8();
            return o;
        }
        case 9: case 22: {   // Group, World
            M3Group* g = type == 22 ? new M3World() : new M3Group(); jref o(g); object3d(r, g); node(r, g);
            uint32_t n = r.u32();
            for (uint32_t i = 0; i < n && r.ok; i++) g->children.push_back(ref(r.u32()));
            if (type == 22) { M3World* w = (M3World*)g; w->camera = ref(r.u32()); w->background = ref(r.u32()); }
            return o;
        }
        case 10: {   // Image2D
            M3Image* im = new M3Image(); jref o(im); object3d(r, im);
            int fmt = r.u8(); bool mut = r.u8() != 0;
            im->w = (int)r.u32(); im->h = (int)r.u32();
            JImage* ji = new JImage(); im->img = jref(ji);
            ji->w = im->w; ji->h = im->h; ji->px.assign((size_t)im->w * im->h, 0x8000);
            if (!mut) {
                uint32_t pn = r.u32(); const uint8_t* pal = r.p + r.o; r.skip(pn);
                uint32_t xn = r.u32(); const uint8_t* px = r.p + r.o; r.skip(xn);
                if (!r.ok) return o;
                int bpp = fmt == 96 || fmt == 97 ? 1 : fmt == 98 ? 2 : fmt == 99 ? 3 : 4;
                for (int i = 0; i < im->w * im->h; i++) {
                    const uint8_t* q;
                    if (pn) { uint32_t k = (uint32_t)px[i] * bpp; if (k + bpp > pn) continue; q = pal + k; }
                    else { if ((uint32_t)(i + 1) * bpp > xn) break; q = px + (size_t)i * bpp; }
                    int R, G, B, A = 255;
                    switch (fmt) {
                    case 96: R = G = B = 255; A = q[0]; break;
                    case 97: R = G = B = q[0]; break;
                    case 98: R = G = B = q[0]; A = q[1]; break;
                    case 99: R = q[0]; G = q[1]; B = q[2]; break;
                    default: R = q[0]; G = q[1]; B = q[2]; A = q[3]; break;
                    }
                    ji->px[i] = (A >= 128 ? 0x8000 : 0) | (R >> 3) | ((G >> 3) << 5) | ((B >> 3) << 10);
                }
            }
            return o;
        }
        case 11: {   // TriangleStripArray
            M3Strips* s = new M3Strips(); jref o(s); object3d(r, s);
            int enc = r.u8();
            uint32_t start = 0; std::vector<uint32_t> explicitIdx;
            if (enc == 0) start = r.u32(); else if (enc == 1) start = r.u8(); else if (enc == 2) start = r.u16();
            else {
                uint32_t n = r.u32();
                for (uint32_t i = 0; i < n && r.ok; i++) explicitIdx.push_back(enc == 128 ? r.u32() : enc == 129 ? r.u8() : r.u16());
            }
            uint32_t nl = r.u32(); uint32_t k = 0;
            for (uint32_t i = 0; i < nl && r.ok; i++) {
                int len = (int)r.u32(); s->lens.push_back(len);
                for (int j = 0; j < len; j++, k++) s->idx.push_back((uint16_t)(explicitIdx.empty() ? start + k : (k < explicitIdx.size() ? explicitIdx[k] : 0)));
                if (len >= 3) s->tris += len - 2;
            }
            return o;
        }
        case 13: { M3Material* m = new M3Material(); jref o(m); object3d(r, m); return o; }
        case 14: {   // Mesh
            M3Mesh* m = new M3Mesh(); jref o(m); object3d(r, m); node(r, m);
            m->vb = ref(r.u32());
            uint32_t n = r.u32();
            for (uint32_t i = 0; i < n && r.ok; i++) { m->strips.push_back(ref(r.u32())); m->apps.push_back(ref(r.u32())); }
            return o;
        }
        case 17: {   // Texture2D
            M3Texture* t = new M3Texture(); jref o(t); object3d(r, t);
            float m[16]; transformable(r, m);
            t->image = ref(r.u32()); r.skip(3);
            t->blending = r.u8(); t->wrapS = r.u8(); t->wrapT = r.u8(); r.u8(); r.u8();
            return o;
        }
        case 20: {   // VertexArray
            M3VertexArray* a = new M3VertexArray(); jref o(a); object3d(r, a);
            a->csize = r.u8(); a->ccount = r.u8(); int enc = r.u8(); a->n = r.u16();
            a->d.resize((size_t)a->n * a->ccount);
            int prev[4] = {0, 0, 0, 0};
            for (int i = 0; i < a->n && r.ok; i++)
                for (int c = 0; c < a->ccount; c++) {
                    int v = a->csize == 1 ? (int8_t)r.u8() : (int16_t)r.u16();
                    if (enc == 1) { v = a->csize == 1 ? (int8_t)(prev[c] + v) : (int16_t)(prev[c] + v); prev[c] = v; }
                    a->d[(size_t)i * a->ccount + c] = (int16_t)v;
                }
            return o;
        }
        case 21: {   // VertexBuffer
            M3VertexBuffer* v = new M3VertexBuffer(); jref o(v); object3d(r, v);
            uint8_t c[4]; for (auto& x : c) x = r.u8();
            v->defColor = (uint32_t)c[3] << 24 | (uint32_t)c[0] << 16 | (uint32_t)c[1] << 8 | c[2];
            v->pos = ref(r.u32()); for (float& b : v->pbias) b = r.f32(); v->pscale = r.f32();
            r.u32();   // normals (no lighting here)
            v->colors = ref(r.u32());
            uint32_t n = r.u32();
            for (uint32_t i = 0; i < n && r.ok; i++) {
                jref a = ref(r.u32()); float b[3]; for (float& x : b) x = r.f32(); float s = r.f32();
                if (i == 0) { v->tc0 = a; memcpy(v->tbias, b, sizeof b); v->tscale = s; }
            }
            return o;
        }
        default: return jref();   // header, animation, lights, sprites, fog...: not used
        }
    }
    bool load(const std::vector<uint8_t>& d) {
        static const uint8_t id[12] = {0xAB, 0x4A, 0x53, 0x52, 0x31, 0x38, 0x34, 0xBB, 0x0D, 0x0A, 0x1A, 0x0A};
        if (d.size() < 12 || memcmp(d.data(), id, 12)) return false;
        objs.clear(); objs.push_back(jref());
        size_t p = 12;
        while (p + 13 <= d.size()) {
            Reader h{d.data() + p, d.size() - p};
            int comp = h.u8(); uint32_t total = h.u32(), unc = h.u32();
            if (total < 13 || p + total > d.size()) return false;
            std::vector<uint8_t> body;
            const uint8_t* bp = d.data() + p + 9; size_t bn = total - 13;
            if (comp == 1) {
                body.resize(unc); uint32_t out = unc;
                { int n = stbi_zlib_decode_buffer((char*)body.data(), (int)out, (const char*)bp, (int)bn); if (n < 0) return false; out = n; }
                body.resize(out); bp = body.data(); bn = out;
            }
            Reader r{bp, bn};
            while (r.o + 5 <= r.n) {
                int type = r.u8(); uint32_t len = r.u32();
                if (r.o + len > r.n) return false;
                Reader o{r.p + r.o, len};
                objs.push_back(make(type, o));
                r.o += len;
            }
            p += total;
        }
        return true;
    }
};
std::map<std::string, std::vector<jref>> g_files;   // loaded files: each file's objects (shared by all loads)

// ---------------------------------------------------------------- Graphics3D state
struct G3D : JObject {
    jref target;          // JGraphics
    jref session;         // M3Session while bound
    jref camera;          // M3Camera
    float view[16];       // world to camera
    G3D() { mident(view); }
    JRT_CLASS("javax/microedition/m3g/Graphics3D", JObject)
};
jref g_g3d;

}  // namespace
jref jrt::m3g_newObject(const char* cls) {
    if (!strcmp(cls, "javax/microedition/m3g/Transform")) return jref(new M3Transform());
    if (!strcmp(cls, "javax/microedition/m3g/Camera")) return jref(new M3Camera());
    if (!strcmp(cls, "javax/microedition/m3g/Background")) return jref(new M3Background());
    return jref();
}
namespace {
M3Transform* tf(const jref& r) { return (M3Transform*)nn(r); }

// ---------------------------------------------------------------- software renderer
struct SV { float x, y, z, w, u, v; };   // clip space and texture coordinates (texels)
struct Raster {
    uint16_t* dst; int W, H;
    int cx0, cy0, cx1, cy1;
    float vx, vy, vw, vh;
    std::vector<float>* zb;
    const JImage* tex; bool clampS, clampT; uint16_t col; bool alphaTest; bool cullBack, cullFront, ccw;
    void tri(SV a, SV b, SV c) {
        // clip against the near plane (z >= -w)
        SV in[3] = {a, b, c}, out[4]; int n = 0;
        for (int i = 0; i < 3; i++) {
            const SV& p = in[i]; const SV& q = in[(i + 1) % 3];
            float dp = p.z + p.w, dq = q.z + q.w;
            if (dp >= 0) out[n++] = p;
            if ((dp >= 0) != (dq >= 0)) {
                float t = dp / (dp - dq);
                out[n++] = {p.x + (q.x - p.x) * t, p.y + (q.y - p.y) * t, p.z + (q.z - p.z) * t, p.w + (q.w - p.w) * t,
                            p.u + (q.u - p.u) * t, p.v + (q.v - p.v) * t};
            }
        }
        if (n < 3) return;
        struct P { float x, y, z, iw, uw, vw; } s[4];
        for (int i = 0; i < n; i++) {
            float iw = 1.f / out[i].w;
            s[i].x = vx + (out[i].x * iw + 1) * 0.5f * vw;
            s[i].y = vy + (1 - out[i].y * iw) * 0.5f * vh;
            s[i].z = out[i].z * iw;
            s[i].iw = iw; s[i].uw = out[i].u * iw; s[i].vw = out[i].v * iw;
        }
        // facing: counter-clockwise in window coordinates with y up = clockwise with y down
        float area = (s[1].x - s[0].x) * (s[2].y - s[0].y) - (s[2].x - s[0].x) * (s[1].y - s[0].y);
        bool front = ccw ? area < 0 : area > 0;
        if ((front && cullFront) || (!front && cullBack)) return;
        for (int i = 1; i + 1 < n; i++) fill(s[0], s[i], s[i + 1]);
    }
    template <class P> void fill(const P& a, const P& b, const P& c) {
        float minx = std::min({a.x, b.x, c.x}), maxx = std::max({a.x, b.x, c.x});
        float miny = std::min({a.y, b.y, c.y}), maxy = std::max({a.y, b.y, c.y});
        int x0 = std::max(cx0, (int)floorf(minx)), x1 = std::min(cx1, (int)ceilf(maxx));
        int y0 = std::max(cy0, (int)floorf(miny)), y1 = std::min(cy1, (int)ceilf(maxy));
        float area = (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
        if (area == 0 || x0 >= x1 || y0 >= y1) return;
        float ia = 1.f / area;
        for (int y = y0; y < y1; y++) {
            float py = y + 0.5f;
            for (int x = x0; x < x1; x++) {
                float px = x + 0.5f;
                float w0 = ((b.x - px) * (c.y - py) - (c.x - px) * (b.y - py)) * ia;
                float w1 = ((c.x - px) * (a.y - py) - (a.x - px) * (c.y - py)) * ia;
                float w2 = 1 - w0 - w1;
                if (w0 < 0 || w1 < 0 || w2 < 0) continue;
                float z = w0 * a.z + w1 * b.z + w2 * c.z;
                float& zr = (*zb)[(size_t)y * W + x];
                if (z >= zr || z < -1) continue;
                uint16_t out = col;
                if (tex) {
                    float iw = w0 * a.iw + w1 * b.iw + w2 * c.iw;
                    float u = (w0 * a.uw + w1 * b.uw + w2 * c.uw) / iw, v = (w0 * a.vw + w1 * b.vw + w2 * c.vw) / iw;
                    int tu = (int)floorf(u), tv = (int)floorf(v);
                    if (clampS) tu = std::max(0, std::min(tex->w - 1, tu)); else tu &= tex->w - 1;
                    if (clampT) tv = std::max(0, std::min(tex->h - 1, tv)); else tv &= tex->h - 1;
                    out = tex->px[(size_t)tv * tex->w + tu];
                    if (alphaTest && !(out & 0x8000)) continue;
                }
                zr = z;
                dst[(size_t)y * W + x] = out | 0x8000;
            }
        }
    }
};
}  // namespace

namespace jrt {
void m3gPerspective(M3Camera* c, float fovy, float aspect, float n, float f) {
    c->type = 50;
    for (float& v : c->proj) v = 0;
    float t = 1.f / tanf(fovy * 3.14159265358979f / 360.f);
    c->proj[0] = t / aspect; c->proj[5] = t;
    c->proj[10] = (n + f) / (n - f); c->proj[11] = 2 * n * f / (n - f);
    c->proj[14] = -1;
}

const std::vector<uint16_t>* m3g_colors(M3VertexBuffer* vb) {
    M3VertexArray* a = (M3VertexArray*)vb->colors.get();
    if (!a || a->ccount < 3) return nullptr;
    if ((int)vb->col15.size() != a->n) {
        vb->col15.resize(a->n);
        for (int i = 0; i < a->n; i++) {
            const int16_t* q = &a->d[(size_t)i * a->ccount];
            int R = q[0] & 0xff, G = q[1] & 0xff, B = q[2] & 0xff;
            if (a->csize == 2) { R = std::max(0, std::min(255, (int)q[0])); G = std::max(0, std::min(255, (int)q[1])); B = std::max(0, std::min(255, (int)q[2])); }
            vb->col15[i] = (uint16_t)((R >> 3) | ((G >> 3) << 5) | ((B >> 3) << 10));
        }
    }
    return &vb->col15;
}
void m3g_box(M3VertexArray* a) {
    if (a->hasBox) return;
    for (int c = 0; c < 3; c++) { a->bmin[c] = 32767; a->bmax[c] = -32768; }
    for (int i = 0; i < a->n; i++)
        for (int c = 0; c < 3 && c < a->ccount; c++) {
            int16_t v = a->d[(size_t)i * a->ccount + c];
            a->bmin[c] = std::min(a->bmin[c], v); a->bmax[c] = std::max(a->bmax[c], v);
        }
    if (a->n == 0) for (int c = 0; c < 3; c++) a->bmin[c] = a->bmax[c] = 0;
    a->hasBox = true;
}
int m3g_texcoords(M3VertexBuffer* vb, int w, int h) {
    if (!vb->tc0) return 0;
    M3VertexArray* a = (M3VertexArray*)vb->tc0.get();
    if (vb->tcW == w && vb->tcH == h && !vb->tcFix.empty()) return a->n;
    vb->tcW = w; vb->tcH = h;
    vb->tcFix.resize((size_t)a->n * 2);
    for (int i = 0; i < a->n; i++) {
        float s = a->d[(size_t)i * a->ccount] * vb->tscale + vb->tbias[0];
        float t = (a->ccount > 1 ? a->d[(size_t)i * a->ccount + 1] : 0) * vb->tscale + vb->tbias[1];
        float u = s * w * 16, v = t * h * 16;
        vb->tcFix[2 * i] = (int16_t)std::max(-32768.f, std::min(32767.f, u));
        vb->tcFix[2 * i + 1] = (int16_t)std::max(-32768.f, std::min(32767.f, v));
    }
    return a->n;
}

void m3g_soft(const M3Session* s, uint16_t* dst, int W, int H) {
    static std::vector<float> zb;
    zb.assign((size_t)W * H, 1.f);
    Raster R; R.dst = dst; R.W = W; R.H = H; R.zb = &zb;
    R.cx0 = std::max(0, s->cx0); R.cy0 = std::max(0, s->cy0); R.cx1 = std::min(W, s->cx1); R.cy1 = std::min(H, s->cy1);
    R.vx = (float)s->vx; R.vy = (float)s->vy; R.vw = (float)s->vw; R.vh = (float)s->vh;
    for (const M3Draw& d : s->draws) {
        M3Mesh* m = (M3Mesh*)d.mesh.get();
        M3VertexBuffer* vb = (M3VertexBuffer*)m->vb.get();
        if (!vb || !vb->pos) continue;
        M3VertexArray* pa = (M3VertexArray*)vb->pos.get();
        float pm[16]; mmul(s->proj, d.mv, pm);
        // clip-space positions
        static std::vector<SV> cv; cv.resize(pa->n);
        for (int i = 0; i < pa->n; i++) {
            const int16_t* q = &pa->d[(size_t)i * pa->ccount];
            float x = q[0] * vb->pscale + vb->pbias[0], y = q[1] * vb->pscale + vb->pbias[1], z = q[2] * vb->pscale + vb->pbias[2];
            cv[i] = {pm[0] * x + pm[1] * y + pm[2] * z + pm[3], pm[4] * x + pm[5] * y + pm[6] * z + pm[7],
                     pm[8] * x + pm[9] * y + pm[10] * z + pm[11], pm[12] * x + pm[13] * y + pm[14] * z + pm[15], 0, 0};
        }
        for (size_t k = 0; k < m->strips.size(); k++) {
            M3Strips* st = (M3Strips*)m->strips[k].get();
            M3Appearance* ap = (M3Appearance*)m->apps[k].get();
            if (!st || !ap) continue;
            M3Compositing* cm = (M3Compositing*)ap->comp.get();
            M3PolygonMode* pmode = (M3PolygonMode*)ap->poly.get();
            M3Texture* tx = ap->tex.empty() ? nullptr : (M3Texture*)ap->tex[0].get();
            M3Image* im = tx ? (M3Image*)tx->image.get() : nullptr;
            R.tex = im ? (JImage*)im->img.get() : nullptr;
            R.clampS = tx && tx->wrapS == 240; R.clampT = tx && tx->wrapT == 240;
            uint32_t dc = vb->defColor;
            R.col = 0x8000 | ((dc >> 19) & 0x1f) | (((dc >> 11) & 0x1f) << 5) | (((dc >> 3) & 0x1f) << 10);
            R.alphaTest = cm && cm->blending == 64;
            int cull = pmode ? pmode->culling : 160;
            R.cullBack = cull == 160; R.cullFront = cull == 161; R.ccw = !pmode || pmode->winding == 168;
            const std::vector<uint16_t>* vcol = R.tex ? nullptr : m3g_colors(vb);
            if (R.tex) {
                m3g_texcoords(vb, R.tex->w, R.tex->h);
                for (int i = 0; i < pa->n && 2 * i + 1 < (int)vb->tcFix.size(); i++) { cv[i].u = vb->tcFix[2 * i] / 16.f; cv[i].v = vb->tcFix[2 * i + 1] / 16.f; }
            }
            size_t o = 0;
            for (int len : st->lens) {
                for (int j = 0; j + 2 < len; j++) {
                    int i0 = st->idx[o + j], i1 = st->idx[o + j + 1], i2 = st->idx[o + j + 2];
                    if (i0 >= pa->n || i1 >= pa->n || i2 >= pa->n) continue;
                    if (vcol && i0 < (int)vcol->size() && i1 < (int)vcol->size() && i2 < (int)vcol->size()) {
                        int r = 0, g = 0, b = 0;
                        for (int vi : {i0, i1, i2}) { uint16_t c = (*vcol)[vi]; r += c & 31; g += (c >> 5) & 31; b += (c >> 10) & 31; }
                        R.col = 0x8000 | (uint16_t)((r / 3) | ((g / 3) << 5) | ((b / 3) << 10));
                    }
                    if (j & 1) R.tri(cv[i1], cv[i0], cv[i2]); else R.tri(cv[i0], cv[i1], cv[i2]);
                }
                o += len;
            }
        }
    }
}
}  // namespace jrt

// ---------------------------------------------------------------- the API
jref rt_javax_microedition_m3g_Loader_load__Ljava_lang_String___ALjavax_microedition_m3g_Object3D_(const jref& name) {
    std::string n = utf8(name);
    auto it = g_files.find(n);
    if (it == g_files.end()) {
        std::vector<uint8_t> d;
        if (!loadResource(n, d)) throwNew("java/io/IOException", n.c_str());
        Loader L;
        if (!L.load(d)) throwNew("java/io/IOException", "bad m3g file");
        std::vector<jref> all;
        for (jref& o : L.objs) if (o) all.push_back(o);
        for (jref& o : all) if (o->isA("javax/microedition/m3g/World")) ((M3World*)o.get())->all = all;
        it = g_files.emplace(n, all).first;
    }
    // the root objects: worlds (what this game looks for), else everything
    std::vector<jref> roots;
    for (const jref& o : it->second) if (o->isA("javax/microedition/m3g/World")) roots.push_back(o);
    if (roots.empty()) roots = it->second;
    jref a = newArray<jref>((int32_t)roots.size(), "[Ljavax/microedition/m3g/Object3D;");
    for (size_t i = 0; i < roots.size(); i++) adata<jref>(a)[i] = roots[i];
    return a;
}
jref rt_javax_microedition_m3g_World_find__I__Ljavax_microedition_m3g_Object3D_(const jref& self, int32_t uid) {
    M3World* w = SELF(M3World);
    if (w->uid == uid) return self;
    for (const jref& o : w->all) if (((M3Obj*)o.get())->uid == uid) return o;
    return jref();
}
int32_t rt_javax_microedition_m3g_Mesh_getSubmeshCount____I(const jref& self) { return (int32_t)SELF(M3Mesh)->apps.size(); }
jref rt_javax_microedition_m3g_Mesh_getAppearance__I__Ljavax_microedition_m3g_Appearance_(const jref& self, int32_t i) {
    M3Mesh* m = SELF(M3Mesh);
    if (i < 0 || (size_t)i >= m->apps.size()) throwIndex(i);
    return m->apps[i];
}
void rt_javax_microedition_m3g_Appearance_setMaterial__Ljavax_microedition_m3g_Material___V(const jref& self, const jref& m) { SELF(M3Appearance)->material = m; }
jref rt_javax_microedition_m3g_Appearance_getTexture__I__Ljavax_microedition_m3g_Texture2D_(const jref& self, int32_t i) {
    M3Appearance* a = SELF(M3Appearance);
    return i >= 0 && (size_t)i < a->tex.size() ? a->tex[i] : jref();
}
void rt_javax_microedition_m3g_Texture2D_setBlending__I__V(const jref& self, int32_t b) { SELF(M3Texture)->blending = b; }
void rt_javax_microedition_m3g_Texture2D_setWrapping__II__V(const jref& self, int32_t s, int32_t t) { SELF(M3Texture)->wrapS = s; SELF(M3Texture)->wrapT = t; }

void rt_javax_microedition_m3g_Background_init____V(const jref& self) {}
void rt_javax_microedition_m3g_Background_setColorClearEnable__Z__V(const jref& self, int32_t e) { SELF(M3Background)->colorClear = e; }
void rt_javax_microedition_m3g_Background_setDepthClearEnable__Z__V(const jref& self, int32_t e) { SELF(M3Background)->depthClear = e; }

void rt_javax_microedition_m3g_Camera_init____V(const jref& self) {}
void rt_javax_microedition_m3g_Camera_setPerspective__FFFF__V(const jref& self, float fovy, float aspect, float n, float f) {
    m3gPerspective(SELF(M3Camera), fovy, aspect, n, f);
}
int32_t rt_javax_microedition_m3g_Camera_getProjection__Ljavax_microedition_m3g_Transform___I(const jref& self, const jref& t) {
    M3Camera* c = SELF(M3Camera);
    if (t) memcpy(tf(t)->m, c->proj, sizeof c->proj);
    return c->type;
}

void rt_javax_microedition_m3g_Transform_init____V(const jref& self) { SELF(M3Transform)->ident(); }
void rt_javax_microedition_m3g_Transform_setIdentity____V(const jref& self) { SELF(M3Transform)->ident(); }
void rt_javax_microedition_m3g_Transform_set__Ljavax_microedition_m3g_Transform___V(const jref& self, const jref& o) { memcpy(SELF(M3Transform)->m, tf(o)->m, 64); }
void rt_javax_microedition_m3g_Transform_set__AF__V(const jref& self, const jref& a) {
    if (alen(a) < 16) throwIndex(16);
    memcpy(SELF(M3Transform)->m, adata<float>(a), 64);
}
void rt_javax_microedition_m3g_Transform_invert____V(const jref& self) {
    M3Transform* t = SELF(M3Transform);
    if (!minvert(t->m, t->m)) throwNew("java/lang/ArithmeticException", "singular");
}
void rt_javax_microedition_m3g_Transform_postTranslate__FFF__V(const jref& self, float x, float y, float z) {
    float m[16]; mident(m); m[3] = x; m[7] = y; m[11] = z;
    mmul(SELF(M3Transform)->m, m, SELF(M3Transform)->m);
}
void rt_javax_microedition_m3g_Transform_postRotate__FFFF__V(const jref& self, float a, float x, float y, float z) {
    if (a != 0 && x == 0 && y == 0 && z == 0) throwNew("java/lang/IllegalArgumentException");
    mrotate(SELF(M3Transform)->m, a, x, y, z);
}
void rt_javax_microedition_m3g_Transform_transform__AF__V(const jref& self, const jref& a) {
    const float* m = SELF(M3Transform)->m;
    int n = alen(a); float* v = adata<float>(a);
    if (n % 4) throwNew("java/lang/IllegalArgumentException");
    for (int i = 0; i < n; i += 4) {
        float x = v[i], y = v[i + 1], z = v[i + 2], w = v[i + 3];
        for (int r = 0; r < 4; r++) v[i + r] = m[r * 4] * x + m[r * 4 + 1] * y + m[r * 4 + 2] * z + m[r * 4 + 3] * w;
    }
}

jref rt_javax_microedition_m3g_Graphics3D_getInstance____Ljavax_microedition_m3g_Graphics3D_() {
    if (!g_g3d) g_g3d = jref(new G3D());
    return g_g3d;
}
void rt_javax_microedition_m3g_Graphics3D_bindTarget__Ljava_lang_Object_ZI__V(const jref& self, const jref& target, int32_t, int32_t) {
    G3D* g = SELF(G3D);
    if (g->target) throwNew("java/lang/IllegalStateException", "bound");
    if (!target || !target->isA("javax/microedition/lcdui/Graphics")) throwNew("java/lang/IllegalArgumentException");
    JGraphics* jg = (JGraphics*)target.get();
    g->target = target;
    M3Session* s = new M3Session(); g->session = jref(s);
    s->vx = jg->cx; s->vy = jg->cy; s->vw = jg->cw; s->vh = jg->ch;
    s->cx0 = jg->cx; s->cy0 = jg->cy; s->cx1 = jg->cx + jg->cw; s->cy1 = jg->cy + jg->ch;
    mident(s->proj);
}
void rt_javax_microedition_m3g_Graphics3D_clear__Ljavax_microedition_m3g_Background___V(const jref& self, const jref& bg) {
    // colour clearing is off in this game; the depth buffer is the session's own
}
void rt_javax_microedition_m3g_Graphics3D_resetLights____V(const jref& self) {}
void rt_javax_microedition_m3g_Graphics3D_setCamera__Ljavax_microedition_m3g_Camera_Ljavax_microedition_m3g_Transform___V(const jref& self, const jref& cam, const jref& t) {
    G3D* g = SELF(G3D);
    g->camera = cam;
    if (t) { if (!minvert(tf(t)->m, g->view)) mident(g->view); } else mident(g->view);
}
void rt_javax_microedition_m3g_Graphics3D_render__Ljavax_microedition_m3g_Node_Ljavax_microedition_m3g_Transform___V(const jref& self, const jref& node, const jref& t) {
    G3D* g = SELF(G3D);
    if (!g->target || !g->camera) throwNew("java/lang/IllegalStateException");
    M3Session* s = (M3Session*)g->session.get();
    memcpy(s->proj, ((M3Camera*)g->camera.get())->proj, sizeof s->proj);
    // the node's own transformation is ignored (immediate mode); its descendants' are applied
    struct Walk {
        M3Session* s;
        void go(const jref& n, const float* mv) {
            M3Node* nd = (M3Node*)n.get();
            if (!nd || !nd->render) return;
            if (n->isA("javax/microedition/m3g/Mesh")) {
                M3Draw d; d.mesh = n; memcpy(d.mv, mv, 64);
                for (const jref& st : ((M3Mesh*)nd)->strips) if (st) { M3Strips* q = (M3Strips*)st.get(); s->tris += q->tris; s->verts += (int)q->idx.size(); }
                s->draws.push_back(d);
            } else if (n->isA("javax/microedition/m3g/Group")) {
                for (const jref& c : ((M3Group*)nd)->children) {
                    if (!c || !c->isA("javax/microedition/m3g/Node") || c->isA("javax/microedition/m3g/Camera")) continue;
                    float m[16]; mmul(mv, ((M3Node*)c.get())->local, m);
                    go(c, m);
                }
            }
        }
    } w{s};
    float mv[16];
    if (t) mmul(g->view, tf(t)->m, mv); else memcpy(mv, g->view, 64);
    w.go(node, mv);
}
void rt_javax_microedition_m3g_Graphics3D_releaseTarget____V(const jref& self) {
    G3D* g = SELF(G3D);
    if (!g->target) return;
    JGraphics* jg = (JGraphics*)g->target.get();
    M3Session* s = (M3Session*)g->session.get();
    if (!s->draws.empty()) {
#ifdef GAME_GPU
        if (jg->gpu) gpu_m3g(g->session);
        else
#endif
        { m3g_soft(s, jg->dst, jg->w, jg->h); jg->touch(); }
    }
    g->target = jref(); g->session = jref();
}
