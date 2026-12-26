# Crazy Penguin Catapult changes to the generated code (run after tools/j2cpp.py, from the game folder).
# 1. Touch (touch.cpp): the list widget G_l reports where it draws each menu item, so a tap can pick it.
p = 'gen/G_l.cpp'
s = open(p).read()
sig = 'void G_l::m_a__Ljavax_microedition_lcdui_Graphics_IIIIII__V(jref p0, int32_t p1, int32_t p2, int32_t p3, int32_t p4, int32_t p5, int32_t p6) {'
mark = '    cp_list_item(this, p0, p1, p3, p5);   // patched: touch (patches/apply.py step 1)\n'
if mark not in s:
    i = s.index(sig)
    j = s.index('    li7 = p6;\n', i) + len('    li7 = p6;\n')
    s = s[:j] + mark + s[j:]
    s = s.replace('#include "game.h"\n', '#include "game.h"\nvoid cp_list_item(G_l* l, const jref& g, int item, int y, int h);   // touch.cpp\n', 1)
    open(p, 'w').write(s)
print('patched', p)
# 2. Touch: the canvas tells touch.cpp when a picture starts and ends (menu items drawn in it)
p = 'gen/G_f.cpp'
s = open(p).read()
mark = '    cp_paint_begin();   // patched: touch (patches/apply.py step 2)\n'
if mark not in s:
    i = s.index('void G_f::paint(jref p0) {')
    j = s.index('    la1 = p0;\n', i) + len('    la1 = p0;\n')
    s = s[:j] + mark + s[j:]
    k = s.index('    L17:;\n    return;\n}', j)
    s = s[:k] + '    L17:;\n    cp_paint_end();   // patched: touch (patches/apply.py step 2)\n    return;\n}' + s[k + len('    L17:;\n    return;\n}'):]
    s = s.replace('#include "game.h"\n', '#include "game.h"\nvoid cp_paint_begin(); void cp_paint_end();   // touch.cpp\n', 1)
    open(p, 'w').write(s)
print('patched', p)
# 3. Two screens (two_screens.py, two_screens.h): logo on top, menus and pop-ups on the bottom screen, the map and
#    the levels over both.
import sys; sys.path.insert(0, 'patches')
from two_screens import *
list_class('l', dict(titled='f_g__Z', fontH='u', titleH='Q', y='e', screenH='H', titleW='G', centre='X'), None, 'L281', 'f_d__Z')
DLG = {0: 'CP_DLG_Y', 1: 'CP_DLG_H'}
f = File('l')     # the upgrade window: its title is not in it, so the list may start higher (touch.cpp, cp_upWindow)
if 'cp_listTrim' not in f.s:
    f.sub('m_b__II__V', '->G_l::m_b____V();\n', '->G_l::m_b____V();\n    f_Q__I -= cp_listTrim;   // patched: upgrades\n')
    f.sub('m_b__II__V', '->G_l::m_c____V();\n', '->G_l::m_c____V();\n    f_Q__I += cp_listTrim; cp_listTrim = 0;   // patched: upgrades\n')
    f.s = f.s.replace('#include "game.h"\n', '#include "game.h"\nextern int cp_listTrim;   // touch.cpp\n', 1)
    f.save()
f = File('DCTuxedo')
if not f.done:
    f.half('m_a__II__V', {0: 'CP_CAM'}, 1)
    f.half('m_b__II__V', {0: 'CP_CAM', 1: 'CP_CAM << 16'}, 2)
    f.half('m_k__I__V', {0: 'CP_CAM'}, 1)
    f.half('m_a__I__V', {0: 'CP_CAM'}, 1)
    f.half('m_l__I__V', {0: 'CP_CAM'}, 1)
    # pictures in the middle of the screen: loading (0, 1), mission texts (3, 4), title art (5), logos (6-8), story (9-13)
    f.half('m_a' + GP + '___V', {**{i: 'CP_TOP' for i in (0, 1, 3, 4, 6, 7, 8, 9, 10, 11, 12, 13)}, 5: 'CP_ART'}, 14)
    f.half('m_a__Ljava_lang_String_Ljava_lang_String___Ll_', DLG, 2)
    f.half('m_g____V', {0: 'CP_DLG_H'}, 1)
    f.sub('m_g____V', '    L472:;\n    li3 = i0;\n', '    L472:;\n    li3 = i0;\n#ifdef CP_TALL\n    li3 = 192 + (li2 - 192 - li1) / 2;   // patched: on the bottom screen, above the message bar\n#endif\n')
    from upgrades import upgrades; upgrades(f)
    f.save()
