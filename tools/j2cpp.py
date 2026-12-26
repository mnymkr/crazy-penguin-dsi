#!/usr/bin/env python3
"""j2cpp: translate J2ME (CLDC 1.0/1.1) class files into C++ for the jrt runtime.

Usage: j2cpp.py OUTDIR class1.class [class2.class ...]

Every method becomes a C++ function. Locals and operand-stack slots become typed
C++ variables, branches become gotos, and exception ranges become per-instruction
try/catch blocks. Calls into library classes (java.*, javax.*) become calls to free
functions named rt_<class>_<method>__<descriptor>, declared in rt_api.h (generated)
and implemented by hand in the runtime.
"""
import struct, sys, os, re

# ---------------------------------------------------------------- class file parsing
class CP:
    def __init__(self, entries): self.e = entries
    def utf(self, i): return self.e[i][1]
    def cls(self, i): return self.utf(self.e[i][1])
    def nat(self, i):
        _, n, t = self.e[i]; return self.utf(n), self.utf(t)
    def ref(self, i):
        _, c, nt = self.e[i]; n, t = self.nat(nt); return self.cls(c), n, t

def parse_class(path):
    d = open(path, 'rb').read(); p = 0
    def u1():
        nonlocal p; v = d[p]; p += 1; return v
    def u2():
        nonlocal p; v = struct.unpack('>H', d[p:p+2])[0]; p += 2; return v
    def u4():
        nonlocal p; v = struct.unpack('>I', d[p:p+4])[0]; p += 4; return v
    assert u4() == 0xCAFEBABE
    u2(); u2()
    n = u2(); ent = [None]*n; i = 1
    while i < n:
        t = u1()
        if t == 1:
            l = u2(); s = d[p:p+l]; p += l
            ent[i] = ('utf', s.decode('utf-8', 'replace'))
        elif t == 3: ent[i] = ('int', struct.unpack('>i', d[p:p+4])[0]); p += 4
        elif t == 4: ent[i] = ('float', struct.unpack('>f', d[p:p+4])[0]); p += 4
        elif t == 5: ent[i] = ('long', struct.unpack('>q', d[p:p+8])[0]); p += 8; i += 1
        elif t == 6: ent[i] = ('double', struct.unpack('>d', d[p:p+8])[0]); p += 8; i += 1
        elif t == 7: ent[i] = ('class', u2())
        elif t == 8: ent[i] = ('string', u2())
        elif t in (9, 10, 11): ent[i] = ({9:'field',10:'method',11:'imethod'}[t], u2(), u2())
        elif t == 12: ent[i] = ('nat', u2(), u2())
        else: raise Exception('cp tag %d' % t)
        i += 1
    cp = CP(ent)
    acc = u2(); this = cp.cls(u2()); sup = u2(); sup = cp.cls(sup) if sup else None
    ifaces = [cp.cls(u2()) for _ in range(u2())]
    def attrs():
        nonlocal p
        r = {}
        for _ in range(u2()):
            nm = cp.utf(u2()); l = u4(); r[nm] = d[p:p+l]; p += l
        return r
    fields = []
    for _ in range(u2()):
        fa = u2(); fn = cp.utf(u2()); fd = cp.utf(u2()); at = attrs()
        fields.append(dict(acc=fa, name=fn, desc=fd))
    methods = []
    for _ in range(u2()):
        ma = u2(); mn = cp.utf(u2()); md = cp.utf(u2()); at = attrs()
        m = dict(acc=ma, name=mn, desc=md, code=None)
        if 'Code' in at:
            c = at['Code']
            ms, ml, cl = struct.unpack('>HHI', c[:8])
            code = c[8:8+cl]; q = 8+cl
            ne = struct.unpack('>H', c[q:q+2])[0]; q += 2
            exc = []
            for k in range(ne):
                s, e, h, t = struct.unpack('>HHHH', c[q:q+8]); q += 8
                exc.append((s, e, h, cp.cls(t) if t else None))
            m.update(code=code, max_stack=ms, max_locals=ml, exc=exc)
        methods.append(m)
    return dict(name=this, super=sup, ifaces=ifaces, acc=acc, fields=fields, methods=methods, cp=cp)

# ---------------------------------------------------------------- naming helpers
def mangle_desc(desc):
    s = desc.replace('(', '').replace(')', '__').replace('/', '_').replace(';', '_').replace('[', 'A').replace('$', '_S_')
    return s

def mname(name, desc):
    n = name.replace('<', '').replace('>', '')
    return 'm_%s__%s' % (n, mangle_desc(desc))

def cname(cls):  # C++ identifier for a game class
    return 'G_' + cls.replace('/', '_').replace('$', '_S_')

def rtname(cls, name, desc):
    return 'rt_%s_%s__%s' % (cls.replace('/', '_').replace('$', '_S_'), name.replace('<', '').replace('>', ''), mangle_desc(desc))

def iname(cls, name, desc):
    return 'i_%s_%s__%s' % (cls.replace('/', '_').replace('$', '_S_'), name, mangle_desc(desc))

def fname(name, desc): return 'f_' + name.replace('$', '_S_') + '__' + mangle_desc(desc)

def parse_desc(desc):
    assert desc[0] == '('
    i = 1; args = []
    def one(i):
        j = i
        while desc[j] == '[': j += 1
        if desc[j] == 'L': j = desc.index(';', j)
        return desc[i:j+1], j+1
    while desc[i] != ')':
        t, i = one(i); args.append(t)
    return args, desc[i+1:]

def vtype(t):  # descriptor -> stack type
    if t in ('I', 'Z', 'B', 'C', 'S'): return 'I'
    if t == 'J': return 'J'
    if t == 'D': return 'D'
    if t == 'F': return 'F'
    if t == 'V': return None
    return 'A'

def ctype(t):  # descriptor -> C++ param/return type
    v = vtype(t)
    return {'I': 'int32_t', 'J': 'int64_t', 'F': 'float', 'D': 'double', 'A': 'jref', None: 'void'}[v]

def field_ctype(t):
    return {'I': 'int32_t', 'Z': 'int8_t', 'B': 'int8_t', 'C': 'uint16_t', 'S': 'int16_t', 'J': 'int64_t', 'F': 'float', 'D': 'double'}.get(t, 'jref')

def cstr(s):
    out = []
    for ch in s:
        o = ord(ch)
        if ch == '"': out.append('\\"')
        elif ch == '\\': out.append('\\\\')
        elif 32 <= o < 127 and ch != '?': out.append(ch)
        else: out.append('\\x%04x""' % o if o > 0xff else '\\x%02x""' % o)
    return 'u"' + ''.join(out) + '"'

