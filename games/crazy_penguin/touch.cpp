// Touch controls for Crazy Penguin Catapult (the game itself has keys only). The game is shown on the
// touch screen at 256x192, so touch pixels are canvas pixels. A tap is turned into the phone keys that
// the game already understands:
//   - the left / right soft key labels (bottom corners): the soft keys
//   - a menu item: moves the selection there and selects it (the list widget, G_l, records where it
//     drew each item: patches/apply.py step 1); a drag up or down scrolls the menu; while a menu is
//     up, a tap beside its items does nothing
//   - the world map: walk to the neighbouring place nearest the tap, or start the mission when the
//     penguin is tapped
//   - a page of text longer than its window: follows the finger
//   - the strategy game: a tap on one of your territories picks it, one on a territory beside it with an arrow attacks;
//     a drag moves the board
//   - anywhere else: 5 (fire the catapult, skip, go on), held while the screen is held
#include "game.h"
#include "game_config.h"
#include "two_screens.h"
#ifndef ARM9
#include <cstdio>
#include <cstdlib>
#define TLOG(...) fprintf(stderr, __VA_ARGS__)
#else
#define TLOG(...) ((void)0)
#endif

// the game's names: a list's kind (0 menu, 1 text), scroll position, text height, window height; the strategy game's state (0:
// waits for the player), its territories, cursor, directions it can attack in, "selected", camera, message shown
#define L_KIND f_J__I
#define L_POS f_k__I
#define L_ALL f_m__I
#define L_SEEN f_W__I
#define S_STATE G_m::f_aa__I
#define S_NODES G_m::f_a__AAI
#define S_CUR G_m::f_ar__I
#define S_DIRS G_m::f_as__I
#define S_SEL G_m::f_f__Z
#define S_X G_m::f_q__I
#define S_Y G_m::f_r__I
#define S_CAM G_m::f_Y__I
#define S_MSG G_m::f_aC__I
#define S_MOVE G_m::m_k__I__V
#define S_HIDE_MSG G_DCTuxedo::m_f____V
#define S_FRAME(n) ((G_b*)jrt::nn(jrt::aget<jref>(G_m::f_e__ALb_, 19)))->m_b__I__V(n)

namespace jrt { void jrt_touch_key(int code, bool down); }
int32_t rt_javax_microedition_lcdui_Graphics_getTranslateY____I(const jref& self);

#ifdef GAME_SIDEWAYS
#define CP_LOGO_CUT 38
#define CP_LOGO_MOVE 8
#define CP_SOFT_X 192   // the left soft key's label is on the touch screen too
#else
#define CP_SOFT_X 0
#endif
#ifdef GAME_DUAL_SCREEN
// Sideways a screen is 192 pixels wide and the logo 200: its lower line (everything below "Crazy Penguin") moves 8 pixels
// to the left, under the upper one, and it fits without scaling. (On two screens as they are: the logo itself.)
jref cp_narrowLogo(const jref& im) {
#ifdef CP_TALL
    return im;
#else
    static jref from, to;
    if (from.get() == im.get() && to) return to;
    jrt::JImage* s = (jrt::JImage*)im.get();
    jref r = rt_javax_microedition_lcdui_Image_createImage__II__Ljavax_microedition_lcdui_Image_(192, s->h);
    jrt::JImage* d = (jrt::JImage*)r.get();
    d->px.assign(192 * s->h, 0); d->mutable_ = false;
    for (int y = 0; y < s->h; y++)
        for (int x = 0; x < 192; x++) { int q = x + (y >= CP_LOGO_CUT ? CP_LOGO_MOVE : 0); if (q < s->w) d->px[y * 192 + x] = s->px[y * s->w + q]; }
    d->ver++;
    from = im; to = r;
    return r;
#endif
}
#endif

