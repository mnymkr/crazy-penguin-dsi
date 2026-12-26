// Two screens (GAME_DUAL_SCREEN: a 256x384 canvas, rows 0-191 top, 192-383 bottom). Used by the generated code
// through patches/two_screens.py:
//   - the game logo stays on the top screen, also over the sub-menus; the menus themselves (full-screen lists of
//     the game's list widget) are laid out as 192-pixel-high screens on the bottom one;
//   - pop-ups open on the bottom screen (CP_DLG_Y, CP_DLG_H);
//   - the world map and the levels fill both; what the camera follows is kept off the gap: the map's penguin, the
//     catapult and the cursor in the middle of the bottom screen (CP_CAM), the flying penguin in the middle of the
//     top one (CP_FLY), with the ground ahead of it below.
#pragma once
#include "game_config.h"
#ifdef CP_MAPLOG
#include "game.h"
#include <cstdio>
#endif
#if defined(GAME_DUAL_SCREEN) && !defined(GAME_SIDEWAYS)
#define CP_TALL 1            // one screen above the other
#endif
// Sideways (GAME_SIDEWAYS: a 384x256 canvas, columns 0-191 left, 192-383 the touch screen on the right): patches/sideways.py.
// The logo and pictures are on the left page; menus, windows, messages and both soft key labels on the right one.
#ifdef CP_TALL
#define CP_LOGO_W 256
#define CP_LOGO_H 192
#define CP_PAGE_Y 192        // the menus' page: its first row and its height
#define CP_PAGE_H 192
#elif defined(GAME_SIDEWAYS)
#define CP_LOGO_W 192
#define CP_LOGO_H 256
#define CP_PAGE_Y 0
#define CP_PAGE_H 256
#endif
#ifdef CP_TALL
#define CP_CAM   288
#define CP_FLY   96
#define CP_CATAPULT 288
#define CP_TOP   96          // centre of the top screen
#define CP_ART   132         // centre of the title picture: its game logo ends at the top screen's foot
#define CP_DLG_Y 204
#define CP_DLG_H 128
#define CP_RES_Y 202         // the results window: room for its title, number, stars and arrow
#define CP_RES_H 144
#else
#define CP_CAM   (G_DCTuxedo::f_a__I >> 1)
#define CP_FLY   (G_DCTuxedo::f_a__I >> 1)
#define CP_CATAPULT 138
#define CP_TOP   (G_DCTuxedo::f_a__I >> 1)
#define CP_ART   (G_DCTuxedo::f_a__I >> 1)
#define CP_DLG_Y (G_DCTuxedo::f_a__I >> 2)
#define CP_DLG_H (G_DCTuxedo::f_a__I >> 1)
#ifdef GAME_SIDEWAYS
#define CP_RES_Y 52
#define CP_RES_H 144
#else
#define CP_RES_Y CP_DLG_Y
#define CP_RES_H CP_DLG_H
#endif
#endif
void rt_javax_microedition_lcdui_Graphics_setClip__IIII__V(const jref& self, int32_t p0, int32_t p1, int32_t p2, int32_t p3);
inline jref cp_logoImg;            // the logo picture (the main menu's title)
inline bool cp_notFull = false;    // the next layout is a window's, not a full screen's

