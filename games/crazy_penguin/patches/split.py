# Sideways, the missions: the catapult part on the left page, the attack on the right one (two_screens.h, touch.cpp). Run by
# sideways.py, which gives its classes.
from two_screens import GP
S = lambda t: '#ifdef GAME_SIDEWAYS\n' + t + '#endif\n'
IMG = '    a1 = G_m::f_b__Ljavax_microedition_lcdui_Image_;\n    i2 = 0;\n    i3 = 0;\n    i4 = 20;\n    rt_javax_microedition_lcdui_Graphics_drawImage__Ljavax_microedition_lcdui_Image_III__V(a0, a1, i2, i3, i4);\n'

def main(f):
    # the loading screen: on the page that is played next
    P = 'm_a' + GP + '___V'; T = '    rt_javax_microedition_lcdui_Graphics_translate__II__V(la1, %scp_loadPage(), 0);   // patched\n'
    old = '    i0 = G_DCTuxedo::f_y__I;\n    i1 = 3;\n    if (i0 != i1) goto '; f.sub(P, old, S(T % '') + old)
    old = '    i0 = 1;\n    G_DCTuxedo::f_l__Z = (int8_t)i0;\n    return;\n'; f.sub(P, old, S(T % '-') + old)
    # messages: not the one the other page shows
    s = 'm_a__Ljava_lang_String___V'
    f.sub('m_b' + GP + '___V', '    la0 = p0;\n', '    la0 = p0;\n' + S('    if (cp_noBanner(cp_banner)) return;   // patched\n'))
    f.top(s, S('    cp_banner = p0;   // patched\n'))
    f.s = f.s.replace('#include "game.h"\n', '#include "game.h"\n' + S('static jref cp_banner;   // patched\n'), 1)

def texts(f):
    c = 'm_a__I__Ljava_lang_String_'; f.sub(c, '    L91:;\n    a0 = la1;\n', '    L91:;\n    a0 = la1;\n' + S('    a0 = cp_text(p0, a0);   // patched\n'))

def catapult(f, RIGHT, LEFT):
    P = 'm_a' + GP + '___V'
    f.sub(P, '    L88:;\n', '    L88:;\n' + S('    cp_idle(la0, false);   // patched\n'))
    # after the last penguin: no curtain, the scene stays as it is
    f.sub(P, '    L176:;\n', '    L176:;\n' + S('    if (cp_part() == 1) return;   // patched\n'))
    f.sub(P, '    L158:;\n', '    L158:;\n' + S('    cp_idle(la0, false);   // patched\n'))
    f.swap('m_a__I__V', '    i1 = 2500;\n', '    i1 = 1500;   // patched: no curtain to wait for\n')

def attack(f, RIGHT):
    P = 'm_a' + GP + '___V'; c = '    G_g::m_c' + GP + '___V(a0);\n'
    a, b = f.span(P); t = f.s[a:b]; assert t.count(c) == 3
    k = t.index(c) + len(c)
    t = t[:k] + S('    cp_idle(la0, false); return;   // patched: no curtain\n') + t[k:].replace(c, c + S('    cp_idle(la0, false);   // patched\n'))
    assert t.count('    a0 = la0;\n' + IMG) == 3
    parts = t.split('    a0 = la0;\n' + IMG)
    n = f.alt('    a0 = la0;\n' + IMG, '    cp_idle(la0, true);   // patched\n')
    t = parts[0] + S('    cp_result(G_m::f_b__Ljavax_microedition_lcdui_Image_);   // patched\n') + n + parts[1] + n + parts[2] + n + parts[3]
    f.s = f.s[:a] + t + f.s[b:]
    # the penguin: 24 pixels into the right page, after a dive in its middle; always drawn where the camera sees it
    f.halfw('m_b__I__V', {0: '216'}, 1); f.halfw('m_d__I__V', {0: '216', 1: RIGHT, 2: '216', 3: RIGHT, 4: RIGHT}, 5)
    B = 'm_b' + GP + '___V'
    f.sub(B, '    L103:;\n', '    L103:;\n' + S('    li3 = (((G_b*)jrt::nn(G_m::f_a__Lb_))->f_g__I >> 16) - G_m::f_q__I; li4 = (((G_b*)jrt::nn(G_m::f_a__Lb_))->f_h__I >> 16) - G_m::f_r__I;   // patched\n'))

def world(f):
    c = 'm_b__III__V'
    f.top(c, S('    cp_camera(p1);   // patched\n'))
    f.swap(c, '    i0 = G_m::f_q__I;\n    i1 = li3;\n    if (i0 <= i1) goto L478;\n', '    goto L478;   // patched\n')
    a, b = f.span(c); t = f.s[a:b]
    k = t.index('    i1 = G_DCTuxedo::f_c__I == 1004 ? -192 : 0;'); t = t[:k] + '    cp_cameraEnd(); goto L422;\n' + t[k:]
    f.s = f.s[:a] + t + f.s[b:]
    d = 'm_b' + GP + '_Z__V'
    f.sub(d, '    li2 = i0;\n    i0 = li7;\n', '    li2 = i0;\n' + S('    li2 = cp_backdrop(li2);   // patched\n') + '    i0 = li7;\n')
    for v in ('li14', 'li16'):              # the first copy starts at the left edge or before it
        l = {'li14': '    L269:;\n', 'li16': '    L367:;\n'}[v]
        f.sub(d, l, S('    if (cp_part()) while (%s > 0) %s -= li12;   // patched\n' % (v, v)) + l)
    t = 'm_b' + GP + '_IIIII__V'
    f.sub(t, '    i0 = li1;\n    li11 = i0;\n    a0 = G_m::f_a__Ljavax', S('    cp_columns(li7, li9, li1, G_m::f_B__I);   // patched\n') + '    i0 = li1;\n    li11 = i0;\n    a0 = G_m::f_a__Ljavax')
    # a bonus mission's camera may see past the map's edge: its edge tiles again
    a, b = f.span(t); f.s = f.s[:a] + f.s[a:b].replace('G_DCTuxedo::f_f__Z ? li6 -', '(G_DCTuxedo::f_f__Z || cp_part() == 3) ? li6 -') + f.s[b:]
    # where the attack starts from: any place with the right page on the map
    L = 'm_a__Ljava_io_DataInputStream_IZI__V'
    f.rx(L, r'    i0 = G_g::f_c__I;\n    if \(i0 >= 0\) goto (L\d+);\n    i0 = 0;\n', lambda m: '    i0 = G_g::f_c__I;\n    if (i0 >= -192) goto %s;\n    i0 = -192;   // patched: sideways\n' % m[1], 1)