# Methods the runtime calls on game objects (virtual in runtime base classes).
RUNTIME_VIRTUALS = {
    ('paint', '(Ljavax/microedition/lcdui/Graphics;)V'),
    ('keyPressed', '(I)V'), ('keyReleased', '(I)V'), ('keyRepeated', '(I)V'),
    ('pointerPressed', '(II)V'), ('pointerReleased', '(II)V'), ('pointerDragged', '(II)V'),
    ('showNotify', '()V'), ('hideNotify', '()V'), ('sizeChanged', '(II)V'),
    ('run', '()V'), ('commandAction', '(Ljavax/microedition/lcdui/Command;Ljavax/microedition/lcdui/Displayable;)V'),
    ('startApp', '()V'), ('pauseApp', '()V'), ('destroyApp', '(Z)V'),
    ('nextFrame', '()V'),
    ('playerUpdate', '(Ljavax/microedition/media/Player;Ljava/lang/String;Ljava/lang/Object;)V'),
    ('toString', '()Ljava/lang/String;'), ('equals', '(Ljava/lang/Object;)Z'), ('hashCode', '()I'),
}

# ---------------------------------------------------------------- translator
class Translator:
    def __init__(self, classes):
        self.classes = {c['name']: c for c in classes}
        self.rt_calls = {}   # name -> prototype
        self.rt_classes = set()

    def is_game(self, cls): return cls in self.classes

    def find_method(self, cls, name, desc):
        c = cls
        while c and self.is_game(c):
            for m in self.classes[c]['methods']:
                if m['name'] == name and m['desc'] == desc: return c, m
            c = self.classes[c]['super']
        return None, c  # c = first library superclass

    def find_field(self, cls, name, desc):
        c = cls
        while c and self.is_game(c):
            for f in self.classes[c]['fields']:
                if f['name'] == name and f['desc'] == desc: return c, f
            for ic in self.all_ifaces(c):
                if self.is_game(ic):
                    for f in self.classes[ic]['fields']:
                        if f['name'] == name and f['desc'] == desc: return ic, f
            c = self.classes[c]['super']
        return None, None

    def is_iface(self, cls): return self.is_game(cls) and bool(self.classes[cls]['acc'] & 0x0200)

    def all_ifaces(self, cls):
        out = []
        def add(i):
            if i in out: return
            out.append(i)
            if self.is_game(i):
                for j in self.classes[i]['ifaces']: add(j)
        if self.is_game(cls):
            for i in self.classes[cls]['ifaces']: add(i)
        return out

    def iface_methods(self):
        r = []
        for c, k in sorted(self.classes.items()):
            if k['acc'] & 0x0200:
                for m in k['methods']:
                    if m['name'] != '<clinit>': r.append((c, m['name'], m['desc']))
        return r

    def lib_super(self, cls):
        c = cls
        while c and self.is_game(c): c = self.classes[c]['super']
        return c

    def rt_proto(self, cls, name, desc, static):
        args, ret = parse_desc(desc)
        nm = rtname(cls, name, desc)
        ps = [] if static else ['const jref& self']
        ps += ['%s p%d' % ('const jref&' if vtype(a) == 'A' else ctype(a), i) for i, a in enumerate(args)]
        self.rt_calls[nm] = '%s %s(%s)' % (ctype(ret), nm, ', '.join(ps))
        self.rt_classes.add(cls)
        return nm

    # ---- per method
    def translate_method(self, cls, m):
        code = m['code']; cp = self.classes[cls]['cp']
        static = bool(m['acc'] & 0x0008)
        args, ret = parse_desc(m['desc'])
        # decode instructions
        insns = {}  # pc -> (op, operands, length)
        pc = 0
        while pc < len(code):
            op = code[pc]; start = pc
            if op == 0xaa:  # tableswitch
                q = (pc + 4) & ~3
                dflt, lo, hi = struct.unpack('>iii', code[q:q+12]); q += 12
                offs = [struct.unpack('>i', code[q+4*k:q+4*k+4])[0] for k in range(hi-lo+1)]
                q += 4*(hi-lo+1)
                insns[pc] = (op, (dflt, lo, offs), q-pc); pc = q; continue
            if op == 0xab:  # lookupswitch
                q = (pc + 4) & ~3
                dflt, n = struct.unpack('>ii', code[q:q+8]); q += 8
                pairs = [struct.unpack('>ii', code[q+8*k:q+8*k+8]) for k in range(n)]
                q += 8*n
                insns[pc] = (op, (dflt, pairs), q-pc); pc = q; continue
            if op == 0xc4:  # wide
                op2 = code[pc+1]
                if op2 == 0x84:
                    idx, cst = struct.unpack('>Hh', code[pc+2:pc+6])
                    insns[pc] = (0x84, (idx, cst), 6); pc += 6
                else:
                    idx = struct.unpack('>H', code[pc+2:pc+4])[0]
                    insns[pc] = (op2, (idx,), 4); pc += 4
                continue
            L = OPLEN.get(op)
            if L is None: raise Exception('%s.%s: unknown opcode 0x%02x at %d' % (cls, m['name'], op, pc))
            insns[pc] = (op, code[pc+1:pc+L], L); pc += L
        order = sorted(insns)
        exc = m['exc']
        # type inference
        stack_in = {0: ()}
        work = [0]; targets = set(); handlers = {}
        for (s, e, h, t) in exc: handlers.setdefault(h, None)
        protected = {}
        for p in order:
            hs = [(h, t) for (s, e, h, t) in exc if s <= p < e]
            if hs: protected[p] = hs
        while work:
            p = work.pop()
            st = stack_in[p]
            succ, st_out = self.flow(cls, p, insns[p], st, cp, insns, order)
            for (q, sq) in succ:
                if q in stack_in:
                    if [x for x in stack_in[q]] != [x for x in sq]:
                        raise Exception('%s.%s: stack mismatch at %d: %s vs %s' % (cls, m['name'], q, stack_in[q], sq))
                else:
                    stack_in[q] = tuple(sq); work.append(q)
            for (h, t) in protected.get(p, []):
                if h not in stack_in:
                    stack_in[h] = ('A',); work.append(h)
        # branch targets
        for p in order:
            if p not in stack_in: continue
            for q in self.branch_targets(p, insns[p]): targets.add(q)
        for (s, e, h, t) in exc: targets.add(h)
        # emit
        body = []
        maxs = m['max_stack'] + 2
        for p in order:
            if p not in stack_in: continue
            if p in targets: body.append('L%d:;' % p)
            stmt = self.emit(cls, m, p, insns[p], stack_in[p], cp, insns, order)
            hs = protected.get(p)
            if hs and self.may_throw(insns[p][0]):
                d = len(stack_in[p])
                catch = []
                for (h, t) in hs:
                    if t is None or t in ('java/lang/Throwable', 'java/lang/Exception'):
                        catch.append('goto L%d;' % h); break
                    catch.append('if (jrt::instanceOf(a0, "%s")) goto L%d;' % (t, h))
                else:
                    catch.append('throw;')
                body.append('try { %s } catch (jrt::JavaThrow& _ex) { a0 = _ex.obj; %s }' % (stmt, ' '.join(catch)))
            else:
                body.append(stmt)
        # header
        pars = []
        for i, a in enumerate(args):
            pars.append('%s p%d' % (ctype(a), i))
        decl = []
        nl = m['max_locals'] + 1
        decl.append('int32_t ' + ', '.join('i%d = 0, li%d = 0' % (k, k) for k in range(max(maxs, nl))) + ';')
        decl.append('int64_t ' + ', '.join('j%d = 0, lj%d = 0' % (k, k) for k in range(max(maxs, nl))) + ';')
        decl.append('double ' + ', '.join('d%d = 0, ld%d = 0' % (k, k) for k in range(max(maxs, nl))) + ';')
        decl.append('float ' + ', '.join('f%d = 0, lf%d = 0' % (k, k) for k in range(max(maxs, nl))) + ';')
        decl.append('jref ' + ', '.join('a%d, la%d' % (k, k) for k in range(max(maxs, nl))) + ';')
        decl.append('(void)0;')
        slot = 0
        init = []
        if not static:
            init.append('la0 = jref(this);'); slot = 1
        for i, a in enumerate(args):
            v = vtype(a)
            init.append('l%s%d = p%d;' % ({'I': 'i', 'J': 'j', 'A': 'a', 'D': 'd', 'F': 'f'}[v], slot, i))
            slot += 2 if v in ('J', 'D') else 1
        return pars, ret, decl + init + body

    def may_throw(self, op):
        return op in THROWERS

    def branch_targets(self, p, ins):
        op, o, L = ins
        if op in BRANCH16:
            return [p + struct.unpack('>h', o[:2])[0]]
        if op == 0xc8: return [p + struct.unpack('>i', o[:4])[0]]
        if op == 0xaa:
            dflt, lo, offs = o; return [p + dflt] + [p + x for x in offs]
        if op == 0xab:
            dflt, pairs = o; return [p + dflt] + [p + x for (_, x) in pairs]
        return []

    # stack effect + successors
    def flow(self, cls, p, ins, st, cp, insns, order):
        op, o, L = ins
        st = list(st)
        nxt = p + L
        def u2(): return struct.unpack('>H', o[:2])[0]
        def pop(n=1):
            for _ in range(n): st.pop()
        if op in SIMPLE:
            npop, push = SIMPLE[op]
            pop(npop); st.extend(push)
        elif op in (0x12, 0x13):  # ldc, ldc_w
            idx = o[0] if op == 0x12 else u2()
            t = cp.e[idx][0]
            if t not in ('int', 'float', 'string', 'class'): raise Exception('ldc ' + t)
            st.append({'int': 'I', 'float': 'F', 'string': 'A', 'class': 'A'}[t])
        elif op == 0x14: st.append('D' if cp.e[struct.unpack('>H', o[:2])[0]][0] == 'double' else 'J')
        elif op in (0xb2, 0xb3, 0xb4, 0xb5):
            c, n, t = cp.ref(u2())
            if op == 0xb2: st.append(vtype(t))
            elif op == 0xb3: pop()
            elif op == 0xb4: pop(); st.append(vtype(t))
            else: pop(2)
        elif op in (0xb6, 0xb7, 0xb8, 0xb9):
            c, n, t = cp.ref(u2())
            a, r = parse_desc(t)
            pop(len(a) + (0 if op == 0xb8 else 1))
            if vtype(r): st.append(vtype(r))
        elif op == 0xc5:  # multianewarray
            pop(o[2]); st.append('A')
        elif op in (0x57,):  # pop
            pop()
        elif op == 0x58:  # pop2
            if st[-1] in ('J', 'D'): pop()
            else: pop(2)
        elif op in DUPS:
            st = self.dup_types(op, st)
        elif op in (0xac, 0xad, 0xae, 0xaf, 0xb0, 0xb1, 0xbf):
            return [], st
        else:
            raise Exception('flow: unhandled op 0x%02x' % op)
        succ = []
        tg = self.branch_targets(p, ins)
        if op == 0xa7 or op == 0xc8 or op in (0xaa, 0xab):
            for q in tg: succ.append((q, st))
        else:
            for q in tg: succ.append((q, st))
            succ.append((nxt, st))
        return succ, st

    def dup_shape(self, op, st):
        """Return (k, perm): take top k entries (index 0 = deepest of them), output list of indices."""
        c = ['2' if x in ('J', 'D') else '1' for x in st]
        if op == 0x59: return 1, [0, 0]
        if op == 0x5a: return 2, [1, 0, 1]
        if op == 0x5b:  # dup_x2
            if c[-2] == '2': return 2, [1, 0, 1]
            return 3, [2, 0, 1, 2]
        if op == 0x5c:  # dup2
            if c[-1] == '2': return 1, [0, 0]
            return 2, [0, 1, 0, 1]
        if op == 0x5d:  # dup2_x1
            if c[-1] == '2': return 2, [1, 0, 1]
            return 3, [1, 2, 0, 1, 2]
        if op == 0x5e:  # dup2_x2
            if c[-1] == '2':
                if c[-2] == '2': return 2, [1, 0, 1]
                return 3, [2, 0, 1, 2]
            if c[-3] == '2': return 3, [1, 2, 0, 1, 2]
            return 4, [2, 3, 0, 1, 2, 3]
        if op == 0x5f: return 2, [1, 0]
        raise Exception('dup')

    def dup_types(self, op, st):
        k, perm = self.dup_shape(op, st)
        top = st[-k:]
        return st[:-k] + [top[i] for i in perm]

    # code emission
    def emit(self, cls, m, p, ins, st, cp, insns, order):
        op, o, L = ins
        d = len(st)
        T = {'I': 'i', 'J': 'j', 'A': 'a', 'D': 'd', 'F': 'f'}
        def v(k):  # stack var at depth k (0-based from bottom)
            return '%s%d' % (T[st[k]], k)
        def top(n=0): return v(d - 1 - n)
        def push(t, k=None):
            return '%s%d' % (T[t], d if k is None else k)
        def u2(): return struct.unpack('>H', o[:2])[0]
        def s2(): return struct.unpack('>h', o[:2])[0]
        def tgt(): return p + s2()
        nxt = p + L
        static = bool(m['acc'] & 8)
        # loads / stores
        if 0x1a <= op <= 0x2d:  # xload_n
            base = (op - 0x1a) // 4; n = (op - 0x1a) % 4
            t = 'IJFDA'[base]
            return '%s = l%s%d;' % (push(t), T[t], n)
        if op in (0x15, 0x16, 0x17, 0x18, 0x19):
            t = {0x15: 'I', 0x16: 'J', 0x17: 'F', 0x18: 'D', 0x19: 'A'}[op]
            idx = o[0]
            return '%s = l%s%d;' % (push(t), T[t], idx)
        if 0x3b <= op <= 0x4e:
            base = (op - 0x3b) // 4; n = (op - 0x3b) % 4
            t = 'IJFDA'[base]
            return 'l%s%d = %s;' % (T[t], n, top())
        if op in (0x36, 0x37, 0x38, 0x39, 0x3a):
            t = {0x36: 'I', 0x37: 'J', 0x38: 'F', 0x39: 'D', 0x3a: 'A'}[op]
            idx = o[0]
            return 'l%s%d = %s;' % (T[t], idx, top())
        if op == 0x84:
            if isinstance(o, tuple): idx, c = o
            else: idx = o[0]; c = struct.unpack('b', o[1:2])[0]
            return 'li%d = (int32_t)((uint32_t)li%d + (uint32_t)(%d));' % (idx, idx, c)
        # constants
        if op == 0x01: return '%s = jref();' % push('A')
        if 0x02 <= op <= 0x08: return '%s = %d;' % (push('I'), op - 0x03)
        if op in (0x09, 0x0a): return '%s = %d;' % (push('J'), op - 0x09)
        if op in (0x0e, 0x0f): return '%s = %d.0;' % (push('D'), op - 0x0e)
        DB = {0x63: '+', 0x67: '-', 0x6b: '*', 0x6f: '/'}
        if op in DB: return '%s = %s %s %s;' % (push('D', d - 2), top(1), DB[op], top())
        if op == 0x73: return '%s = __builtin_fmod(%s, %s);' % (push('D', d - 2), top(1), top())
        if op == 0x77: return '%s = -%s;' % (push('D', d - 1), top())
        if op == 0x87: return '%s = (double)%s;' % (push('D', d - 1), top())
        if op == 0x8a: return '%s = (double)%s;' % (push('D', d - 1), top())
        if op == 0x8e: return '%s = jrt_d2i(%s);' % (push('I', d - 1), top())
        if op == 0x8f: return '%s = jrt_d2l(%s);' % (push('J', d - 1), top())
        if op == 0x97: return '%s = jrt_dcmp(%s, %s, -1);' % (push('I', d - 2), top(1), top())
        if op == 0x98: return '%s = jrt_dcmp(%s, %s, 1);' % (push('I', d - 2), top(1), top())
        if 0x0b <= op <= 0x0d: return '%s = %d.0f;' % (push('F'), op - 0x0b)
        FB = {0x62: '+', 0x66: '-', 0x6a: '*', 0x6e: '/'}
        if op in FB: return '%s = %s %s %s;' % (push('F', d - 2), top(1), FB[op], top())
        if op == 0x72: return '%s = __builtin_fmodf(%s, %s);' % (push('F', d - 2), top(1), top())
        if op == 0x76: return '%s = -%s;' % (push('F', d - 1), top())
        if op == 0x86: return '%s = (float)%s;' % (push('F', d - 1), top())
        if op == 0x89: return '%s = (float)%s;' % (push('F', d - 1), top())
        if op == 0x8b: return '%s = jrt_f2i(%s);' % (push('I', d - 1), top())
        if op == 0x8c: return '%s = jrt_d2l((double)%s);' % (push('J', d - 1), top())
        if op == 0x8d: return '%s = (double)%s;' % (push('D', d - 1), top())
        if op == 0x90: return '%s = (float)%s;' % (push('F', d - 1), top())
        if op == 0x95: return '%s = jrt_fcmp(%s, %s, -1);' % (push('I', d - 2), top(1), top())
        if op == 0x96: return '%s = jrt_fcmp(%s, %s, 1);' % (push('I', d - 2), top(1), top())
        if op == 0x10: return '%s = %d;' % (push('I'), struct.unpack('b', o[:1])[0])
        if op == 0x11: return '%s = %d;' % (push('I'), s2())
        if op in (0x12, 0x13, 0x14):
            idx = o[0] if op == 0x12 else u2()
            e = cp.e[idx]
            if e[0] == 'int': return '%s = (int32_t)%dLL;' % (push('I'), e[1])
            if e[0] == 'float': return '%s = jrt_fbits(0x%08xu);' % (push('F'), struct.unpack('>I', struct.pack('>f', e[1]))[0])
            if e[0] == 'double': return '%s = jrt_dbits(0x%016xULL);' % (push('D'), struct.unpack('>Q', struct.pack('>d', e[1]))[0])
            if e[0] == 'long': return '%s = (int64_t)%dLL;' % (push('J'), e[1]) if e[1] != -2**63 else '%s = INT64_MIN;' % push('J')
            if e[0] == 'string':
                return '{ static jref _lit = jrt::literal(%s); %s = _lit; }' % (cstr(cp.utf(e[1])), push('A'))
            if e[0] == 'class':
                return '%s = jrt::classObject("%s");' % (push('A'), cp.cls(idx))
            raise Exception('ldc')
        # arrays
        ARRT = {0x2e: ('I', 'int32_t'), 0x2f: ('J', 'int64_t'), 0x30: ('F', 'float'), 0x31: ('D', 'double'), 0x32: ('A', 'jref'), 0x33: ('I', 'int8_t'), 0x34: ('I', 'uint16_t'), 0x35: ('I', 'int16_t')}
        if op in ARRT:
            t, ct = ARRT[op]
            return '%s = jrt::aget<%s>(%s, %s);' % (push(t, d - 2), ct, top(1), top())
        ASTT = {0x4f: 'int32_t', 0x50: 'int64_t', 0x51: 'float', 0x52: 'double', 0x53: 'jref', 0x54: 'int8_t', 0x55: 'uint16_t', 0x56: 'int16_t'}
        if op in ASTT:
            if op == 0x53:
                return 'jrt::aputref(%s, %s, %s);' % (top(2), top(1), top())
            return 'jrt::aput<%s>(%s, %s, (%s)%s);' % (ASTT[op], top(2), top(1), ASTT[op], top())
        if op == 0xbe: return '%s = jrt::alen(%s);' % (push('I', d - 1), top())
        if op == 0xbc:
            at = {4: 'int8_t', 5: 'uint16_t', 6: 'float', 7: 'double', 8: 'int8_t', 9: 'int16_t', 10: 'int32_t', 11: 'int64_t'}[o[0]]
            sig = {4: '[Z', 5: '[C', 6: '[F', 7: '[D', 8: '[B', 9: '[S', 10: '[I', 11: '[J'}[o[0]]
            return '%s = jrt::newArray<%s>(%s, "%s");' % (push('A', d - 1), at, top(), sig)
        if op == 0xbd:
            c = cp.cls(u2())
            sig = '[' + (c if c.startswith('[') else 'L' + c + ';')
            return '%s = jrt::newArray<jref>(%s, "%s");' % (push('A', d - 1), top(), sig)
        if op == 0xc5:
            c = cp.cls(u2()); n = o[2]
            dims = ', '.join(v(d - n + k) for k in range(n))
            return '{ int32_t _dims[] = {%s}; %s = jrt::multiNewArray("%s", %d, _dims); }' % (dims, push('A', d - n), c, n)
        # stack ops
        if op == 0x57 or op == 0x58: return ';'
        if op in DUPS:
            k, perm = self.dup_shape(op, list(st))
            base = d - k
            srcs = [v(base + i) for i in range(k)]
            tmps = []; out = []
            for i, s in enumerate(srcs):
                tmps.append('auto _t%d = %s;' % (i, s))
            for j, i in enumerate(perm):
                tt = st[base + i]
                out.append('%s%d = _t%d;' % (T[tt], base + j, i))
            return '{ ' + ' '.join(tmps + out) + ' }'
        # arithmetic
        a, b = (top(1), top()) if d >= 2 else (None, None)
        r = push('I', d - 2) if d >= 2 else None
        IB = {0x60: '+', 0x64: '-', 0x68: '*'}
        if op in IB: return '%s = (int32_t)((uint32_t)%s %s (uint32_t)%s);' % (r, a, IB[op], b)
        if op == 0x6c: return '%s = jrt::idiv(%s, %s);' % (r, a, b)
        if op == 0x70: return '%s = jrt::irem(%s, %s);' % (r, a, b)
        if op == 0x7e: return '%s = %s & %s;' % (r, a, b)
        if op == 0x80: return '%s = %s | %s;' % (r, a, b)
        if op == 0x82: return '%s = %s ^ %s;' % (r, a, b)
        if op == 0x78: return '%s = (int32_t)((uint32_t)%s << (%s & 31));' % (r, a, b)
        if op == 0x7a: return '%s = %s >> (%s & 31);' % (r, a, b)
        if op == 0x7c: return '%s = (int32_t)((uint32_t)%s >> (%s & 31));' % (r, a, b)
        if op == 0x74: return '%s = (int32_t)(0u - (uint32_t)%s);' % (push('I', d - 1), top())
        LB = {0x61: '+', 0x65: '-', 0x69: '*'}
        rj = push('J', d - 2) if d >= 2 else None
        if op in LB: return '%s = (int64_t)((uint64_t)%s %s (uint64_t)%s);' % (rj, a, LB[op], b)
        if op == 0x6d: return '%s = jrt::ldiv(%s, %s);' % (rj, a, b)
        if op == 0x71: return '%s = jrt::lrem(%s, %s);' % (rj, a, b)
        if op == 0x7f: return '%s = %s & %s;' % (rj, a, b)
        if op == 0x81: return '%s = %s | %s;' % (rj, a, b)
        if op == 0x83: return '%s = %s ^ %s;' % (rj, a, b)
        if op == 0x79: return '%s = (int64_t)((uint64_t)%s << (%s & 63));' % (rj, a, b)
        if op == 0x7b: return '%s = %s >> (%s & 63);' % (rj, a, b)
        if op == 0x7d: return '%s = (int64_t)((uint64_t)%s >> (%s & 63));' % (rj, a, b)
        if op == 0x75: return '%s = (int64_t)(0ull - (uint64_t)%s);' % (push('J', d - 1), top())
        if op == 0x94: return '%s = (%s < %s) ? -1 : (%s > %s) ? 1 : 0;' % (r, a, b, a, b)
        if op == 0x85: return '%s = (int64_t)%s;' % (push('J', d - 1), top())
        if op == 0x88: return '%s = (int32_t)%s;' % (push('I', d - 1), top())
        if op == 0x91: return '%s = (int8_t)%s;' % (push('I', d - 1), top())
        if op == 0x92: return '%s = (uint16_t)%s;' % (push('I', d - 1), top())
        if op == 0x93: return '%s = (int16_t)%s;' % (push('I', d - 1), top())
        # branches
        CMP0 = {0x99: '==', 0x9a: '!=', 0x9b: '<', 0x9c: '>=', 0x9d: '>', 0x9e: '<='}
        if op in CMP0: return 'if (%s %s 0) goto L%d;' % (top(), CMP0[op], tgt())
        CMP2 = {0x9f: '==', 0xa0: '!=', 0xa1: '<', 0xa2: '>=', 0xa3: '>', 0xa4: '<='}
        if op in CMP2: return 'if (%s %s %s) goto L%d;' % (a, CMP2[op], b, tgt())
        if op == 0xa5: return 'if (%s.get() == %s.get()) goto L%d;' % (a, b, tgt())
        if op == 0xa6: return 'if (%s.get() != %s.get()) goto L%d;' % (a, b, tgt())
        if op == 0xc6: return 'if (!%s) goto L%d;' % (top(), tgt())
        if op == 0xc7: return 'if (%s) goto L%d;' % (top(), tgt())
        if op == 0xa7: return 'goto L%d;' % tgt()
        if op == 0xc8: return 'goto L%d;' % (p + struct.unpack('>i', o[:4])[0])
        if op == 0xaa:
            dflt, lo, offs = o
            cs = ' '.join('case %d: goto L%d;' % (lo + k, p + x) for k, x in enumerate(offs))
            return 'switch (%s) { %s default: goto L%d; }' % (top(), cs, p + dflt)
        if op == 0xab:
            dflt, pairs = o
            cs = ' '.join('case %d: goto L%d;' % (kk, p + x) for (kk, x) in pairs)
            return 'switch (%s) { %s default: goto L%d; }' % (top(), cs, p + dflt)
        # returns
        if op == 0xb1: return 'return;'
        if op in (0xac, 0xad, 0xae, 0xaf, 0xb0): return 'return %s;' % top()
        if op == 0xbf: return 'jrt::athrow(%s);' % top()
        # objects
        if op == 0xbb:
            c = cp.cls(u2())
            if self.is_game(c): return '%s = jref(new %s());' % (push('A'), cname(c))
            self.rt_classes.add(c)
            return '%s = jrt::newObject("%s");' % (push('A'), c)
        if op == 0xc0:
            c = cp.cls(u2())
            return 'jrt::checkcast(%s, "%s");' % (top(), c)
        if op == 0xc1:
            c = cp.cls(u2())
            return '%s = jrt::instanceOf(%s, "%s") ? 1 : 0;' % (push('I', d - 1), top(), c)
        if op in (0xc2, 0xc3): return ';'  # monitors
        # fields
        if op in (0xb2, 0xb3, 0xb4, 0xb5):
            c, n, t = cp.ref(u2())
            if op in (0xb2, 0xb3):
                fc, f = self.find_field(c, n, t)
                if fc is None:
                    if op == 0xb2:
                        nm = 'rt_static_%s_%s' % (c.replace('/', '_'), n)
                        self.rt_calls[nm] = '%s %s()' % (ctype(t), nm)
                        return '%s = %s();' % (push(vtype(t)), nm)
                    raise Exception('putstatic lib field')
                ref = '%s::%s' % (cname(fc), fname(n, t))
                if op == 0xb2: return '%s = %s;' % (push(vtype(t)), ref)
                return '%s = (%s)%s;' % (ref, field_ctype(t), top())
            fc, f = self.find_field(c, n, t)
            if fc is None: raise Exception('lib instance field %s.%s' % (c, n))
            if op == 0xb4:
                return '%s = ((%s*)jrt::nn(%s))->%s;' % (push(vtype(t), d - 1), cname(fc), top(), fname(n, t))
            return '((%s*)jrt::nn(%s))->%s = (%s)%s;' % (cname(fc), top(1), fname(n, t), field_ctype(t), top())
        # invokes
        if op in (0xb6, 0xb7, 0xb8, 0xb9):
            c, n, t = cp.ref(u2())
            args, ret = parse_desc(t)
            na = len(args)
            isstatic = op == 0xb8
            base = d - na - (0 if isstatic else 1)
            argv = [v(base + (0 if isstatic else 1) + k) for k in range(na)]
            recv = None if isstatic else v(base)
            rv = vtype(ret)
            dst = ('%s = ' % push(rv, base)) if rv else ''
            mc, mm = (None, None)
            if op == 0xb9 and self.is_iface(c):
                cast = 'dynamic_cast<G__Iface*>(jrt::nn(%s))' % recv if self.mixin_classes else '((G__Base*)jrt::nn(%s))' % recv
                return '%s%s->%s(%s);' % (dst, cast, iname(c, n, t), ', '.join(argv))
            if self.is_game(c):
                mc, mm = self.find_method(c, n, t)
            if mc is not None:
                mn = mname(n, t) if (n, t) not in RUNTIME_VIRTUALS else n
                if isstatic:
                    return '%s%s::%s(%s);' % (dst, cname(mc), mn, ', '.join(argv))
                if op == 0xb7:  # special: <init>, private, super
                    return '%s((%s*)jrt::nn(%s))->%s::%s(%s);' % (dst, cname(mc), recv, cname(mc), mn, ', '.join(argv))
                return '%s((%s*)jrt::nn(%s))->%s(%s);' % (dst, cname(mc), recv, mn, ', '.join(argv))
            # library interface implemented by game classes: dispatch on the receiver's class
            if op == 0xb9 and not self.is_game(c):
                impls = []
                for gc in sorted(self.classes):
                    if self.is_iface(gc) or c not in self.all_ifaces(gc): continue
                    fc, fm = self.find_method(gc, n, t)
                    if fc is not None: impls.append(gc)
                if impls:
                    nm = self.rt_proto(c, n, t, False)
                    allargs = ', '.join([recv] + argv)
                    parts = []
                    for gc in impls:
                        parts.append('if (jrt::instanceOf(%s, "%s")) { %s((%s*)%s.get())->%s(%s); }' % (recv, gc, dst, cname(gc), recv, mname(n, t), ', '.join(argv)))
                    parts.append('{ %s%s(%s); }' % (dst, nm, allargs))
                    return ' else '.join(parts)
            # library method
            lc = c if not self.is_game(c) else self.lib_super(c)
            if (n, t) in RUNTIME_VIRTUALS and not isstatic and op != 0xb7:
                return '%s((jrt::JObject*)jrt::nn(%s))->%s(%s);' % (dst, recv, n, ', '.join(argv))
            nm = self.rt_proto(lc, n, t, isstatic)
            allargs = ([recv] if recv else []) + argv
            return '%s%s(%s);' % (dst, nm, ', '.join(allargs))
        raise Exception('emit: unhandled op 0x%02x at %d in %s.%s' % (op, p, cls, m['name']))

    # ---- whole program
    def run(self, outdir):
        os.makedirs(outdir, exist_ok=True)
        order = self.topo()
        # Game classes with a library base (Canvas, GameCanvas...) that implement game interfaces
        # get the interface methods through a second base, G__Iface.
        self.mixin_classes = set()
        for c in order:
            sup = self.classes[c]['super']
            root = sup
            while self.is_game(root): root = self.classes[root]['super']
            if root != 'java/lang/Object' and not self.classes[c]['acc'] & 0x0200 and sup not in self.mixin_classes:
                if any(self.is_iface(i) for i in self.all_ifaces(c)): self.mixin_classes.add(c)
        hdr = ['// generated by j2cpp.py - do not edit', '#pragma once', '#include "midp.h"', '#include "rt_api.h"', '#include <cstring>', '',
               'static inline double jrt_dbits(uint64_t b) { double d; memcpy(&d, &b, 8); return d; }',
               'static inline int32_t jrt_d2i(double d) { if (d != d) return 0; if (d >= 2147483647.0) return INT32_MAX; if (d <= -2147483648.0) return INT32_MIN; return (int32_t)d; }',
               'static inline int64_t jrt_d2l(double d) { if (d != d) return 0; if (d >= 9.2233720368547758e18) return INT64_MAX; if (d <= -9.2233720368547758e18) return INT64_MIN; return (int64_t)d; }',
               'static inline int32_t jrt_dcmp(double a, double b, int nan) { if (a != a || b != b) return nan; return a < b ? -1 : a > b ? 1 : 0; }',
               'static inline float jrt_fbits(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }',
               'static inline int32_t jrt_f2i(float f) { if (f != f) return 0; if (f >= 2147483647.0f) return INT32_MAX; if (f <= -2147483648.0f) return INT32_MIN; return (int32_t)f; }',
               'static inline int32_t jrt_fcmp(float a, float b, int nan) { if (a != a || b != b) return nan; return a < b ? -1 : a > b ? 1 : 0; }', '']
        for c in order: hdr.append('struct %s;' % cname(c))
        hdr.append('')
        hdr.append('struct G__Iface {')
        for (ic, inm, idesc) in self.iface_methods():
            a_, r_ = parse_desc(idesc)
            ps = ['%s p%d' % (ctype(x), q) for q, x in enumerate(a_)]
            hdr.append('    virtual %s %s(%s) { __builtin_trap(); }' % (ctype(r_), iname(ic, inm, idesc), ', '.join(ps)))
        hdr.append('};')
        hdr.append('struct G__Base : jrt::JObject, G__Iface {};')
        hdr.append('')
        srcs = {}
        for c in order:
            k = self.classes[c]
            sup = k['super']
            base = cname(sup) if self.is_game(sup) else jrt_base(sup)
            if base == 'jrt::JObject': base = 'G__Base'
            extra = ', G__Iface' if c in self.mixin_classes else ''
            hdr.append('struct %s : %s%s {' % (cname(c), base, extra))
            for f in k['fields']:
                st = 'inline static ' if f['acc'] & 8 else ''
                init = ' = 0' if field_ctype(f['desc']) != 'jref' else ''
                if f['acc'] & 8: init = '{}' if field_ctype(f['desc']) == 'jref' else '{0}'
                hdr.append('    %s%s %s%s;' % (st, field_ctype(f['desc']), fname(f['name'], f['desc']), init))
            hdr.append('    const char* jclass() const override { return "%s"; }' % c)
            ifs = ''.join(' || jrt::streq(n, "%s")' % i for i in self.all_ifaces(c))
            hdr.append('    bool isA(const char* n) const override { return jrt::streq(n, "%s")%s || %s::isA(n); }' % (c, ifs, base))
            if not k['acc'] & 0x0200:
                for (ic, inm, idesc) in self.iface_methods():
                    if ic not in self.all_ifaces(c): continue
                    fc, fm = self.find_method(c, inm, idesc)
                    if fc is None: continue
                    a_, r_ = parse_desc(idesc)
                    ps = ['%s p%d' % (ctype(x), q) for q, x in enumerate(a_)]
                    call = 'this->%s(%s)' % (mname(inm, idesc), ', '.join('p%d' % q for q in range(len(a_))))
                    hdr.append('    %s %s(%s) override { %s%s; }' % (ctype(r_), iname(ic, inm, idesc), ', '.join(ps), 'return ' if ctype(r_) != 'void' else '', call))
            body = ['// generated by j2cpp.py - do not edit', '#include "game.h"', '']
            for m in k['methods']:
                if m['acc'] & 0x0100: raise Exception('native')
                if m['code'] is None:
                    if k['acc'] & 0x0200: continue
                    args, ret = parse_desc(m['desc'])
                    pars = ['%s p%d' % (ctype(x), q) for q, x in enumerate(args)]
                    hdr.append('    virtual %s %s(%s) { __builtin_trap(); }' % (ctype(ret), mname(m['name'], m['desc']), ', '.join(pars)))
                    continue
                args, ret = parse_desc(m['desc'])
                static = bool(m['acc'] & 8)
                if m['name'] == '<clinit>':
                    nm = 'clinit'
                elif (m['name'], m['desc']) in RUNTIME_VIRTUALS:
                    nm = m['name']
                else:
                    nm = mname(m['name'], m['desc'])
                pars, ret, lines = self.translate_method(c, m)
                virt = '' if static or m['name'] == '<init>' or m['acc'] & 0x2 else 'virtual '
                if (m['name'], m['desc']) in RUNTIME_VIRTUALS: virt = ''
                ovr = ' override' if (m['name'], m['desc']) in RUNTIME_VIRTUALS else ''
                hdr.append('    %s%s%s %s(%s)%s;' % ('static ' if static else '', virt, ctype(ret), nm, ', '.join(pars), ovr))
                body.append('%s %s::%s(%s) {' % (ctype(ret), cname(c), nm, ', '.join(pars)))
                body += ['    ' + l for l in lines]
                if ctype(ret) != 'void': body.append('    __builtin_unreachable();')
                body.append('}')
                body.append('')
            if not any(m['name'] == '<clinit>' for m in k['methods']):
                hdr.append('    static void clinit() {}')
            hdr.append('};')
            hdr.append('')
            srcs[c] = body
        hdr.append('void game_clinit_all();')
        hdr.append('jref game_new_midlet();')
        open(os.path.join(outdir, 'game.h'), 'w').write('\n'.join(hdr) + '\n')
        for c, body in srcs.items():
            open(os.path.join(outdir, cname(c) + '.cpp'), 'w').write('\n'.join(body) + '\n')
        # main glue
        midlets = [c for c in order if self.lib_super(c) == 'javax/microedition/midlet/MIDlet']
        g = ['// generated', '#include "game.h"', 'void game_clinit_all() {']
        g += ['    %s::clinit();' % cname(c) for c in self.clinit_order(order)]
        g += ['}', 'jref game_new_midlet() {']
        # the MIDlet class itself; an abstract one (Tower Bloxx: GameMIDlet) is replaced by a class that extends it (House)
        mc = midlets[0]
        if self.classes[mc]['acc'] & 0x0400:
            subs = [c for c in order if self.classes[c]['super'] == mc and not self.classes[c]['acc'] & 0x0400]
            if subs: mc = subs[0]
        mc = os.environ.get('J2CPP_MIDLET') or mc
        g += ['    jref m(new %s());' % cname(mc), '    ((%s*)m.get())->%s();' % (cname(mc), mname('<init>', '()V')), '    return m;', '}']
        open(os.path.join(outdir, 'game_main.cpp'), 'w').write('\n'.join(g) + '\n')
        # rt api header
        api = ['// generated by j2cpp.py: library calls used by the game', '#pragma once', '#include "jrt.h"']
        for nm in sorted(self.rt_calls): api.append(self.rt_calls[nm] + ';')
        api.append('// library classes instantiated or called:')
        for c in sorted(self.rt_classes): api.append('//   ' + c)
        open(os.path.join(outdir, 'rt_api.h'), 'w').write('\n'.join(api) + '\n')

    def clinit_deps(self, c):
        # Game classes whose statics this class's <clinit> touches (getstatic/putstatic/invokestatic/new).
        deps = []
        for m in self.classes[c]['methods']:
            if m['name'] != '<clinit>' or m['code'] is None: continue
            code = m['code']; cp = self.classes[c]['cp']; pc = 0
            while pc < len(code):
                op = code[pc]
                if op in (0xaa, 0xab):
                    q = (pc + 4) & ~3
                    if op == 0xaa:
                        dflt, lo, hi = struct.unpack('>iii', code[q:q+12]); pc = q + 12 + 4*(hi-lo+1)
                    else:
                        dflt, n = struct.unpack('>ii', code[q:q+8]); pc = q + 8 + 8*n
                    continue
                if op == 0xc4:
                    pc += 6 if code[pc+1] == 0x84 else 4; continue
                if op in (0xb2, 0xb3, 0xb8, 0xbb):
                    idx = struct.unpack('>H', code[pc+1:pc+3])[0]
                    k = cp.cls(idx) if op == 0xbb else cp.ref(idx)[0]
                    if k != c and self.is_game(k) and k not in deps: deps.append(k)
                pc += OPLEN[op]
        return deps

    def clinit_order(self, order):
        # Java runs a class's static initializer on first use, so a <clinit> that reads another
        # class's statics sees them already initialized. Run them in that dependency order.
        out = []; done = set(); busy = set()
        def visit(c):
            if c in done or c in busy or not self.is_game(c): return
            busy.add(c)
            visit(self.classes[c]['super'])
            for d in self.clinit_deps(c): visit(d)
            busy.discard(c); done.add(c); out.append(c)
        for c in order: visit(c)
        return out

    def topo(self):
        out = []; seen = set()
        def visit(c):
            if c in seen or not self.is_game(c): return
            seen.add(c); visit(self.classes[c]['super']); out.append(c)
        for c in sorted(self.classes): visit(c)
        return out

