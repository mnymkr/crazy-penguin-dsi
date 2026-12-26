# Two screens (GAME_DUAL_SCREEN; CP_TALL: a 256x384 canvas; GAME_SIDEWAYS: 384x256, see sideways.py): run by apply.py after the touch patches. Without the define the
# generated code behaves as before (see two_screens.h, which holds the positions and the layout helpers).
import re
GP = '__Ljavax_microedition_lcdui_Graphics'
SELF = '((%s*)jrt::nn(a0))->'

class File:
    def __init__(self, cls): self.p = 'gen/G_%s.cpp' % cls; self.s = open(self.p).read(); self.done = 'two_screens.h' in self.s
    def span(self, fn):
        m = re.search(r'^[^\s/][^\n;]* G_\w+::%s\([^\n]*\) \{\n' % re.escape(fn), self.s, re.M)
        assert m, fn
        return m.start(), self.s.index('\n}\n', m.end())
    def sub(self, fn, old, new, count=1):
        a, b = self.span(fn); t = self.s[a:b]
        assert t.count(old) == count, (self.p, fn, old, t.count(old))
        self.s = self.s[:a] + t.replace(old, new) + self.s[b:]
    def top(self, fn, code):                       # first thing in the function
        a, b = self.span(fn); k = self.s.index('{\n', a) + 2
        self.s = self.s[:k] + code + self.s[k:]
    def half(self, fn, which, total):              # {n: value}: the n-th "screen height >> k" of the function
        a, b = self.span(fn); n = [-1]
        def r(m):
            n[0] += 1
            return '    %s = %s;   // patched: two screens\n' % (m[1], which[n[0]]) if n[0] in which else m[0]
        t = re.sub(r'    (i\d) = G_DCTuxedo::f_a__I;\n    (i\d) = \d+;\n    \1 = (?:\1 >> \(\2 & 31\)|\(int32_t\)\(\(uint32_t\)\1 << \(\2 & 31\)\)|jrt::idiv\(\1, \2\));\n', r, self.s[a:b])
        assert n[0] + 1 == total, (self.p, fn, n[0] + 1)
        self.s = self.s[:a] + t + self.s[b:]
    def save(self):
        self.s = self.s.replace('#include "game.h"\n', '#include "game.h"\n#include "two_screens.h"\n', 1)
        open(self.p, 'w').write(self.s); print('patched', self.p, 'two screens')

def list_class(cls, F, bg_old, frame_label, dflag):
    """The list widget. F: what CpF tells the helpers; bg_old: the background's setClip arguments."""
    p = 'gen/game.h'; s = open(p).read()
    if 'cp_mode' not in s:
        k = 'struct G_%s : G__Base {\n' % cls; assert s.count(k) == 1
        open(p, 'w').write(s.replace(k, k + '    int8_t cp_mode = 0;   // patched: two screens (two_screens.h)\n'))
    f = File(cls)
    if f.done: return
    f.top('m_b__II__V', '#ifdef GAME_DUAL_SCREEN\n    CpLayout<CpF, G_%s> cp_layout(this, p0, p1);   // patched: two screens\n#endif\n' % cls)
    f.sub('m_a__IIII__V', '    ' + SELF % ('G_' + cls) + 'm_b__II__V(i1, i2);\n', '    cp_notFull = true;   // patched: two screens\n    ' + SELF % ('G_' + cls) + 'm_b__II__V(i1, i2);\n    cp_notFull = false;\n')
    d = 'm_a' + GP + '_II__V'
    f.sub(d, '    li3 = p2;\n', '    li3 = p2;\n#ifdef GAME_DUAL_SCREEN\n    if (cp_mode) li3 = CpF::y(this);   // patched: two screens\n#endif\n')
    q = '    i0 = ((G_%s*)jrt::nn(a0))->f_%s__I;\n    li11 = i0;\n' % (cls, F['titleH'])
    f.sub(d, q, q + '#ifdef CP_TALL\n    if (((G_%s*)jrt::nn(a0))->%s) cp_title<CpF>(this, li9);   // patched: two screens\n#endif\n' % (cls, dflag))
    old = '    a0 = la1;\n    i1 = li12;\n    i2 = li13;\n    i3 = li14;\n    i4 = li15;\n    rt_javax_microedition_lcdui_Graphics_setClip__IIII__V(a0, i1, i2, i3, i4);\n'
    f.sub(d, old, '#ifdef GAME_DUAL_SCREEN\n    if (cp_mode) { li12 = li13 = 0; li14 = GAME_CANVAS_W; li15 = GAME_CANVAS_H; }   // patched: the background fills both screens\n#endif\n' + old)
    f.sub(d, '    %s:;\n' % frame_label, '    %s:;\n#ifdef GAME_DUAL_SCREEN\n    if (cp_mode) cp_logo<CpF>(this, la1);   // patched: two screens\n#endif\n' % frame_label)
    f.save()
    s = open(f.p).read()
    s = s.replace('#include "two_screens.h"\n', '''#include "two_screens.h"
#ifdef GAME_DUAL_SCREEN
struct CpF {   // the list widget's fields (two_screens.h)
    typedef G_%s L;
    static bool titled(L* l) { return l->%s; }
    static jref image(L* l) { return l->f_a__Ljavax_microedition_lcdui_Image_; }
    static int32_t fontH(L* l) { return l->f_%s__I; }
    static int32_t titleH(L* l) { return l->f_%s__I; }
    static int32_t& y(L* l) { return l->f_%s__I; }
    static int32_t& screenH(L* l) { return l->f_%s__I; }
    static int32_t& titleW(L* l) { return l->f_%s__I; }
    static void centre(L* l) { l->f_%s__I |= 2; }
    static int width(const jref& i) { return rt_javax_microedition_lcdui_Image_getWidth____I(i); }
    static int height(const jref& i) { return rt_javax_microedition_lcdui_Image_getHeight____I(i); }
    static void draw(const jref& g, const jref& i, int x, int y) {
        rt_javax_microedition_lcdui_Graphics_setClip__IIII__V(g, 0, 0, CP_LOGO_W, CP_LOGO_H);
        rt_javax_microedition_lcdui_Graphics_drawImage__Ljavax_microedition_lcdui_Image_III__V(g, i, x, y, 20);
    }
};
#endif
''' % (cls, F['titled'], F['fontH'], F['titleH'], F['y'], F['screenH'], F['titleW'], F['centre']), 1)
    open(f.p, 'w').write(s)