namespace {
struct Item { G_l* list; int item, y0, y1; };
Item g_items[64];
int g_nItems = 0;
bool g_newPaint = true;

int g_held = 0;          // key held down for this touch (0 none)
bool g_listTap = false;  // the touch started on a menu item: act on release unless it became a drag
int g_listItem = -1; G_l* g_list = nullptr;
int g_x0, g_y0, g_dragY;
bool g_drag = false;
G_l* g_text = nullptr; int g_text0;                 // a text page being dragged, and where it was
bool g_board = false; int g_boardX, g_boardY;      // the strategy board touched, and where its view was
int g_queue[4], g_nQueue = 0, g_queueDown = 0;     // keys pressed for the player, each held for one step of the game
void later(int code) { if (g_nQueue < 4) g_queue[g_nQueue++] = code; }

void key(int code) { TLOG("touch key %d\n", code); jrt::jrt_touch_key(code, true); jrt::jrt_touch_key(code, false); }

const Item* itemAt(int x, int y) {
    (void)x;
    const Item* best = nullptr;
    for (int i = 0; i < g_nItems; i++) {
        const Item& it = g_items[i];
        if (y < it.y0 || y >= it.y1) continue;
        best = &it;   // the last one drawn is on top
    }
    return best;
}
int listItems(G_l* l) { int n = 0; for (int i = 0; i < g_nItems; i++) if (g_items[i].list == l) n++; return n; }

// world map (state 13): the penguin and its neighbours on screen; dir 0..3 = keys 4, 6, 2, 8
bool mapTap(int x, int y) {
    if (G_DCTuxedo::f_c__I != 13 || G_DCTuxedo::f_Q__I != -1 || !G_m::f_a__AAI) return false;
    int cx = (G_DCTuxedo::f_F__I >> 16) - 11, cy = (G_DCTuxedo::f_G__I >> 16) - 5;
    int g = G_DCTuxedo::f_g__I;
    jref nodes = G_m::f_a__AAI;
    jref cur = jrt::aget<jref>(nodes, g);
    if (!cur) return false;
#ifdef CP_TALL
    int px = jrt::aget<int32_t>(cur, 0) - cx, py = jrt::aget<int32_t>(cur, 1) - cy;
    if (py < 192 + 8) { x += px - 128; y += py - 288; }   // the penguin is on the upper screen: the middle of the touch screen stands for it
#endif
    auto dist = [&](jref n) { int dx = jrt::aget<int32_t>(n, 0) - cx - x, dy = jrt::aget<int32_t>(n, 1) - cy - y; return dx * dx + dy * dy; };
    int bestD = dist(cur), bestKey = '5';
    TLOG("map: penguin at %d,%d\n", jrt::aget<int32_t>(cur, 0) - cx, jrt::aget<int32_t>(cur, 1) - cy);
    static const int idx[4] = {9, 7, 6, 8}, keys[4] = {'4', '6', '2', '8'};
    for (int d = 0; d < 4; d++) {
        int n = jrt::aget<int32_t>(cur, idx[d]);
        if (n <= 0) continue;
        jref nn = jrt::aget<jref>(nodes, n);
        if (!nn) continue;
        int dd = dist(nn);
        if (dd < bestD) { bestD = dd; bestKey = keys[d]; }
    }
    if (bestKey == '5' && bestD > 28 * 28) return true;   // nowhere near a place: nothing
    key(bestKey);
    return true;
}

// ---- strategy game: territory cells of 40x40 pixels
bool boardUp() { return G_DCTuxedo::f_c__I == 1004 && S_STATE == 0 && S_NODES; }
void boardTap(int x, int y) {
    jref nodes = S_NODES;
    int col = (x + S_X) / 40, row = (y + S_Y) / 40, n = 0, count = jrt::alen(nodes);
    for (int i = 1; i < count && !n; i++) {
        jref a = jrt::aget<jref>(nodes, i);
        if (a && jrt::aget<int32_t>(a, 0) / 40 == col && jrt::aget<int32_t>(a, 1) / 40 == row) n = i;
    }
    TLOG("board tap %d,%d: cell %d,%d territory %d (%d), cursor %d dirs %d selected %d\n", x, y, col, row, n, n ? jrt::aget<int32_t>(jrt::aget<jref>(nodes, n), 2) : 0, S_CUR, S_DIRS, S_SEL);
    if (S_SEL) {
        static const int keys[4] = {'2', '6', '8', '4'};
        jref c = jrt::aget<jref>(nodes, S_CUR);
        if (n) for (int d = 0; d < 4; d++) if ((S_DIRS & 1 << d) && jrt::aget<int32_t>(c, 6 + d) == n) { later(keys[d]); return; }   // attack
        S_SEL = 0; S_FRAME(0);   // put down
        if (n == S_CUR) return;
    }
    if (!n) return;
    if (S_MSG == 1 || S_MSG == 4 || S_MSG == 6) { S_HIDE_MSG(); S_MSG = 0; }   // as when the cursor moves
    if (n != S_CUR) S_MOVE(n);
    if (jrt::aget<int32_t>(jrt::aget<jref>(nodes, n), 2) > 0) later('5');   // yours: pick it
}
}  // namespace