def jrt_base(sup):
    return {
        'java/lang/Object': 'jrt::JObject',
        'javax/microedition/midlet/MIDlet': 'jrt::JMIDlet',
        'javax/microedition/lcdui/Canvas': 'jrt::JCanvas',
        'com/nokia/mid/ui/FullCanvas': 'jrt::JCanvas',
        'javax/microedition/lcdui/game/GameCanvas': 'jrt::JGameCanvas',
        'java/lang/Thread': 'jrt::JThread',
        'java/util/TimerTask': 'jrt::JTimerTask',
    }[sup]

# opcode lengths (incl. opcode byte) for fixed-size instructions
OPLEN = {}
for op in range(0x00, 0x10): OPLEN[op] = 1
OPLEN.update({0x10: 2, 0x11: 3, 0x12: 2, 0x13: 3, 0x14: 3})
for op in range(0x15, 0x1a): OPLEN[op] = 2
for op in range(0x1a, 0x36): OPLEN[op] = 1
for op in range(0x36, 0x3b): OPLEN[op] = 2
for op in range(0x3b, 0x84): OPLEN[op] = 1
OPLEN[0x84] = 3
for op in range(0x85, 0x99): OPLEN[op] = 1
for op in range(0x99, 0xa9): OPLEN[op] = 3
OPLEN[0xa9] = 2
for op in range(0xac, 0xb2): OPLEN[op] = 1
for op in range(0xb2, 0xb9): OPLEN[op] = 3
OPLEN.update({0xb9: 5, 0xbb: 3, 0xbc: 2, 0xbd: 3, 0xbe: 1, 0xbf: 1, 0xc0: 3, 0xc1: 3, 0xc2: 1, 0xc3: 1, 0xc5: 4, 0xc6: 3, 0xc7: 3, 0xc8: 5})

