// GAME_M3G: the part of the Mobile 3D Graphics API (JSR-184, javax.microedition.m3g) that Tower Bloxx
// uses: the .m3g file loader, meshes made of triangle strips with textures, a perspective camera and
// immediate-mode rendering (Graphics3D.render(node, transform)) into the screen Graphics.
//
// Between bindTarget and releaseTarget the renders are collected in a "session" (meshes with their
// matrices). With GAME_GPU the session is one command of the display list (gpu.cpp), drawn by the
// DS 3D engine with the hardware's own perspective, its depth range squeezed into a slab between the
// 2D commands before and after it. Otherwise (and on the PC test build) it is drawn in software.
#pragma once
#include <stdint.h>
#include <vector>
#include "midp.h"

namespace jrt {

struct M3Obj : JObject {
    int32_t uid = 0;
    JRT_CLASS("javax/microedition/m3g/Object3D", JObject)
};
struct M3Transformable : M3Obj {
    JRT_CLASS("javax/microedition/m3g/Transformable", M3Obj)
};
struct M3Node : M3Transformable {
    float local[16];   // its own transformation (component and general), row-major
    bool render = true;
    JRT_CLASS("javax/microedition/m3g/Node", M3Transformable)
};
struct M3Transform : JObject {
    float m[16];   // row-major, column vectors
    M3Transform() { ident(); }
    void ident() { for (int i = 0; i < 16; i++) m[i] = (i % 5) == 0 ? 1.f : 0.f; }
    JRT_CLASS("javax/microedition/m3g/Transform", JObject)
};
struct M3Image : M3Obj {
    int w = 0, h = 0;
    jref img;   // JImage, ARGB1555 pixels, top row first
    JRT_CLASS("javax/microedition/m3g/Image2D", M3Obj)
};
struct M3Texture : M3Transformable {
    jref image;   // M3Image
    int blending = 228, wrapS = 241, wrapT = 241;
    JRT_CLASS("javax/microedition/m3g/Texture2D", M3Transformable)
};
struct M3Compositing : M3Obj {
    bool depthTest = true, depthWrite = true, colorWrite = true;
    int blending = 68;   // ALPHA 64, ALPHA_ADD 65, MODULATE 66, MODULATE_X2 67, REPLACE 68
    int alphaThreshold = 0;   // 0..255
    JRT_CLASS("javax/microedition/m3g/CompositingMode", M3Obj)
};
struct M3PolygonMode : M3Obj {
    int culling = 160, winding = 168;   // CULL_BACK 160, CULL_FRONT 161, CULL_NONE 162; WINDING_CCW 168, CW 169
    JRT_CLASS("javax/microedition/m3g/PolygonMode", M3Obj)
};
struct M3Material : M3Obj {
    JRT_CLASS("javax/microedition/m3g/Material", M3Obj)
};
struct M3Appearance : M3Obj {
    int layer = 0;
    jref comp, poly, material;
    std::vector<jref> tex;
    JRT_CLASS("javax/microedition/m3g/Appearance", M3Obj)
};
struct M3VertexArray : M3Obj {
    int csize = 2, ccount = 3, n = 0;
    std::vector<int16_t> d;   // n * ccount values
    bool hasBox = false; int16_t bmin[3], bmax[3];   // raw bounding box (positions), made on first use
    JRT_CLASS("javax/microedition/m3g/VertexArray", M3Obj)
};
struct M3VertexBuffer : M3Obj {
    uint32_t defColor = 0xffffffff;   // ARGB
    jref pos, tc0, colors;
    float pbias[3] = {0, 0, 0}, pscale = 1;
    float tbias[3] = {0, 0, 0}, tscale = 1;
    // texture coordinates in 1/16 texels for one texture size (DS), made on first use
    int tcW = 0, tcH = 0;
    std::vector<int16_t> tcFix;
    std::vector<uint16_t> col15;   // per-vertex colours as DS 15-bit (from colors), made on first use
    JRT_CLASS("javax/microedition/m3g/VertexBuffer", M3Obj)
};
struct M3Strips : M3Obj {
    std::vector<uint16_t> idx;   // all strips' indices in order
    std::vector<int> lens;       // strip lengths
    int tris = 0;
    JRT_CLASS("javax/microedition/m3g/TriangleStripArray", M3Obj)
};
struct M3Mesh : M3Node {
    jref vb;
    std::vector<jref> strips, apps;   // per submesh
    JRT_CLASS("javax/microedition/m3g/Mesh", M3Node)
};
struct M3Group : M3Node {
    std::vector<jref> children;
    JRT_CLASS("javax/microedition/m3g/Group", M3Node)
};
struct M3World : M3Group {
    jref camera, background;
    std::vector<jref> all;   // every object of its file, for find()
    JRT_CLASS("javax/microedition/m3g/World", M3Group)
};
struct M3Camera : M3Node {
    int type = 48;   // GENERIC 48, PARALLEL 49, PERSPECTIVE 50
    float proj[16];
    M3Camera() { for (int i = 0; i < 16; i++) proj[i] = (i % 5) == 0 ? 1.f : 0.f; }
    JRT_CLASS("javax/microedition/m3g/Camera", M3Node)
};
struct M3Background : M3Obj {
    bool colorClear = true, depthClear = true;
    uint32_t color = 0;
    JRT_CLASS("javax/microedition/m3g/Background", M3Obj)
};

// renders between bindTarget and releaseTarget
struct M3Draw { jref mesh; float mv[16]; };   // mv: model to camera space
struct M3Session : JObject {
    int vx = 0, vy = 0, vw = 0, vh = 0;   // viewport (screen pixels)
    int cx0 = 0, cy0 = 0, cx1 = 0, cy1 = 0;   // clip box (screen pixels)
    float proj[16];
    std::vector<M3Draw> draws;
    int tris = 0;   // triangles in all draws
    int verts = 0;  // their strips' vertices
    JRT_CLASS("m3g/Session", JObject)
};

const std::vector<uint16_t>* m3g_colors(M3VertexBuffer* vb);   // per-vertex colours (15-bit), or null
void m3g_box(M3VertexArray* a);   // fills bmin/bmax
void m3gPerspective(M3Camera* c, float fovy, float aspect, float nearZ, float farZ);
jref m3g_newObject(const char* cls);   // midp2.cpp newObject3: the m3g classes the game makes with `new`
void m3g_soft(const M3Session* s, uint16_t* dst, int w, int h);   // draw a session in software
int m3g_texcoords(M3VertexBuffer* vb, int w, int h);              // fills vb->tcFix for a w x h texture
#ifdef GAME_GPU
void gpu_m3g(const jref& session);   // gpu.cpp: add a session to the display list
#endif
}
