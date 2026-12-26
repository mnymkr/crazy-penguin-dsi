# The "Star Upgrade" window (touch.cpp, "star upgrades"): nothing is chosen in its first second, it is taller, every upgrade
# that is due is offered one after the other, and a saved game from before this offers its upgrades once more.
def upgrades(f):
    s = f.s
    def one(old, new, n=1):
        nonlocal s
        assert s.count(old) == n, (old, s.count(old)); s = s.replace(old, new)
    i = s.index('case 20: goto L1546;'); k = s.index('    L1546:;\n', i) + len('    L1546:;\n')
    s = s[:k] + '    if (cp_upYoung()) return;   // patched: upgrades\n' + s[k:]
    one('    G_DCTuxedo::m_h__I__V(i0);\n', '    G_DCTuxedo::m_h__I__V(i0);\n    if (cp_upNext()) return;   // patched: upgrades\n', 2)
    one('    G_DCTuxedo::m_m____V();\n    L169:;\n', '    G_DCTuxedo::m_m____V();\n    L169:;\n    cp_upLoaded(false);   // patched: upgrades\n')
    one('#include "game.h"\n', '#include "game.h"\nbool cp_upYoung(); bool cp_upNext(); void cp_upOpen(); void cp_upPaint(); void cp_upLoaded(bool); void cp_upWindow(int32_t room, int32_t& y, int32_t& h);   // touch.cpp\n')
    f.s = s
    f.top('m_g____V', '    cp_upOpen();   // patched: upgrades\n')
    f.top('m_h__Ljavax_microedition_lcdui_Graphics___V', '    cp_upPaint();   // patched: upgrades\n')
    f.sub('m_m____V', '    i0 = 39;\n    G_DCTuxedo::f_g__I = (int32_t)i0;\n', '    i0 = 39;\n    G_DCTuxedo::f_g__I = (int32_t)i0;\n    cp_upLoaded(true);   // patched: upgrades\n')
    f.sub('m_g____V', '    a0 = G_DCTuxedo::f_b__Ll_;\n    i1 = 5;\n    i2 = li3;\n', '    cp_upWindow(li2, li3, li1);   // patched: upgrades\n    a0 = G_DCTuxedo::f_b__Ll_;\n    i1 = 5;\n    i2 = li3;\n')