BRANCH16 = set(range(0x99, 0xa8)) | {0xc6, 0xc7}
DUPS = {0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f}
THROWERS = {0x2e, 0x2f, 0x30, 0x31, 0x32, 0x51, 0x52, 0x33, 0x34, 0x35, 0x4f, 0x50, 0x53, 0x54, 0x55, 0x56, 0xbe, 0xbc, 0xbd, 0xc5,
            0x6c, 0x70, 0x6d, 0x71, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9, 0xbb, 0xbf, 0xc0, 0x12, 0x13}

I, J, A = 'I', 'J', 'A'
SIMPLE = {0x00: (0, [])}
for op in range(0x02, 0x09): SIMPLE[op] = (0, [I])
SIMPLE.update({0x01: (0, [A]), 0x09: (0, [J]), 0x0a: (0, [J]), 0x10: (0, [I]), 0x11: (0, [I])})
D = 'D'
SIMPLE.update({0x0e: (0, [D]), 0x0f: (0, [D]), 0x18: (0, [D]), 0x39: (1, []), 0x63: (2, [D]), 0x67: (2, [D]), 0x6b: (2, [D]), 0x6f: (2, [D]), 0x73: (2, [D]), 0x77: (1, [D]),
               0x87: (1, [D]), 0x8a: (1, [D]), 0x8e: (1, [I]), 0x8f: (1, [J]), 0x97: (2, [I]), 0x98: (2, [I])})
