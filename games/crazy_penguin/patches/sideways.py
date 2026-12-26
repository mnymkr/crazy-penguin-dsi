# Sideways (GAME_SIDEWAYS, a 384x256 canvas: the console held like a book, the touch screen on the right). Run by apply.py
# after the two-screen patches. What the game puts in the middle of the screen goes to the middle of a page instead:
# LEFT (x 96): logos, pictures, loading bar, the flying penguin; RIGHT (x 288): what the camera follows, windows, messages.
import re, split
from two_screens import File, GP
LEFT, RIGHT = '96', '288'
class Side(File):
    def __init__(self, cls): super().__init__(cls); self.done = 'GAME_SIDEWAYS' in self.s
    def alt(self, old, new): return '#ifdef GAME_SIDEWAYS\n' + new + '#else\n' + old + '#endif\n'
    def halfw(self, fn, which, total):      # {n: value}: the n-th "screen width >> k, / k or << k" of the function
        a, b = self.span(fn); n = [-1]
        def r(m):
            n[0] += 1
            return self.alt(m[0], '    %s = %s;   // patched: sideways\n' % (m[1], which[n[0]])) if n[0] in which else m[0]
        t = re.sub(r'    (i\d) = G_DCTuxedo::f_b__I;\n    (i\d) = \d+;\n    \1 = (?:\1 >> \(\2 & 31\)|\(int32_t\)\(\(uint32_t\)\1 << \(\2 & 31\)\)|jrt::idiv\(\1, \2\));\n', r, self.s[a:b])
        assert n[0] + 1 == total, (self.p, fn, n[0] + 1)
        self.s = self.s[:a] + t + self.s[b:]
    def swap(self, fn, old, new, count=1): self.sub(fn, old, self.alt(old, new), count)
    def rx(self, fn, pat, rep, count):      # rep: function of the match, gives the sideways code
        a, b = self.span(fn); t, n = re.subn(pat, lambda m: self.alt(m[0], rep(m)), self.s[a:b]); assert n == count, (self.p, fn, pat, n)
        self.s = self.s[:a] + t + self.s[b:]
    def save(self):
        if 'two_screens.h' not in self.s: self.s = self.s.replace('#include "game.h"\n', '#include "game.h"\n#include "two_screens.h"\n', 1)
        open(self.p, 'w').write(self.s); print('patched', self.p, 'sideways')

def lists(cls, title_mark, dflag):
    f = Side(cls)
    if f.done: return
    f.top('m_a__IIII__V', '#ifdef GAME_SIDEWAYS\n    cp_window(p0, p2);   // patched\n#endif\n')
    d = 'm_a' + GP + '_II__V'
    f.sub(d, '    li3 = p2;\n', '    li3 = p2;\n#ifdef GAME_SIDEWAYS\n    if (cp_mode) li2 += 192;   // patched: a full-screen list is on the right page\n#endif\n')
    # its title: beside the list, or (a picture: the logo) not here but on the left page (cp_logo)
    a, b = f.span(d); k = f.s.index(title_mark, a); assert k < b
    f.s = f.s[:k] + '#ifdef GAME_SIDEWAYS\n    if (cp_mode || %s) li8 = 192;\n    if (cp_mode == 2) li9 = -1000;\n#endif\n' % dflag + f.s[k:]
    f.save()

def soft_label(cls, fn):                    # the left soft key's label: on the right page as well
    f = Side(cls)
    if f.done: return
    a, b = f.span(fn)
    t, n = re.subn(r'(    a1 = G_\w+::f_a__Ljava(?:x_microedition_lcdui_Image|_lang_String)_;\n)    i2 = ([234]);\n', lambda m: m[1] + f.alt('    i2 = %s;\n' % m[2], '    i2 = %d;   // patched: sideways\n' % (192 + int(m[2]))), f.s[a:b])
    assert n == 6, n
    f.s = f.s[:a] + t + f.s[b:]; f.save()

def map_left(f, x):                         # the map may scroll 192 pixels (sea) to the left of its edge: the penguin is always on the touch screen
    n = 0; pat = '    i0 = G_DCTuxedo::%s;\n    if (i0 >= 0) goto ' % x
    n = f.s.count(pat); assert n, x
    f.s = re.sub(re.escape(pat) + r'(L\d+);\n    i0 = 0;\n', lambda m: f.alt(m[0], '    i0 = G_DCTuxedo::%s;\n    if (i0 >= -(192 << 16)) goto %s;\n    i0 = -(192 << 16);   // patched: sideways\n' % (x, m[1])), f.s)
    assert f.s.count('-(192 << 16);   //') == n; print('map edges', n)