f = File('a')
if not f.done:
    f.half('m_a__I__Z', {0: 'CP_CAM'}, 1); f.half('m_a__I__V', {0: 'CP_CAM', 1: 'CP_CAM'}, 2)
    # the level straight from its tiles, as in the bonus scenes: the game's screen-sized buffer picture would take
    # 192 of the 256 KB of texture memory a two-screen build has
    f.sub('m_b' + GP + '___V', '    i0 = G_DCTuxedo::f_d__Z;\n    if (i0 != 0) goto L37;\n', '#ifdef GAME_DUAL_SCREEN\n    goto L37;   // patched: two screens\n#endif\n    i0 = G_DCTuxedo::f_d__Z;\n    if (i0 != 0) goto L37;\n')
    # the catapult always stands in the same place on the bottom screen; the camera only leaves it upwards, after the penguin
    f.sub('m_a__I__Z', '    G_m::m_b__III__V(i0, i1, i2);\n', '#ifdef GAME_DUAL_SCREEN\n    i2 = cp_catapult(G_a::f_f__I, i2);   // patched: two screens\n#endif\n    G_m::m_b__III__V(i0, i1, i2);\n')
    f.sub('m_a__I__V', '    G_m::m_b__III__V(i0, i1, i2);\n', '#ifdef GAME_DUAL_SCREEN\n    i2 = cp_catapult(G_a::f_f__I, i2);   // patched: two screens\n#endif\n    G_m::m_b__III__V(i0, i1, i2);\n', 2)
    f.save()
f = File('g')
if not f.done:
    f.half('m_d__I__V', {1: 'CP_FLY', 3: 'CP_FLY', 4: 'CP_FLY'}, 5); f.half('m_a____Z', {0: 'CP_CAM'}, 1); f.save()
f = File('m')
if not f.done:
    f.half('m_a__Ljava_io_DataInputStream_IZI__V', {1: 'CP_CAM'}, 2)
    # a catapult scene lower than the canvas: the filler rows go above it, so the scene stands on the bottom screen
    f.sub('m_a__IIIIZ__V', '    i1 = (int32_t)(0u - (uint32_t)i1);\n    G_m::m_e__II__V(i0, i1);\n', '#ifdef CP_TALL\n    jrt::aput<int8_t>(G_m::f_a__AB, i0, G_a::f_g__B);   // patched: solid ground\n#else\n    i1 = (int32_t)(0u - (uint32_t)i1);\n    G_m::m_e__II__V(i0, i1);\n#endif\n')
    # and all get solid ground below the catapult, for the message bar
    f.sub('m_a__Ljava_io_DataInputStream_IZI__V', '    L188:;\n', '    L188:;\n#ifdef GAME_DUAL_SCREEN\n    if (li3 == 1) { li17 = 4; G_m::f_E__I += 4; }   // patched: two screens\n#endif\n')
    f.sub('m_a__Ljava_io_DataInputStream_IZI__V', '    li17 = i0;\n    goto L183;\n', '#ifdef CP_TALL\n    li16 = i0;   // patched: two screens\n#else\n    li17 = i0;\n#endif\n    goto L183;\n')
    f.half('m_b' + GP + '_Ll_IZZ__V', {0: 'li5_mid'}, 1)
    f.sub('m_b' + GP + '_Ll_IZZ__V', 'li5_mid', '((G_l*)jrt::nn(la1))->f_e__I + (((G_l*)jrt::nn(la1))->f_g__I >> 1)')   # a window grows from its own middle
    f.half('m_n____V', DLG, 2); f.half('m_j__I__V', {0: 'CP_CAM'}, 1); f.half('m_k__I__V', {0: 'CP_CAM'}, 1)
    f.half('m_d__III__V', {0: 'CP_RES_Y', 1: 'CP_RES_H', 2: 'CP_RES_Y', 3: 'CP_RES_H'}, 4); f.save()
f = File('k')
if not f.done:   # the arrows beside a page of the instructions
    old = '    i3 = G_f::m_a____I();\n    i4 = 2;\n    i3 = jrt::idiv(i3, i4);\n'
    f.sub('m_a' + GP + '___V', old, '    i3 = CP_CAM;   // patched: two screens\n', 2); f.save()
# 4. Sideways (sideways.py): the console held like a book, a 384x256 canvas.
import sideways