for n in range(4): SIMPLE[0x26 + n] = (0, [D]); SIMPLE[0x47 + n] = (1, [])
SIMPLE.update({0x15: (0, [I]), 0x16: (0, [J]), 0x19: (0, [A])})
F = 'F'
SIMPLE.update({0x0b: (0, [F]), 0x0c: (0, [F]), 0x0d: (0, [F]), 0x17: (0, [F]), 0x38: (1, []), 0x30: (2, [F]), 0x31: (2, [D]), 0x51: (3, []), 0x52: (3, []),
               0x62: (2, [F]), 0x66: (2, [F]), 0x6a: (2, [F]), 0x6e: (2, [F]), 0x72: (2, [F]), 0x76: (1, [F]),
               0x86: (1, [F]), 0x89: (1, [F]), 0x8b: (1, [I]), 0x8c: (1, [J]), 0x8d: (1, [D]), 0x90: (1, [F]), 0x95: (2, [I]), 0x96: (2, [I]),
               0x85: (1, [J])})
for n in range(4): SIMPLE[0x22 + n] = (0, [F]); SIMPLE[0x43 + n] = (1, [])
for n in range(4):
    SIMPLE[0x1a + n] = (0, [I]); SIMPLE[0x1e + n] = (0, [J]); SIMPLE[0x2a + n] = (0, [A])
    SIMPLE[0x3b + n] = (1, []); SIMPLE[0x3f + n] = (1, []); SIMPLE[0x4b + n] = (1, [])