// ---- star upgrades (state 20, patches/upgrades.py). A tap picks an upgrade out and shows what it does, a second tap on it (or
// OK) takes it. Nothing counts in the first second, or until
// the taps pause: the player may still be tapping through the mission's results.
#define UP_SHOWN 10          // a free place among the game's saved "shown once" flags: this save has had its second choice
#define UP_COUNT G_DCTuxedo::f_k__I
#define UP_HAVE G_DCTuxedo::f_l__I
namespace {
int g_upAge = 0, g_upArmed = -1;
bool upDue() { return G_DCTuxedo::m_a____Z() && G_DCTuxedo::m_c____I() <= G_DCTuxedo::f_i__I; }
}
bool cp_upYoung() { return g_upAge < 30; }
void cp_upOpen() { g_upAge = 0; g_upArmed = -1; }
void cp_upPaint() { if (g_upAge < 30) g_upAge++; }
bool cp_upNext() {   // one was taken: is another due?
    TLOG("upgrade %d taken, now %x\n", UP_COUNT, UP_HAVE);
    if (!upDue()) return false;
    G_DCTuxedo::m_g____V(); return true;
}
void cp_upLoaded(bool fresh) {   // a save was read, or a new game starts
    jref shown = G_DCTuxedo::f_a__AZ;
    if (fresh) { g_upAge = 0; }
    else if (!jrt::aget<int8_t>(shown, UP_SHOWN)) { TLOG("upgrades given back: %d, %x\n", UP_COUNT, UP_HAVE); UP_COUNT = 0; UP_HAVE = 0; }
    jrt::aput<int8_t>(shown, UP_SHOWN, 1);
#ifdef CP_UPTEST   // test builds: a new game starts with one mission done and 22 stars
    if (fresh) { G_DCTuxedo::f_i__I = 22; G_DCTuxedo::f_g__I = 1; jrt::aput<int8_t>(G_DCTuxedo::f_b__AB, 1, 4); }
#endif
}
int cp_listTrim = 0;         // rows less for the next list's title
void cp_upWindow(int32_t room, int32_t& y, int32_t& h) {   // room: rows above the message bar
    cp_listTrim = 20;   // the strip kept free for a title, which is at the head of the screen
#ifdef CP_TALL
    y = 194; h = room - 195;
#else
    y = 24; h = room - 24;
#endif
}

// G_l::m_a(Graphics, item, x, y, ?, h, ?) draws one menu item (patches/apply.py step 1)
void cp_list_item(G_l* l, const jref& g, int item, int y, int h) {
    if (g_newPaint) { g_nItems = 0; g_newPaint = false; }
    if (g_nItems >= 64 || h <= 0) return;
    int ty = rt_javax_microedition_lcdui_Graphics_getTranslateY____I(g);
    int cy = rt_javax_microedition_lcdui_Graphics_getClipY____I(g), ch = rt_javax_microedition_lcdui_Graphics_getClipHeight____I(g);
    int y0 = y, y1 = y + h;
    if (y0 < cy) y0 = cy;
    if (y1 > cy + ch) y1 = cy + ch;
    if (y1 - y0 < 4) return;   // hidden (scrolled out)
    g_items[g_nItems++] = {l, item, y0 + ty, y1 + ty};
}
// G_f::paint: a new picture starts
void cp_paint_begin() {
    g_newPaint = true;
    if (g_queueDown) { int k = g_queueDown; g_queueDown = 0; jrt::jrt_touch_key(k, false); }
    else if (g_nQueue) { g_queueDown = g_queue[0]; for (int i = 1; i < g_nQueue; i++) g_queue[i - 1] = g_queue[i]; g_nQueue--; TLOG("key %d\n", g_queueDown); jrt::jrt_touch_key(g_queueDown, true); }
}
// a picture without any menu item clears the old ones (called when the picture is shown)
void cp_paint_end() { if (g_newPaint) g_nItems = 0; }