#ifdef GAME_DUAL_SCREEN
// the catapult scenes' camera. y = the catapult (16.16), follow = penguin - CP_CAM; from there on up it follows the penguin
inline int32_t cp_catapult(int32_t y, int32_t follow) {
#ifdef CP_MAPLOG
    { static int n = 0; if (n++ % 50 == 0) fprintf(stderr, "scene map %dx%d (%dx%d tiles) zone %d,%d %dx%d catapult %d,%d ledge %d,%d penguin %d,%d cam %d,%d mode %d\n", G_m::f_F__I, G_m::f_G__I, G_m::f_D__I, G_m::f_E__I, G_m::f_al__I, G_m::f_am__I, G_m::f_an__I, G_m::f_ao__I, G_a::f_e__I >> 16, G_a::f_f__I >> 16, G_a::f_k__I, G_a::f_l__I, G_m::f_a__Lb_ ? ((G_b*)jrt::nn(G_m::f_a__Lb_))->f_g__I >> 16 : 0, G_m::f_a__Lb_ ? ((G_b*)jrt::nn(G_m::f_a__Lb_))->f_h__I >> 16 : 0, G_m::f_q__I, G_m::f_r__I, G_m::f_Y__I); }
#endif
    int32_t rest = (y >> 16) - CP_CATAPULT, up = follow + CP_CAM - CP_FLY;
    return follow == -CP_CAM || rest < up ? rest : up;   // (no penguin left: 0)
}
#endif
#ifdef GAME_DUAL_SCREEN
jref cp_narrowLogo(const jref& im);   // touch.cpp
// Around the list's layout function: T = the list class seen through CpF (field names differ per game).
// cp_mode: 0 = a window, 1 = full screen (its title on the bottom screen too), 2 = full screen with the logo as title
template <class F, class L> struct CpLayout {
    L* l; bool on = false;
    CpLayout(L* l_, int32_t& w, int32_t& h) : l(l_) {
        l->cp_mode = 0;
#ifdef GAME_SIDEWAYS
        F::titleW(l) = 192;   // titles at the head of the page
#endif
        if (cp_notFull) { cp_notFull = false; return; }
#ifdef CP_TALL
        if (h != 384) return;
#else
        if (h != 256 || w < 300) return;
        w -= 192;
#endif
        on = true;
        if (F::titled(l) && F::image(l)) {
            jref im = F::image(l);
            if (F::width(im) > 120) {
                cp_logoImg = cp_narrowLogo(im); l->cp_mode = 2;
                int q = std::max<int>(F::fontH(l), F::height(im)) + 2;   // the layout's own title height
                F::centre(l);
                h = CP_PAGE_H + q; F::y(l) = 0; F::screenH(l) = h; return;   // drawn from CP_PAGE_Y - q on: the items start at the top of the page
            }
        }
        l->cp_mode = 1; h = CP_PAGE_H; F::y(l) = 0; F::screenH(l) = CP_PAGE_H;
    }
    ~CpLayout() {
        if (!on) return;
        F::screenH(l) = GAME_CANVAS_H;
        F::y(l) = l->cp_mode == 2 ? CP_PAGE_Y - F::titleH(l) : CP_PAGE_Y;
    }
};
// where a full-screen list draws its title
template <class F, class L> void cp_title(L* l, int32_t& y) {
    if (l->cp_mode == 1) y = 192;
    if (l->cp_mode == 2) y = (192 - F::titleH(l)) / 2;
}
// a list with a text title: the logo stays on the top screen (sideways: any titled list, the logo on the left page)
template <class F, class L> void cp_logo(L* l, const jref& g) {
#ifdef CP_TALL
    if (l->cp_mode != 1) return;
#endif
    if (!F::titled(l) || !cp_logoImg) return;
    F::draw(g, cp_logoImg, (CP_LOGO_W - F::width(cp_logoImg)) / 2, (CP_LOGO_H - F::height(cp_logoImg)) / 2);
}
#endif
#ifdef GAME_SIDEWAYS
// a window (the game's x = 5, width - 10) or the message bar (full width): on the right page
inline void cp_window(int32_t& x, int32_t& w) {
    if (w == 384) { x += 192; w = 192; }
    else if (w == 374) { x += 192; w = 182; }
}
#endif
#ifdef GAME_SIDEWAYS
// The strategy board's camera (territories of 40x40 pixels). A new board shows over both screens, the gap between two of its
// columns; after that the view stays as it is (or as the player drags it), moving only as far as needed to show the territory
// at x, y. now: where the camera is or is going. Returns that territory's place on the screen, what the game subtracts.
inline const void* cp_boardOf = nullptr;   // the board the view is for
inline int cp_boardNew = 0;
inline int32_t cp_board(const jref& nodes, int32_t v, int32_t now, bool column) {
    static int32_t home[2];
    if (nodes.get() != cp_boardOf) {
        int32_t right = 0, top = 1 << 20;
        for (int i = 1, n = jrt::alen(nodes); i < n; i++) {
            jref a = jrt::aget<jref>(nodes, i); if (!a) continue;
            right = std::max<int32_t>(right, jrt::aget<int32_t>(a, 0) + 40); top = std::min<int32_t>(top, jrt::aget<int32_t>(a, 1));
        }
        home[0] = right - 352; home[1] = top - 24;
        cp_boardOf = nodes.get(); cp_boardNew = 2;
    }
    if (cp_boardNew > 0) { now = home[column ? 0 : 1]; if (!column) cp_boardNew--; }
    int32_t at = v - now, lo = column ? 0 : 24, hi = column ? 344 : 160;
    return std::min(std::max(at, lo), hi);
}
#endif
#ifdef GAME_SIDEWAYS
// Sideways, the missions (patches/split.py; the code is in touch.cpp): the catapult is played on the left page, the attack on
// the bears on the right one. The page that is not played has the loading screen's colour and says what a tap does. The bonus
// missions are one scene: the catapult stands on the left page and the penguin flies over to the right one.
jref cp_text(int32_t id, const jref& text);        // a text of the game: "Tap to .." instead of "Use 5 to .."
bool cp_noBanner(const jref& text);                // a message that is on the other page already
void rt_javax_microedition_lcdui_Graphics_translate__II__V(const jref& self, int32_t x, int32_t y);
int32_t cp_loadPage();                             // where the loading screen is: the page that is played next (0 or 192)
int cp_part();                                     // 1 catapult, 2 attack, 3 bonus mission, 0 anything else
void cp_idle(const jref& g, bool result);           // the page not played (result: and the finished attack on the other)
void cp_result(const jref& canvas);                // keeps the attack's last picture for that
void cp_camera(int32_t& x);                        // what the camera wants to follow, before
void cp_cameraEnd();                               // and the limits, after the game's own
int32_t cp_backdrop(int32_t x);                    // the scenery's place
void cp_columns(int32_t& first, int32_t& last, int32_t& x, int32_t tile);   // the tile columns on the page played
#endif