SIMPLE.update({0x36: (1, []), 0x37: (1, []), 0x3a: (1, [])})
SIMPLE.update({0x2e: (2, [I]), 0x2f: (2, [J]), 0x32: (2, [A]), 0x33: (2, [I]), 0x34: (2, [I]), 0x35: (2, [I])})
for op in (0x4f, 0x50, 0x53, 0x54, 0x55, 0x56): SIMPLE[op] = (3, [])
for op in (0x60, 0x64, 0x68, 0x6c, 0x70, 0x78, 0x7a, 0x7c, 0x7e, 0x80, 0x82): SIMPLE[op] = (2, [I])
for op in (0x61, 0x65, 0x69, 0x6d, 0x71, 0x7f, 0x81, 0x83): SIMPLE[op] = (2, [J])
for op in (0x79, 0x7b, 0x7d): SIMPLE[op] = (2, [J])
SIMPLE.update({0x74: (1, [I]), 0x75: (1, [J]), 0x84: (0, [])})
SIMPLE.update({0x85: (1, [J]), 0x88: (1, [I]), 0x91: (1, [I]), 0x92: (1, [I]), 0x93: (1, [I]), 0x94: (2, [I])})
for op in range(0x99, 0x9f): SIMPLE[op] = (1, [])
for op in range(0x9f, 0xa7): SIMPLE[op] = (2, [])
SIMPLE.update({0xa7: (0, []), 0xc8: (0, []), 0xaa: (1, []), 0xab: (1, []), 0xc6: (1, []), 0xc7: (1, [])})
SIMPLE.update({0xbb: (0, [A]), 0xbc: (1, [A]), 0xbd: (1, [A]), 0xbe: (1, [I]), 0xc0: (1, [A]), 0xc1: (1, [I]), 0xc2: (1, []), 0xc3: (1, [])})

if __name__ == '__main__':
    out = sys.argv[1]
    classes = [parse_class(p) for p in sys.argv[2:]]
    Translator(classes).run(out)
    print('translated %d classes into %s' % (len(classes), out))