void game_touch(int phase, int x, int y) {
    if (phase == 0) {
        TLOG("touch down %d,%d state %d items %d\n", x, y, G_DCTuxedo::f_c__I, g_nItems);
        g_x0 = x; g_y0 = y; g_dragY = y; g_drag = false; g_listTap = false; g_held = 0; g_text = nullptr; g_board = false;
        if (G_DCTuxedo::f_c__I == 20 && cp_upYoung()) { if (g_upAge > 8) g_upAge = 8; return; }   // still tapping away: wait for a pause
        // soft keys: the bottom corners, when the game shows a label there
        if (y >= GAME_CANVAS_H - 18) {
            if (x >= CP_SOFT_X && x < CP_SOFT_X + 64 && G_f::f_b__I != -1) { g_held = -6; jrt::jrt_touch_key(-6, true); return; }
            if (x >= GAME_CANVAS_W - 64 && G_f::f_d__I != -1) { g_held = -7; jrt::jrt_touch_key(-7, true); return; }
        }
        const Item* it = itemAt(x, y);
        if (it && listItems(it->list) > 1 && it->list->L_KIND == 0 && !it->list->f_f__Z) { g_listTap = true; g_list = it->list; g_listItem = it->item; return; }
        for (int i = 0; i < g_nItems; i++) if (listItems(g_items[i].list) > 1 && g_items[i].list->L_KIND == 0) return;   // a menu is up: only its items and the soft keys
        if (g_nItems && g_items[g_nItems - 1].list->L_KIND == 1 && g_items[g_nItems - 1].list->L_ALL > g_items[g_nItems - 1].list->L_SEEN) {
            g_text = g_items[g_nItems - 1].list; g_text0 = g_text->L_POS; return;
        }
        if (boardUp()) { g_board = true; g_boardX = S_X; g_boardY = S_Y; return; }
        if (mapTap(x, y)) return;
        TLOG("touch hold 5\n"); g_held = '5'; jrt::jrt_touch_key('5', true);
        return;
    }
    if (phase == 1) {
        int dx = x - g_x0, dy = y - g_y0;
        if ((g_text || g_board) && (dx > 7 || dx < -7 || dy > 7 || dy < -7)) g_drag = true;
        if (g_text && g_drag) {
            int p = g_text0 - dy, m = g_text->L_ALL - g_text->L_SEEN;
            g_text->L_POS = p < 0 ? 0 : p > m ? m : p;
        }
        if (g_board && g_drag && boardUp()) { S_CAM = 0; S_X = g_boardX - dx; S_Y = g_boardY - dy; }   // (the game keeps it inside the board)
        if (!g_listTap) return;
        if (g_drag) g_upArmed = -1;
        if (!g_drag && (y - g_y0 > 12 || g_y0 - y > 12)) g_drag = true;
        if (g_drag) {   // drag: the menu moves with the finger, one item per 20 pixels
            while (y - g_dragY >= 20) { key('2'); g_dragY += 20; }
            while (g_dragY - y >= 20) { key('8'); g_dragY -= 20; }
        }
        return;
    }
    // release
    if (g_held) { jrt::jrt_touch_key(g_held, false); g_held = 0; return; }
    if (g_text && !g_drag) later('5');
    if (g_board && !g_drag && boardUp()) boardTap(x, y);
    if (!g_listTap || g_drag) return;
    g_listTap = false;
    G_l* l = g_list;
    int want = g_listItem, guard = 0;
    while (l->f_h__I != want && guard++ < 32) {
        int before = l->f_h__I;
        key(want < before ? '2' : '8');
        if (l->f_h__I == before) break;   // locked item or the list doesn't move: stop
    }
    if (G_DCTuxedo::f_c__I == 20 && g_upArmed != want) { g_upArmed = l->f_h__I; return; }
    if (l->f_h__I == want) key('5');
}

