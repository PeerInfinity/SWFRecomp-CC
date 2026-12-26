"""Small ABC (AVM2 bytecode) assembler: one document class, built from Python.

    m = Movie(version=15, base='flash.display.Sprite')
    c = m.iinit                      # the constructor; `this` is in the scope stack
    c.trace(lambda: c.push('hello'))
    m.save('test.swf')

Every method has max_stack / max_locals 40. Names are 'pkg.Name' or 'name'; 'AS3:name' is the
AS3 namespace. `at(None)` is a runtime index (obj[i]).
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from avm1asm import stage_rect, tag  # noqa: E402

AS3 = 'http://adobe.com/AS3/2006/builtin'
OPS = dict(
    kill=0x08, label=0x09, ifnlt=0x0C, jump=0x10, iftrue=0x11, iffalse=0x12, ifeq=0x13, ifne=0x14,
    iflt=0x15, pushnull=0x20, pushundefined=0x21, pushtrue=0x26, pushfalse=0x27, pop=0x29, dup=0x2A,
    swap=0x2B, pushscope=0x30, popscope=0x1D, hasnext2=0x32, newfunction=0x40, constructsuper=0x49, construct=0x42,
    returnvoid=0x47, returnvalue=0x48, newobject=0x55, newarray=0x56, newclass=0x58, getlocal=0x62,
    setlocal=0x63, getglobalscope=0x64, nextname=0x1E, getscopeobject=0x65, convert_i=0x73, convert_u=0x74, convert_d=0x75, convert_s=0x70,
    coerce_a=0x82, coerce_s=0x85, astypelate=0x87, negate=0x90, add=0xA0, subtract=0xA1,
    multiply=0xA2, lshift=0xA5, bitor=0xA9, equals=0xAB, strictequals=0xAC, lessthan=0xAD, increment_i=0xC0)
MN_OPS = dict(callproperty=0x46, constructprop=0x4A, callpropvoid=0x4F, findpropstrict=0x5D, getlex=0x60,
              setproperty=0x61, getproperty=0x66, initproperty=0x68, coerce=0x80, astype=0x86)
BRANCH = {'jump', 'iftrue', 'iffalse', 'ifeq', 'ifne', 'iflt', 'ifnlt'}


def u30(v):
    v &= 0xFFFFFFFF
    out = bytearray()
    while True:
        b = v & 0x7F
        v >>= 7
        out.append(b | (0x80 if v else 0))
        if not v:
            return bytes(out)


class Pool:
    def __init__(self):
        self.items, self.index = [], {}

    def __call__(self, key):
        if key not in self.index:
            self.items.append(key)
            self.index[key] = len(self.items)
        return self.index[key]


class Code:
    def __init__(self, movie, handlers=()):
        self.m, self.b, self.labels, self.fix, self.exc = movie, bytearray(), {}, [], []

    def op(self, name, *args):
        if name in MN_OPS:
            self.b.append(MN_OPS[name])
            self.b += self.m.mn(args[0])
            args = args[1:]
        else:
            self.b.append(OPS[name])
            if name in BRANCH:
                self.fix.append((len(self.b), args[0]))
                self.b += b'\0\0\0'
                return self
        for a in args:
            self.b += u30(a)
        return self

    def at(self, name):
        self.labels[name] = len(self.b)
        return self

    def loop(self, name):
        """A backward branch target."""
        self.at(name)
        return self.op('label')

    def push(self, v):
        if v is None:
            return self.op('pushnull')
        if isinstance(v, bool):
            return self.op('pushtrue' if v else 'pushfalse')
        if isinstance(v, str):
            self.b += b'\x2c' + u30(self.m.string(v))
        elif isinstance(v, float) or not -2**31 <= v < 2**31:
            self.b += b'\x2f' + u30(self.m.double(struct.pack('<d', v)))
        elif -128 <= v < 128:
            self.b += b'\x24' + struct.pack('b', v)
        else:
            self.b += b'\x2d' + u30(self.m.int(v))
        return self

    def get(self, i):
        return self.op('getlocal', i)

    def set(self, i):
        return self.op('setlocal', i)

    def lex(self, name):
        return self.op('getlex', name)

    def trace(self, *args):
        """args: constants, or functions that push one value."""
        self.op('findpropstrict', 'trace')
        for a in args:
            a() if callable(a) else self.push(a)
        return self.op('callpropvoid', 'trace', len(args))

    def catch(self, start, end, target):
        self.exc.append((start, end, target))

    def body(self, method):
        for pos, name in self.fix:
            self.b[pos:pos + 3] = struct.pack('<i', self.labels[name] - (pos + 3))[:3]
        out = u30(method) + u30(40) + u30(40) + u30(0) + u30(40) + u30(len(self.b)) + self.b
        out += u30(len(self.exc))
        for start, end, target in self.exc:
            out += b''.join(u30(self.labels[x]) for x in (start, end, target)) + u30(0) + u30(0)
        return out + u30(0)


class Movie:
    def __init__(self, version=15, base='flash.display.Sprite', name='Test', sealed=True):
        self.version, self.base, self.name = version, base, name
        self.sealed = sealed   # False where the timeline names children: Flash writes them into the class (#1056)
        self.int, self.double, self.string = Pool(), Pool(), Pool()
        self.ns, self.nsset, self.mname = Pool(), Pool(), Pool()
        self.methods, self.traits = [], []
        self.cinit, self.iinit = self.code(), self.code()
        self.iinit_index, self.cinit_index = 1, 0
        self.cinit.get(0).op('pushscope')
        self.iinit.get(0).op('pushscope').get(0).op('constructsuper', 0)

    def code(self, params=0):
        c = Code(self)
        c.params = params
        c.index = len(self.methods)
        self.methods.append(c)
        return c

    def method(self, name, params=0, ret=None):
        """An instance method; `this` is on its scope stack."""
        c = self.code(params)
        c.ret = ret
        c.get(0).op('pushscope')
        self.traits.append((name, 1, c.index))
        return c

    def slot(self, name, type_=None):
        self.traits.append((name, 0, type_))

    def _ns(self, pkg):
        if pkg == AS3:
            return self.ns((0x08, self.string(AS3)))
        return self.ns((0x16, self.string(pkg)))

    def mn(self, name):
        if name is None:                                 # MultinameL over the public namespace
            return u30(self.mname((0x1B, self.nsset((self._ns(''),)))))
        pkg, n = (AS3, name[4:]) if name.startswith('AS3:') else name.rpartition('.')[::2]
        return u30(self.mname((0x07, self._ns(pkg), self.string(n))))

    def abc(self):
        c = self.cinit
        c.op('returnvoid')
        self.iinit.op('returnvoid')
        chain = []
        cls = self.base
        up = {'flash.display.MovieClip': 'flash.display.Sprite',
              'flash.display.Sprite': 'flash.display.DisplayObjectContainer',
              'flash.display.DisplayObjectContainer': 'flash.display.InteractiveObject',
              'flash.display.InteractiveObject': 'flash.display.DisplayObject',
              'flash.display.DisplayObject': 'flash.events.EventDispatcher',
              'flash.events.EventDispatcher': 'Object'}
        while cls:
            chain.append(cls)
            cls = up.get(cls)
        init = self.code()
        init.get(0).op('pushscope').op('getscopeobject', 0)
        for x in reversed(chain):
            init.lex(x).op('pushscope')
        init.lex(self.base).op('newclass', 0)
        for x in chain:
            init.op('popscope')
        init.op('initproperty', self.name).op('returnvoid')
        methods = b''
        for c in self.methods:
            ret = getattr(c, 'ret', None)
            methods += u30(c.params) + (self.mn(ret) if ret else u30(0)) + u30(0) * c.params + u30(0) + b'\0'
        name, base = self.mn(self.name), self.mn(self.base)
        traits = u30(len(self.traits))
        for n, kind, x in self.traits:
            traits += self.mn(n) + bytes([kind]) + u30(0)
            traits += u30(x) if kind == 1 else (self.mn(x) if x else u30(0)) + u30(0)
        inst = name + base + (b'\x01' if self.sealed else b'\x00') + u30(0) + u30(self.iinit.index) + traits
        klass = u30(self.cinit.index) + u30(0)
        script = u30(init.index) + u30(1) + name + b'\x04' + u30(1) + u30(0)
        bodies = b''.join(c.body(c.index) for c in self.methods)

        def pool(p, enc):
            return u30(len(p.items) + 1 if p.items else 0) + b''.join(enc(x) for x in p.items)
        return (struct.pack('<HH', 16, 46) + pool(self.int, u30) + u30(0) + pool(self.double, bytes)
                + pool(self.string, lambda s: u30(len(s.encode())) + s.encode())
                + pool(self.ns, lambda n: bytes([n[0]]) + u30(n[1]))
                + pool(self.nsset, lambda s: u30(len(s)) + b''.join(map(u30, s)))
                + pool(self.mname, lambda n: bytes([n[0]]) + b''.join(map(u30, n[1:])))
                + u30(len(self.methods)) + methods + u30(0) + u30(1) + inst + klass
                + u30(1) + script + u30(len(self.methods)) + bodies)

    def save(self, path, frames=1, rate=30, w=200, h=200):
        name = self.name.encode() + b'\0'
        body = stage_rect(w, h) + struct.pack('<HH', rate << 8, frames)
        body += tag(69, struct.pack('<I', 8)) + tag(9, b'\xff\xff\xff')
        body += tag(82, struct.pack('<I', 1) + b'\0' + self.abc())
        body += tag(76, struct.pack('<HH', 1, 0) + name)
        body += tag(1, b'') * frames + tag(0, b'')
        Path(path).write_bytes(b'FWS' + bytes([self.version]) + struct.pack('<I', len(body) + 8) + body)