def tiles(f, col, idx, board, flag, width):
    # columns beyond the map's edges: the map shows sea there (no tile), the strategy board its edge tiles again
    fn = 'm_a' + GP + '_IIIII__V'
    f.rx(fn, r'    i3 = %s;\n(?=    %s::)' % (idx, f.M), lambda m: '    i3 = %s >= 0 && %s < %s ? %s : -1;   // patched: sideways\n' % (col, col, width, idx), 2)
    a, b = f.span(board[0]); t = f.s[a:b]
    l = '    %s = i0;\n' % board[3]; k = t.index(l, t.index('jrt::idiv(')) + len(l)   # the first column: rounded down also left of the edge
    t = t[:k] + '#ifdef GAME_SIDEWAYS\n    if (%s < 0) %s = -((%s - 1 - %s) / %s);   // patched\n#endif\n' % (board[4], board[3], board[5], board[4], board[5]) + t[k:]
    for l in ('    i0 = %s;\n    if (i0 < 0) goto ' % board[1], '    i0 = %s;\n    a1 = %s::f_a__AB;\n' % (board[1], f.M), '    i1 = %s;\n    i0 = jrt::aget<int8_t>(a0, i1);\n' % board[1]):
        assert t.count(l) == 1, l
        r, v = l[4:6], '%s - %s + (%s < 0 ? 0 : %s >= %s ? %s - 1 : %s)' % (board[1], board[2], board[2], board[2], width, width, board[2])
        first, rest = l.split('\n', 1)
        t = t.replace(l, f.alt(first + '\n', '    %s = %s ? %s : %s;   // patched: sideways\n' % (r, flag, v, board[1])) + rest)
    f.s = f.s[:a] + t + f.s[b:]
    # the board may be moved until its left edge is on the touch screen
    f.rx('m_b__III__V', r'    i0 = %s::f_q__I;\n    if \(i0 >= 0\) goto (L\d+);\n    i0 = 0;\n' % f.M, lambda m: '    i1 = G_DCTuxedo::f_c__I == 1004 ? -192 : 0;   // patched: sideways\n    i0 = %s::f_q__I;\n    if (i0 >= i1) goto %s;\n    i0 = i1;\n' % (f.M, m[1]), 1)

def bar(f, fn):                             # the loading bar: x 25 .. width - 25
    f.rx(fn, r'    (i\d) = G_DCTuxedo::f_b__I;\n    i\d = 50;\n    \1 = [^\n]*\n', lambda m: '    %s = 142;   // patched: sideways\n' % m[1], 2)

lists('l', '    L120:;\n', 'f_d__Z')
soft_label('f', 'm_a' + GP + '___V')
f = Side('DCTuxedo')
if not f.done:
    G = 'm_a' + GP + '___V'
    map_left(f, 'f_F__I')
    f.halfw('m_a__II__V', {0: RIGHT}, 1); f.halfw('m_b__II__V', {0: RIGHT, 1: RIGHT + ' << 16'}, 2)
    f.halfw('m_k__I__V', {0: RIGHT}, 1); f.halfw('m_a__I__V', {0: RIGHT}, 1); f.halfw('m_l__I__V', {0: '208', 1: RIGHT}, 2)
    f.halfw(G, {i: LEFT for i in range(12)}, 12); bar(f, G); f.halfw('m_g' + GP + '___V', {0: LEFT}, 1)
    split.main(f)
    f.save()
f = Side('a')
if not f.done:
    f.halfw('m_a__I__Z', {0: RIGHT}, 1); f.halfw('m_a__I__V', {0: RIGHT, 1: RIGHT}, 2); f.halfw('m_a' + GP + '___V', {0: LEFT}, 1); split.catapult(f, RIGHT, LEFT); f.save()
f = Side('g')
if not f.done:
    split.attack(f, RIGHT); f.halfw('m_a____Z', {0: RIGHT}, 1); f.save()
f = Side('m')
if not f.done:
    f.M = 'G_m'; tiles(f, 'li16', 'li7', ('m_b' + GP + '_IIIII__V', 'li6', 'li16', 'li7', 'li4', 'G_m::f_B__I'), 'G_DCTuxedo::f_f__Z', 'G_m::f_D__I')
    f.halfw('m_a__Ljava_io_DataInputStream_IZI__V', {1: RIGHT}, 2)
    f.halfw('m_b' + GP + '_Ll_IZZ__V', {0: '((G_l*)jrt::nn(la1))->f_d__I + (((G_l*)jrt::nn(la1))->f_f__I >> 1)'}, 1)
    f.halfw('m_d' + GP + '___V', {0: RIGHT}, 1); now = 'G_m::f_Y__I == 1 ? G_m::%s : G_m::%s'
    B = 'cp_board(G_m::f_a__AAI, i0, ' + now % ('f_ah__I', 'f_q__I') + ', true)'; f.halfw('m_j__I__V', {0: B}, 1); f.halfw('m_k__I__V', {0: B}, 1)
    for fn in ('m_j__I__V', 'm_k__I__V'):   # (the row, after the two-screen patch)
        f.rx(fn, r'    (i\d) = CP_CAM;[^\n]*\n', lambda m: '    %s = cp_board(G_m::f_a__AAI, i%d, ' % (m[1], int(m[1][1]) - 1) + now % ('f_ai__I', 'f_r__I') + ', false);   // patched: sideways\n', 1)
    split.world(f); f.save()
f = Side('f')
if 'cp_text' not in f.s:
    split.texts(f); f.save()