#ifdef GAME_SIDEWAYS
// ---- the missions, sideways: see two_screens.h
#include <algorithm>
#ifndef HINT_FONT
#define HINT_FONT 0
#endif
jref rt_javax_microedition_lcdui_Image_getGraphics____Ljavax_microedition_lcdui_Graphics_(const jref& self);
void rt_javax_microedition_lcdui_Graphics_drawImage__Ljavax_microedition_lcdui_Image_III__V(const jref& self, const jref& im, int32_t x, int32_t y, int32_t anchor);
void rt_javax_microedition_lcdui_Graphics_setColor__I__V(const jref& self, int32_t c);
void rt_javax_microedition_lcdui_Graphics_fillRect__IIII__V(const jref& self, int32_t x, int32_t y, int32_t w, int32_t h);
namespace {
jref g_done;                         // a page of 192x256: the finished attack
constexpr int32_t BLUE = 0x4fc1f0;   // the loading screen's

// columns x0 .. x0 + 191 of a canvas-sized picture, in at most 255 colours (gpu.cpp keeps those at one byte a pixel)
jref cut(const jref& canvas, int x0) {
    jrt::JImage* s = (jrt::JImage*)jrt::nn(canvas);
    jref r = rt_javax_microedition_lcdui_Image_createImage__II__Ljavax_microedition_lcdui_Image_(192, 256);
    jrt::JImage* d = (jrt::JImage*)r.get();
    std::vector<uint16_t> n(32768, 0);
    for (int y = 0; y < 256; y++) for (int x = 0; x < 192; x++) { uint16_t c = s->px[y * s->w + x0 + x] | 0x8000; d->px[y * 192 + x] = c; if (n[c & 0x7fff] < 65535) n[c & 0x7fff]++; }
    std::vector<uint16_t> col; for (int c = 0; c < 32768; c++) if (n[c]) col.push_back(c);
    TLOG("page picture: %d colours\n", (int)col.size());
    if (col.size() > 255) {   // the rarest become the nearest of the others
        std::stable_sort(col.begin(), col.end(), [&](uint16_t a, uint16_t b) { return n[a] > n[b]; });
        std::vector<uint16_t> to(32768, 0);
        for (size_t i = 0; i < col.size(); i++) {
            uint16_t c = col[i], b = c; int best = 1 << 30;
            if (i >= 255) for (int j = 0; j < 255; j++) {
                int e = 0; for (int k = 0; k < 15; k += 5) { int q = (c >> k & 31) - (col[j] >> k & 31); e += q * q; }
                if (e < best) { best = e; b = col[j]; }
            }
            to[c] = b;
        }
        for (uint16_t& c : d->px) c = to[c & 0x7fff] | 0x8000;
    }
    d->mutable_ = false; d->ver++;
    return r;
}
int scene() { int c = G_DCTuxedo::f_c__I; return c == 1000 ? G_DCTuxedo::f_y__I : c; }
void put(const jref& g, const jref& im, int x) { if (im) rt_javax_microedition_lcdui_Graphics_drawImage__Ljavax_microedition_lcdui_Image_III__V(g, im, x, 0, 20); }
}  // namespace

int32_t cp_loadPage() {   // left: the catapult, and the story pictures (state 3)
    int s = scene(); return s == 1001 || s == 3 ? 0 : 192;
}
int cp_part() { int s = scene(); return s == 1002 ? 2 : s != 1001 ? 0 : G_DCTuxedo::f_d__Z ? 3 : 1; }

