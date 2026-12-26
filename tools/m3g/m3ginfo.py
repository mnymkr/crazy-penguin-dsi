import sys, struct, zlib, collections
d = open(sys.argv[1],'rb').read()
assert d[:12] == b'\xabJSR184\xbb\r\n\x1a\n'
p = 12; objs = []
NAMES = {0:'Header',1:'AnimationController',2:'AnimationTrack',3:'Appearance',4:'Background',5:'Camera',6:'CompositingMode',7:'Fog',8:'PolygonMode',9:'Group',10:'Image2D',11:'TriangleStripArray',12:'Light',13:'Material',14:'Mesh',15:'MorphingMesh',16:'SkinnedMesh',17:'Texture2D',18:'Sprite3D',19:'KeyframeSequence',20:'VertexArray',21:'VertexBuffer',22:'World',255:'ExternalReference'}
while p < len(d):
    comp, total, unc = struct.unpack_from('<BII', d, p)
    body = d[p+9:p+total-4]
    if comp == 1: body = zlib.decompress(body)
    q = 0
    while q < len(body):
        t, ln = struct.unpack_from('<BI', body, q); objs.append((t, body[q+5:q+5+ln])); q += 5 + ln
    p += total
print(len(objs), 'objects')
c = collections.Counter(NAMES.get(t,t) for t,_ in objs); print(c)
for i,(t,b) in enumerate(objs):
    if t in (0,): continue
    uid, = struct.unpack_from('<I', b, 0)
    if uid: print(i+1, NAMES.get(t), 'userID', uid, len(b))

def rd(fmt, b, o): return struct.unpack_from('<'+fmt, b, o)
def obj3d(b):
    # Object3D: userID, animTracks count + refs, userParams count + (id, bytes)
    o = 4
    n, = rd('I', b, o); o += 4 + 4*n
    n, = rd('I', b, o); o += 4
    for _ in range(n):
        pid, ln = rd('II', b, o); o += 8 + ln
    return o
def tr3d(b, o):
    has, = rd('B', b, o); o += 1
    if has:
        o += 12+16+12
    hasg, = rd('B', b, o); o += 1
    if hasg: o += 64
    return o
def node(b, o):
    o = tr3d(b, o)
    en, pick, alpha, scope = rd('BBBI', b, o); o += 7
    hasal, = rd('B', b, o); o += 1
    if hasal: o += 10
    return o
fmtn = {96:'ALPHA',97:'LUMINANCE',98:'LUM_ALPHA',99:'RGB',100:'RGBA'}
for i,(t,b) in enumerate(objs):
    idx = i+1
    if t == 10:
        o = obj3d(b); f, mut, w, h = rd('BBII', b, o); o += 10
        print('Image2D', idx, fmtn.get(f,f), 'mutable', mut, w, 'x', h, end=' ')
        if not mut:
            pn, = rd('I', b, o); o += 4 + pn
            pxn, = rd('I', b, o)
            print('palette', pn, 'pixels', pxn)
        else: print()
    elif t == 6:
        o = obj3d(b); print('CompMode', idx, rd('BBBBBff', b, o))
    elif t == 8:
        o = obj3d(b); print('PolyMode', idx, rd('BBBBBB', b, o))
    elif t == 17:
        o = obj3d(b); img, = rd('I', b, o); o += 4
        print('Texture2D', idx, 'img', img, 'blendcol', b[o:o+3].hex(), 'rest', rd('BBBBB', b, o+3))
    elif t == 3:
        o = obj3d(b); layer, cm, fog, pm, mat = rd('bIIII', b, o); o += 17
        nt, = rd('I', b, o); tex = rd('%dI'%nt, b, o+4)
        print('Appearance', idx, 'layer', layer, 'comp', cm, 'fog', fog, 'poly', pm, 'mat', mat, 'tex', tex)
    elif t == 20:
        o = obj3d(b); cs, cc, enc, vc = rd('BBBH', b, o)
        print('VertexArray', idx, 'compsize', cs, 'comps', cc, 'enc', enc, 'verts', vc)
    elif t == 21:
        o = obj3d(b); col = b[o:o+4].hex(); o += 4
        pos, = rd('I', b, o); o += 4; bias = rd('3f', b, o); o += 12; sc, = rd('f', b, o); o += 4
        nrm, col_arr = rd('II', b, o); o += 8
        ntc, = rd('I', b, o); o += 4
        tcs = []
        for _ in range(ntc):
            ta, = rd('I', b, o); o += 4; tb = rd('3f', b, o); o += 12; ts, = rd('f', b, o); o += 4; tcs.append((ta, tb, ts))
        print('VB', idx, 'defcol', col, 'pos', pos, 'bias', bias, 'scale', sc, 'norm', nrm, 'colors', col_arr, 'tc', tcs)
    elif t == 11:
        o = obj3d(b); enc, = rd('B', b, o); o += 1
        print('TSA', idx, 'enc', enc, 'len', len(b))
    elif t == 14:
        o = obj3d(b); o = node(b, o); vb, ns = rd('II', b, o); o += 8
        subs = [rd('II', b, o+8*k) for k in range(ns)]
        print('Mesh', idx, 'uid', rd('I',b,0)[0], 'vb', vb, 'subs', subs)
    elif t == 22:
        o = obj3d(b); o = node(b, o); nch, = rd('I', b, o); ch = rd('%dI'%nch, b, o+4); o += 4 + 4*nch
        print('World', idx, 'children', ch, 'rest', rd('II', b, o))
    elif t == 5:
        o = obj3d(b); o = node(b, o); print('Camera', idx, 'proj type', b[o])
print('--- node transforms')
for i,(t,b) in enumerate(objs):
    if t in (14,22,5):
        o = obj3d(b); has, = rd('B', b, o)
        s = ''
        if has: s = str(rd('3f3ff3f', b, o+1))
        o2 = o + 1 + (40 if has else 0); hg, = rd('B', b, o2)
        if hg: s += ' G' + str(rd('16f', b, o2+1))
        print(i+1, t, 'comp', has, 'gen', hg, s)
