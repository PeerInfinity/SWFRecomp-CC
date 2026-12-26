#!/usr/bin/env python3
"""Text fields that get their text through a variable: when does the text follow?

field_variable.py <out dir> writes one directory for each movie:
  avm1_field_variable_v6, _v8   every way a variable of a clip or of the root is set, before and after its field is there
  avm1_field_variable_loaded    the same inside a loaded movie (child.swf), and set from outside
  avm1_field_variable_late      a variable of a clip that is not there yet, or comes back (text only: no picture was captured)
  avm1_field_variable_made      a clip made by a script after the field: which of five things decides (text only)
  avm1_field_variable_nested    a field inside a clip, with a relative path (text only)
  avm1_field_variable_deep      _parent from two clips down, and a clip placed beside the field after it (text only)
  avm1_field_variable_values_v6, _v8   numbers, booleans, undefined, null, objects, HTML; delete; addProperty
  avm1_field_outlines           fields with and without "use outlines", and embedFonts set by a script (SWF 8)
The expected text and pictures are Flash Player 32's (session 33, wave-7-captures/w7-field-variables). Two clips were
renamed after the capture (number, object), and two cases that do not concern fields taken out (see `cases`).
Each case is one clip (or one field on the root) in its own cell of a grid. The last frame traces the text of the
field and the variable. The font has glyphs for "i" and "l" only, so the pictures do not depend on the machine's fonts
(avm1_field_outlines does).
"""
import pathlib
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from avm1asm import *  # noqa

END = b'\x00'


def rect(x0, x1, y0, y1):
    nb = max(abs(v).bit_length() for v in (x0, x1, y0, y1)) + 1
    b = Bits().u(nb, 5)
    for v in (x0, x1, y0, y1):
        b.s(v, nb)
    return b.bytes()


def outline(boxes):
    b = Bits().u(1, 4).u(0, 4)
    for i, (x, y, w, h) in enumerate(boxes):
        b.u(0, 1).u(0, 2).u(1 if i == 0 else 0, 1).u(0, 1).u(1, 1).u(16, 5).s(x, 16).s(y, 16)
        if i == 0:
            b.u(1, 1)
        for dx, dy in ((0, h), (w, 0), (0, -h), (-w, 0)):
            b.u(3, 2).u(14, 4).u(0, 1).u(0 if dy == 0 else 1, 1).s(dx or dy, 16)
    return b.u(0, 6).bytes()


GLYPHS = [('i', outline([(0, -400, 200, 400), (0, -700, 200, 150)])), ('l', outline([(100, -700, 200, 700)]))]


def font2(fid, name, adv=512):
    n = len(GLYPHS)
    at, off = 2 * (n + 1), b''
    for _, q in GLYPHS:
        off += struct.pack('<H', at)
        at += len(q)
    b = struct.pack('<HBB', fid, 0x84, 0) + bytes([len(name)]) + name.encode()
    b += struct.pack('<H', n) + off + struct.pack('<H', at) + b''.join(q for _, q in GLYPHS)
    b += b''.join(struct.pack('<H', ord(c)) for c, _ in GLYPHS)
    b += struct.pack('<hhh', 900, 200, 0) + struct.pack('<h', adv) * n + rect(0, 400, -700, 0) * n + struct.pack('<H', 0)
    return tag(48, b)


W, H = 80, 20          # one cell, px