// The page that is not played: the loading screen's colour, and while the player can act what a tap does there.
namespace {
void words(const jref& g, int id, int cx, int cy) {
    static jref lines; static int of = -1;
    jrt::JObject* f = (jrt::JObject*)jrt::nn(jrt::aget<jref>(G_DCTuxedo::f_a__ALc_, HINT_FONT)); jref font = jref(f);
    int key = id * 16 + G_f::f_k__I; if (key != of) { lines = G_l::m_a__Ljava_lang_String_Lc_I__ALjava_lang_String_(G_f::m_a__I__Ljava_lang_String_(id), font, 160); of = key; }
    int n = jrt::alen(lines), h = ((G_c*)f)->m_b____I() + 6;
    for (int i = 0; i < n; i++) ((G_c*)f)->m_a__Ljavax_microedition_lcdui_Graphics_Ljava_lang_String_III__V(g, jrt::aget<jref>(lines, i), cx, cy - n * h / 2 + i * h, 17);
}
}  // namespace
void cp_idle(const jref& g, bool result) {
    int p = cp_part(); if (p != 1 && p != 2) return;
    int x = p == 1 ? 192 : 0;
    if (result) put(g, g_done, 192);
    rt_javax_microedition_lcdui_Graphics_setColor__I__V(g, BLUE); rt_javax_microedition_lcdui_Graphics_fillRect__IIII__V(g, x, 0, 192, 256);
    if (p == 1 ? G_a::f_d__I <= 1 : !result && G_g::f_b__I <= 1) words(g, p == 1 ? 92 : 91, x + 96, 128);
}
bool cp_noBanner(const jref& text) {   // the hint is on the other page already
    int p = cp_part(); if (p != 1 && p != 2) return false;
    jref t = G_f::m_a__I__Ljava_lang_String_(p == 1 ? 92 : 91);
    return t && text && ((jrt::JString*)t.get())->s == ((jrt::JString*)text.get())->s;
}
// The texts speak of the phone's keys: here a tap does it.
jref cp_text(int32_t id, const jref& text) {
    if (!text) return text;
    static const char16_t* const from[7] = {u"se 5 to ", u"Utilise 5 pour ", u" 5 per ", u"Dr\u00fccke 5, um ", u"sa 5 para ", u"sa 5 para ", u"\u03af\u03b5\u03c3\u03b5 \u03c4\u03bf 5 "};
    static const char16_t* const walk[7] = {u"Tap a place to walk there", u"Tape sur un lieu pour y aller", u"Tocca un luogo per andarci", u"Tippe auf einen Ort, um hinzugehen", u"Toca un lugar para ir all\u00ed", u"Toca num lugar para ires at\u00e9 l\u00e1",
        u"\u03a0\u03ac\u03c4\u03b7\u03c3\u03b5 \u03ad\u03bd\u03b1 \u03bc\u03ad\u03c1\u03bf\u03c2 \u03b3\u03b9\u03b1 \u03bd\u03b1 \u03c0\u03b1\u03c2"};
    int l = G_f::f_k__I; if (l < 0 || l > 6) return text;
    if (id == 94) return jrt::jstr(walk[l]);
    std::u16string s = ((jrt::JString*)text.get())->s, f = from[l]; size_t k = 0; bool any = false;
    while ((k = s.find(f, k)) != std::u16string::npos) {
        size_t a = k, n = f.size(); std::u16string to;
        if (l == 0 || l == 4 || l == 5) { if (!a) break; a--; n++; bool up = s[a] == 'U'; to = l == 0 ? (up ? u"Tap to " : u"tap to ") : (up ? u"Toca para " : u"toca para "); }
        else if (l == 1) to = u"Tape pour ";
        else if (l == 2) { size_t w = 0; for (const char16_t* v : {u"Usa", u"Premi"}) { size_t m = std::char_traits<char16_t>::length(v); if (a >= m && !s.compare(a - m, m, v)) w = m; } if (!w) { k += n; continue; } a -= w; n += w; to = u"Tocca per "; }
        else if (l == 3) to = u"Tippe, um ";
        else { if (!a) break; a--; n++; to = std::u16string(1, s[a]) + u"\u03ac\u03c4\u03b7\u03c3\u03b5 "; }
        s.replace(a, n, to); k = a + to.size(); any = true;
    }
    return any ? jrt::jstr(s) : text;
}

void cp_result(const jref& canvas) { g_done = cut(canvas, 192); }

namespace { int rest() { return std::max<int32_t>(0, std::min<int32_t>(G_m::f_al__I + (G_m::f_an__I >> 1) - 96, G_m::f_F__I - 192)); } }   // the catapult in the middle of the left page
void cp_camera(int32_t& x) {   // x: penguin - 288
    if (cp_part() == 3) x = std::min(std::max<int32_t>(rest(), x), x + 192);   // it stays between the middles of the pages
}
void cp_cameraEnd() {
    int p = cp_part(); int32_t& x = G_m::f_q__I;
    int lo = 0, hi = G_m::f_F__I - 384;
    if (G_DCTuxedo::f_c__I == 1004 || p == 2) lo = -192;
    if (p == 1 || p == 3) {
        if (G_m::f_Y__I == 2 || (G_m::f_Y__I == 3 && !G_a::f_a__Z)) x = rest();
        hi = p == 1 ? G_m::f_F__I - 192 : std::max<int32_t>(hi, rest());
    }
    if (x > hi) x = hi;
    if (x < lo) x = lo;
}
int32_t cp_backdrop(int32_t x) {   // as on the phone: 60 pixels over the whole map, never a gap on the left
    return cp_part() ? -(60 * (G_m::f_q__I + 192) / std::max<int32_t>(G_m::f_F__I - 48, 1)) : x;
}
void cp_columns(int32_t& first, int32_t& last, int32_t& x, int32_t tile) {
    int p = cp_part();
    if (p == 1) last = std::min<int32_t>(last, first + 192 / tile + 2);
    if (p == 2) { int k = 192 / tile; first += k; x += k * tile; }
}
#endif
