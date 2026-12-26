// GAME_GPU: the screen is drawn by the DS's 3D engine as a 2D renderer. Screen Graphics calls become
// a display list of rectangles, image blits (textured quads, images kept in VRAM as textures) and
// convex polygons, sent to the hardware once per frame. On the PC test build the same list is drawn
// in software, to check it against the plain renderer.
#pragma once
#include <stdint.h>
namespace jrt {
struct JImage; struct JGraphics;
#ifdef GAME_GPU
void gpu_rect(int x0, int y0, int x1, int y1, uint16_t col, int alpha8);       // screen box, clipped
void gpu_blit(JImage* im, int sx, int sy, int sw, int sh, int tr, int x, int y, // dest top-left (screen)
              int x0, int y0, int x1, int y1, int alpha8);                       // clipped dest box
bool gpu_poly(JGraphics* g, const int* xs, const int* ys, int n, uint16_t col, int alpha8);  // false: not convex
void gpu_present();
void gpu_set_opaque(JImage* im);   // every pixel of im is opaque: skip the scan for its opaque runs
void gpu_scale(int num, int den);   // later draws scaled by num/den (screen = canvas * num / den); num == den: off
bool gpu_tween();   // GAME_TWEEN: send a frame between the last two ticks if there is time; false: not now
extern uint32_t g_tickStart, g_tickPeriod;   // jrt.cpp: the game's last tick start and tick length (plat ticks)
// Bands (GAME_DUAL_SCREEN): draws in canvas rows [y0, y1) go dy rows down (n triples y0, y1, dy;
// rows in no band are not drawn; n = 0: off). gpu_clear_rows: black over screen rows [y0, y1).
void gpu_bands(const int* b, int n);
void gpu_clear_rows(int y0, int y1);
// gpu_freeze_rows: what screen rows [y0, y1) show now becomes a picture of its own (for a screen
// that keeps its last picture while pictures the game draws into change).
void gpu_freeze_rows(int y0, int y1);
bool gpu_more();   // part of the last frame's list is left for the next present
void gpu_init();
#endif
void gpu_image_freed(JImage* im);
}