class Movie:
    def __init__(self, frames, cols=4):
        self.defs = font2(1, 'Boxes')
        self.cid = 100
        self.cols = cols
        self.root = [b'' for _ in range(frames)]     # tags of each root frame
        self.act = [b'' for _ in range(frames)]      # its script
        self.last = b''
        self.n = 0

    def new(self):
        self.cid += 1
        return self.cid

    def cell(self):
        k = self.n
        self.n += 1
        return 40 + (k % self.cols) * W * 20, 40 + (k // self.cols) * H * 20

    def field(self, var, text='', outlines=True, html=False, border=False):
        cid = self.new()
        b = struct.pack('<H', cid) + rect(0, (W - 4) * 20, 0, (H - 2) * 20)
        lo = (0x80 if text else 0) | 0x08 | 0x04 | 0x01
        hi = 0x10 | (1 if outlines else 0) | (2 if html else 0) | (8 if border else 0)
        b += bytes([lo, hi]) + struct.pack('<HH', 1, 12 * 20) + bytes([0, 0, 0, 255])
        self.defs += tag(37, b + var.encode() + END + (text.encode() + END if text else b''))
        return cid

    def sprite(self, frames, export=None):
        cid = self.new()
        self.defs += define_sprite(cid, frames)
        if export:
            self.defs += tag(56, struct.pack('<HH', 1, cid) + export.encode() + END)
        return cid

    def put(self, frame, cid, name):
        x, y = self.cell()
        self.root[frame] += place_object2(self.n, cid, name, x, y)

    def report(self, name, *paths):
        out = [name]
        for p in paths:
            out += [' ' + p + '=', get_path(*p.split('.'))]
        self.last += trace_expr(*out)

    def write(self, d, version, extra='', picture=True):
        d.mkdir(parents=True, exist_ok=True)
        self.act[-1] += self.last + STOP
        frames = [t + (do_action(a) if a else b'') for t, a in zip(self.root, self.act)]
        rows = (self.n + self.cols - 1) // self.cols
        swf_file(d / self.name, frames, version, w=self.cols * W + 4, h=rows * H + 4, prefix=self.defs)
        if self.name != 'test.swf':
            return
        (d / 'test.toml').write_text(
            f'num_frames = {len(frames) + 2}\n{extra}' + (
                '\n[image_comparisons.output]\ntolerance = 0\n\n'
                '[player_options]\nwith_renderer = { optional = false }\n' if picture else ''))
    name = 'test.swf'


def fld(cid):
    return place_object2(1, cid, 'f', 0, 0)


def cases(m, child=False):
    """The clip cases. `child`: the movie is a loaded one, so paths from _root name something else."""
    v = lambda val, name='v': set_var(name, val)

    def clip(name, frames, var='v', text='', report=('v',)):
        f = m.field(var, text)
        m.put(0, m.sprite([(fld(f) if 'F' in k else b'') + (remove_object2(1) if 'R' in k else b'')
                           + (do_action(a) if a else b'') for k, a in frames]), name)
        m.report(name, name + '.f.text', *[name + '.' + r for r in report])

    # the clip's own script
    clip('same', [('F', v('lil') + STOP)])
    clip('before', [('', v('lili')), ('F', STOP)])
    clip('later', [('F', b''), ('', v('ill') + STOP)])
    clip('seeded', [('F', v('lil') + STOP)], text='iiii')
    clip('seed', [('F', STOP)], text='iil')
    clip('again', [('F', v('lil')), ('R', b''), ('', v('liil')), ('F', STOP)])
    clip('kept', [('F', v('lil')), ('R', b''), ('F', STOP)], text='iiii')
    clip('twice', [('F', v('lil') + v('lill') + STOP)])
    clip('local', [('F', push('v', 'lli') + _define_local() + STOP)])
    clip('case', [('F', v('lil', 'V') + STOP)])
    clip('member', [('F', set_member(get_var('this'), 'v', 'illi') + STOP)])
    m.n += 2      # two cells stay empty: SetVariable "this.v" and ":v" set nothing in Flash, which is not a matter of fields
    # set by the parent
    clip('outer', [('F', STOP)])
    m.act[0] += v('lil', 'outer.v')
    clip('outerlate', [('F', STOP)])
    m.act[2] += v('lli', 'outerlate:v')
    clip('tell', [('F', STOP)])
    m.act[1] += push('tell') + b'\x20' + v('lill') + _rec(0x8B, b'\x00')
    clip('with', [('F', v('i') + STOP)])
    m.act[2] += _with(get_var('with'), v('llil'))
    # a function of the clip's script, called from outside
    clip('func', [('F', _function('go', v('lllli')) + STOP)])
    m.act[2] += call_method(get_var('func'), 'go')
    # through paths
    clip('up', [('F', STOP)], var='_parent.vup', report=())
    m.act[1] += v('illl', 'vup')
    if not child:
        clip('rootdot', [('F', STOP)], var='_root.vroot', report=())
        m.act[1] += v('ili', 'vroot')
        clip('rootslash', [('F', STOP)], var='/:vslash', report=())
        m.act[1] += v('lii', 'vslash')
        clip('early', [('', b''), ('F', STOP)], var='_root.vearly', report=())
        m.act[0] += v('llii', 'vearly')
        clip('other', [('F', STOP)], var='/same:w', report=())
        m.act[1] += v('iiil', 'same.w')
        clip('otherown', [('F', STOP)], var='_root.member.w', report=())
        m.act[2] += push('member') + b'\x20' + v('ilil', 'w') + _rec(0x8B, b'\x00')
    # the root and a clip each have a variable of one name
    clip('mine', [('F', v('lil', 'both') + STOP)], var='both', report=('both',))
    root_field(m, 'both', 'rboth')
    m.act[2] += v('iiiil', 'both')


def root_field(m, var, name, frame=0, text=''):
    f = m.field(var, text)
    x, y = m.cell()
    m.root[frame] += place_object2(m.n, f, name, x, y)
    m.report(name, name + '.text', var)


def _rec(code, payload=b''):
    return bytes([code]) + (struct.pack('<H', len(payload)) + payload if code >= 0x80 else b'')


def _define_local():
    return b'\x3c'


def _with(obj, body):
    return obj + _rec(0x94, struct.pack('<H', len(body))) + body


def _function(name, body):
    return _rec(0x9B, name.encode() + END + struct.pack('<HH', 0, len(body))) + body


def order(out, version):
    m = Movie(6)
    cases(m)
    # fields on the root
    root_field(m, 'rsame', 'rsameF')
    m.act[0] += set_var('rsame', 'lil')
    root_field(m, 'rbefore', 'rbeforeF', 2)
    m.act[0] += set_var('rbefore', 'lili')
    root_field(m, 'rlate', 'rlateF')
    m.act[2] += set_var('rlate', 'lill')
    root_field(m, 'rmember', 'rmemberF')
    m.act[2] += set_member(get_var('_root'), 'rmember', 'illl')
    # clips made by scripts
    f = m.field('v', 'ii')
    e = m.field('v')
    src = m.sprite([fld(e) + do_action(set_var('v', 'lil') + STOP)])
    m.put(0, src, 'src')
    lib = m.sprite([fld(e) + do_action(STOP)], 'lib')
    libown = m.sprite([fld(e) + do_action(set_var('v', 'ilil') + STOP)], 'libown')
    libtext = m.sprite([fld(f) + do_action(STOP)], 'libtext')
    a = b''
    made = []

    def at(name):
        x, y = m.cell()
        made.append(name)
        return name, set_member(get_var(name), '_x', x // 20) + set_member(get_var(name), '_y', y // 20)
    root = get_var('_root')
    n, pos = at('dup')                              # the copy's own frame script sets it
    a += call_method(get_var('src'), 'duplicateMovieClip', n, 200) + pos
    n, pos = at('dupset')
    a += call_method(get_var('src'), 'duplicateMovieClip', n, 201) + pos + set_var('dupset.v', 'liii')
    n, pos = at('att')
    a += call_method(root, 'attachMovie', 'lib', n, 202) + pos + set_var('att.v', 'illi')
    n, pos = at('attown')
    a += call_method(root, 'attachMovie', 'libown', n, 203) + pos
    n, pos = at('atttext')
    a += call_method(root, 'attachMovie', 'libtext', n, 204) + pos + set_var('atttext.v', 'lll')
    n, pos = at('attseed')
    a += call_method(root, 'attachMovie', 'libtext', n, 205) + pos
    n, pos = at('attinit')                          # the init object sets it before the first frame
    a += set_var('o', push(0) + b'\x43') + set_member(get_var('o'), 'v', 'liil')
    a += call_method(root, 'attachMovie', 'lib', n, 206, get_var('o')) + pos
    n, pos = at('attlate')
    a += call_method(root, 'attachMovie', 'lib', n, 207) + pos
    m.act[1] += a
    m.act[3] += set_var('attlate.v', 'llll')
    for n in made:
        m.report(n, n + '.f.text', n + '.v')
    m.write(out / f'avm1_field_variable_v{version}', version)


def loaded(out):
    d = out / 'avm1_field_variable_loaded'
    c = Movie(6)
    c.name = 'child.swf'
    cases(c, child=True)
    root_field(c, 'rsame', 'rsameF')
    c.act[0] += set_var('rsame', 'lil')
    root_field(c, 'rbefore', 'rbeforeF', 2)
    c.act[0] += set_var('rbefore', 'lili')
    root_field(c, 'fromout', 'fromoutF')
    c.write(d, 6)
    m = Movie(12)
    m.cols, m.n = c.cols, c.n
    m.root[0] = do_action(call_method(get_var('_root'), 'createEmptyMovieClip', 'h', 1)
                          + call_method(get_var('h'), 'loadMovie', 'child.swf'))
    m.act[9] = set_var('h.fromout', 'illl')
    m.last = trace_expr('h.fromoutF.text=', get_path('h', 'fromoutF', 'text'))
    m.write(d, 6)


def late(out):
    """Fields whose variable belongs to a clip that comes after them, or goes away and comes back."""
    m = Movie(8)
    empty = m.sprite([b''])
    make = lambda n, depth: call_method(get_var('_root'), 'createEmptyMovieClip', n, depth)

    def case(name, frame=0, text=''):
        f = m.field('_root.' + name + '.v', text)
        x, y = m.cell()
        m.root[frame] += place_object2(m.n, f, name + 'F', x, y)
        m.report(name, name + 'F.text', name + '.v')

    def place(name, frame, depth):
        m.root[frame] += place_object2(depth, empty, name, 0, 0)
    case('sameframe')                       # placed by the same frame, after the field
    place('sameframe', 0, 60)
    m.act[0] += set_var('sameframe.v', 'lil')
    case('samelater')                       # the same, written two frames later
    place('samelater', 0, 61)
    m.act[2] += set_var('samelater.v', 'lill')
    case('placedlate')                      # placed two frames later
    place('placedlate', 2, 62)
    m.act[3] += set_var('placedlate.v', 'llil')
    case('madesame')                        # made by the script of the field's own frame
    m.act[0] += make('madesame', 163) + set_var('madesame.v', 'ill')
    case('madelate')                        # made by a script two frames later
    m.act[2] += make('madelate', 164) + set_var('madelate.v', 'illl')
    case('back')                            # placed first, removed, placed again
    m.root[0] = place_object2(65, empty, 'back', 0, 0) + m.root[0]
    m.act[0] += set_var('back.v', 'ii')
    m.root[2] += remove_object2(65)
    place('back', 4, 65)
    m.act[5] += set_var('back.v', 'iiil')
    case('remade', 1)                       # made by a script, removed and made again
    m.act[0] += make('remade', 166) + set_var('remade.v', 'li')
    m.act[2] += call_method(get_var('remade'), 'removeMovieClip')
    m.act[4] += make('remade', 166) + set_var('remade.v', 'liii')
    case('text', text='iiii')               # placed two frames later; the field has a text of its own
    place('text', 2, 67)
    m.act[3] += set_var('text.v', 'lli')
    m.write(out / 'avm1_field_variable_late', 8, picture=False)


def made(out):
    """A script makes the clip a field names, frames after the field. In `late` (above) the field of `madelate`
    follows it, in avm1_edittext_path_variable_scope the field `t5` does not. Five things differ: a path from
    _root or a relative one; SetVariable or SetMember; written by the script that makes the clip or a frame
    later; a clip of the root or of another clip; a field with a text of its own. Flash: the field stays unbound
    when the path is relative and the field is in a clip, whatever the rest. Letters of a name: the
    things that are as in `t5` (r m l n t)."""
    m = Movie(8)
    cases = [('none', ''), ('r', 'r'), ('m', 'm'), ('l', 'l'), ('n', 'n'), ('t', 't'), ('rmlnt', 'rmlnt'),
             ('mlnt', 'mlnt'), ('rlnt', 'rlnt'), ('rmnt', 'rmnt'), ('rmlt', 'rmlt'), ('rmln', 'rmln')]
    for name, k in cases:
        clip = 'c' + name                       # the clip the field names
        path = (['h' + name] if 'n' in k else []) + [clip]
        f = m.field(('' if 'r' in k else '_root.' + ('h%s.' % name if 'n' in k else '')) + clip + '.v',
                    'iiii' if 't' in k else '')
        if 'n' in k:                            # the field stands in the holder, beside the clip to come
            m.put(0, m.sprite([fld(f)]), 'h' + name)
            shown = 'h' + name + '.f.text'
        else:
            x, y = m.cell()
            m.root[0] += place_object2(m.n, f, 'f' + name, x, y)
            shown = 'f' + name + '.text'
        m.act[2] += call_method(get_path('_root', *path[:-1]), 'createEmptyMovieClip', clip, 300 + m.n)
        write = (set_member(get_path(*path), 'v', 'lil') if 'm' in k else set_var('.'.join(path) + '.v', 'lil'))
        m.act[3 if 'l' in k else 2] += write
        m.act[4] += trace_expr('early ' + name + ' ' + shown + '=', get_path(*shown.split('.')))
        m.report(name, shown, '.'.join(path) + '.v')
    # relative, and the timeline places the clip
    f = m.field('cplaced.v')
    x, y = m.cell()
    m.root[0] += place_object2(m.n, f, 'fplaced', x, y)
    m.root[2] += place_object2(90, m.sprite([b'']), 'cplaced', 0, 0)
    m.act[3] += set_var('cplaced.v', 'lil')
    m.report('placed', 'fplaced.text', 'cplaced.v')
    m.write(out / 'avm1_field_variable_made', 8, picture=False)


def nested(out):
    """A field in a clip with a relative path, and its clip two frames later. Does the timeline placing the clip
    bind it? Does the path lead to a clip of that name on the root instead?
    Flash: the root's, unless the field was bound before."""
    m = Movie(8)
    empty = m.sprite([b''])

    def holder(name, var, late=b'', first=b'', gone=b''):
        f = m.field(var)
        m.put(0, m.sprite([first + fld(f), gone, late, do_action(STOP)]), name)
        return name + '.f.text'
    clip = lambda n: place_object2(9, empty, n, 0, 0)
    for name, args, write, var in (
            ('placed', dict(var='a.v', late=clip('a')), 'placed.a.v', 'placed.a.v'),       # by the holder's timeline
            ('again', dict(var='b.v', first=clip('b'), gone=remove_object2(9), late=clip('b')), 'again.b.v', 'again.b.v'),
            ('onroot', dict(var='c.v'), 'c.v', 'c.v'),                                      # a script makes _root.c
            ('up', dict(var='_parent.d.v'), 'd.v', 'd.v')):                                 # and _root.d
        shown = holder(name, **args)
        m.act[4] += set_var(write, 'lil')
        m.report(name, shown, var)
    for n in 'cd':
        m.act[2] += call_method(get_var('_root'), 'createEmptyMovieClip', n, 300 + ord(n))
    m.write(out / 'avm1_field_variable_nested', 8, picture=False)


def deep(out):
    """Relative paths of fields in clips: _parent from two clips down, when the clip comes two frames later (in the
    outer clip, or on the root), and a clip that the same frame places beside the field, after it. Flash looks for both from the root."""
    m = Movie(8)
    empty = m.sprite([b''])
    for name, where in (('outer', 'outer.d'), ('root', 'e'), ('beside', 'beside.g'), ('besidelater', 'besidelater.h')):
        clip = where.split('.')[-1]
        f = m.field(('_parent.' if clip in 'de' else '') + clip + '.v')
        if clip in 'de':
            m.put(0, m.sprite([place_object2(1, m.sprite([fld(f)]), 'in', 0, 0)]), name)
            shown = name + '.in.f.text'
            m.act[2] += call_method(get_path('_root', *where.split('.')[:-1]), 'createEmptyMovieClip', clip, 300 + ord(clip))
        else:
            m.put(0, m.sprite([fld(f) + place_object2(9, empty, clip, 0, 0)]), name)
            shown = name + '.f.text'
        m.act[0 if name == 'beside' else 3] += set_var(where + '.v', 'lil')
        m.report(name, shown, where + '.v')
    m.write(out / 'avm1_field_variable_deep', 8, picture=False)


def values(out, version):
    m = Movie(4)

    def f(name, value, html=False, text='', code=None):
        x, y = m.cell()
        m.root[0] += place_object2(m.n, m.sprite([fld(m.field('v', text, html=html))
                                                  + do_action((set_var('v', value) if code is None else code) + STOP)]), name, x, y)
        m.last += trace_expr(name + ' text=', get_path(name, 'f', 'text'), ' html=', get_path(name, 'f', 'htmlText'),
                             ' len=', get_path(name, 'f', 'length'), ' v=', get_path(name, 'v'),
                             ' ', get_path(name, 'v') + TYPEOF)
    undef = b'\x96\x01\x00\x03'
    f('num', 12)
    f('fraction', 0.5)
    f('yes', True)
    f('undef', undef, text='ii')
    f('undef2', None, code=set_var('v', 'lil') + set_var('v', undef))
    f('nul', None, text='ii')
    f('obj', push(0) + b'\x43')
    f('empty', '', text='ii')
    f('html', '<b>li</b>l', html=True)
    f('nothtml', '<b>li</b>l')
    f('entity', 'l&lt;i', html=True)
    f('deleted', None, code=set_var('v', 'lil') + push('v') + b'\x3b' + POP)
    f('getter', None, code=_getter('v', 'lil'))
    f('counted', None, code=set_var('v', 1) + push('v') + get_var('v') + b'\x50' + SET_VARIABLE)
    f('textset', None, code=set_var('v', 'lil') + set_member(get_var('f'), 'text', 'iil'))
    f('varset', None, code=set_var('w', 'lli') + set_var('v', 'lil') + set_member(get_var('f'), 'variable', 'w'))
    f('varset2', None, code=set_member(get_var('f'), 'variable', 'w') + set_var('w', 'lill') + set_var('v', 'iiii'))
    f('varnull', None, code=set_var('v', 'lil') + set_member(get_var('f'), 'variable', None) + set_var('v', 'iiii'))
    m.write(out / f'avm1_field_variable_values_v{version}', version)


def _getter(name, value):
    fn = push(value) + b'\x3e'
    return call_method(get_var('this'), 'addProperty', name, _function('', fn), None)


def outlines(out):
    m = Movie(3)

    def f(name, outl, embed=None, var=False):
        cid = m.field('v' + name if var else '', '' if var else 'lilil', outlines=outl)
        x, y = m.cell()
        m.root[0] += place_object2(m.n, cid, name, x, y)
        if var:
            m.act[0] += set_var('v' + name, 'lilil')
        if embed is not None:
            m.act[1] += set_member(get_var(name), 'embedFonts', embed)
        m.last += trace_expr(name + ' embed=', get_path(name, 'embedFonts'), ' text=', get_path(name, 'text'), ' w=',
                             get_path(name, 'textWidth'), ' h=', get_path(name, 'textHeight'))
    f('on', True)
    f('off', False)
    f('onoff', True, False)
    f('offon', False, True)
    f('onvar', True, var=True)
    f('offvar', False, var=True)
    m.write(out / 'avm1_field_outlines', 8)


if __name__ == '__main__':
    out = pathlib.Path(sys.argv[1])
    order(out, 6)
    order(out, 8)
    loaded(out)
    late(out)
    made(out)
    nested(out)
    deep(out)
    values(out, 6)
    values(out, 8)
    outlines(out)
