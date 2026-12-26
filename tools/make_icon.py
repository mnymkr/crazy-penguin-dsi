# DS banner icon (32x32, 16 colours, index 0 = transparent) from the game's own icon.   usage: make_icon.py <png> <bmp> [fixed]
# "fixed": the hand-picked Tower Bloxx colours below (one set per building) instead of the search.
# The 15 colours are searched in a perceptual colour space (OKLab, k-means from several starts), so small bright areas keep
# their own hue; median cut averaged them into brown/teal.
import sys, random
from PIL import Image

def lin(v): v /= 255; return v / 12.92 if v <= .04045 else ((v + .055) / 1.055) ** 2.4
LIN = [lin(v) for v in range(256)]
def lab(c):
    r, g, b = (LIN[v] for v in c)
    l = (.4122214708*r + .5363325363*g + .0514459929*b) ** (1/3)
    m = (.2119034982*r + .6806995451*g + .1073969566*b) ** (1/3)
    s = (.0883024619*r + .2817188376*g + .6299787005*b) ** (1/3)
    K = 1.6                                     # hue errors count more than brightness errors
    return (.2104542553*l + .7936177850*m - .0040720468*s,
            K*(1.9779984951*l - 2.4285922050*m + .4505937099*s), K*(.0259040371*l + .7827717662*m - .8086757660*s))
def d2(a, b): return (a[0]-b[0])**2 + (a[1]-b[1])**2 + (a[2]-b[2])**2
def snap(c): return tuple(round(v * 31 / 255) * 255 // 31 for v in c)      # what the DS can show

def palette(px, n=15, starts=12):
    cnt = {}
    for p in px: cnt[p] = cnt.get(p, 0) + 1
    cols = sorted(cnt); L = [lab(c) for c in cols]; W = [cnt[c] ** .7 for c in cols]
    if len(cols) <= n: return cols
    best = None
    for s in range(starts):
        R = random.Random(s); C = [L[R.randrange(len(L))]]
        while len(C) < n:                       # k-means++ start
            D = [w * min(d2(a, c) for c in C) for a, w in zip(L, W)]
            C.append(L[R.choices(range(len(L)), D)[0]])
        for _ in range(25):
            A = [min(range(n), key=lambda k: d2(a, C[k])) for a in L]
            N = []
            for k in range(n):
                m = [i for i, x in enumerate(A) if x == k]; t = sum(W[i] for i in m)
                N.append(tuple(sum(L[i][j] * W[i] for i in m) / t for j in range(3)) if m else C[k])
            if N == C: break
            C = N
        # the real colour nearest to each centre: never an averaged, greyer one
        P = [cols[min(range(len(L)), key=lambda i: d2(L[i], c))] for c in C]; Q = [lab(p) for p in P]
        e = sum(w * min(d2(a, q) for q in Q) for a, w in zip(L, W))
        if best is None or e < best[0]: best = (e, P)
    return best[1]

FIXED = [(255,255,255),(150,150,150),(74,74,74),(30,30,40),(24,40,82),(24,148,156),(181,239,49),(140,214,33),(107,189,239),
         (33,115,198),(231,41,41),(123,16,24),(33,156,33),(255,231,16),(140,107,0)]

def main(src, dst, fixed=False):
    a = Image.open(src).convert('RGBA'); a = a.crop(a.getchannel('A').getbbox())
    w, h = a.size; k = 32 / max(w, h); w, h = round(w * k), round(h * k)
    a = a.convert('RGBa').resize((w, h), Image.BOX if fixed else Image.LANCZOS).convert('RGBA')
    c = Image.new('RGBA', (32, 32)); c.paste(a, ((32 - w) // 2, (32 - h) // 2))
    px = [c.getpixel((i % 32, i // 32)) for i in range(1024)]
    q = [snap(p[:3]) if p[3] >= 128 else None for p in px]
    P = [snap(p) for p in FIXED] if fixed else palette([p for p in q if p]); Q = [lab(p) for p in P]
    o = Image.new('P', (32, 32))
    o.putdata([1 + min(range(len(Q)), key=lambda k: d2(lab(p), Q[k])) if p else 0 for p in q])
    o.putpalette(([255, 0, 255] + [v for p in P for v in p] + [0] * 45)[:48]); o.save(dst, bits=4)

if __name__ == '__main__': main(sys.argv[1], sys.argv[2], len(sys.argv) > 3)
