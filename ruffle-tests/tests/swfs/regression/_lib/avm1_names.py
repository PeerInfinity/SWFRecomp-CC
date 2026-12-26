#!/usr/bin/env python3
"""Where a variable name with a path in it leads, and who wins when a clip is named like a global class.

avm1_names.py <out dir> writes one directory for each movie, for the SWF versions 5, 6, 7, 8 and 10:
  avm1_names_path_v<N>    names like "this.v", ":v", "a/b:v" in SetVariable, GetVariable, Delete2 and DefineLocal, in eleven
                          contexts (root, clip, functions, with, tellTarget, a loaded movie)
  avm1_names_lower_v<N>   clips called "number", "object"...: which name wins, and after `delete _global.Number`
  avm1_names_exact_v<N>   the same for clips called "Number", "Object"...
  avm1_names_var_v<N>     the same for variables
  avm1_names_load_v<N>    the names of the first group in a file read by loadVariables
  avm1_names_more_v<N>    objects local to a function, inherited and built-in properties, functions called by a path
  avm1_names_field_v<N>   and as the variable of a text field (from SWF 6 on)
avm1_names.py --fixtures <out dir> <capture dir> writes the rows of the suite: the versions that differ, without the lines
we do not reproduce (left_out), and as output.txt the lines of the capture that are left.

Every object that can be hit has a variable v that holds the object's label: R _root, C _root.c, CA _root.c.a,
CAB _root.c.a.b, RA _root.a, RAB _root.a.b, O _root.o, OP _root.o.p, CO _root.c.o, L and LA the loaded movie and its
clip a. "set" writes "N" and then lists every object and key that holds it, "new" does so with no v
anywhere. The last part of the line, v=, is what the plain name v reads afterwards in that context.
"""
import pathlib
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from avm1asm import *  # noqa
from avm1asm import _rec  # noqa

VERSIONS = (5, 6, 7, 8, 10)
FIXTURE = False
DELETE, DELETE2, DEFINE_LOCAL, ENUMERATE, NOT, INIT_OBJECT = b'\x3a', b'\x3b', b'\x3c', b'\x46', b'\x12', b'\x43'
NEW_OBJECT, SET_TARGET2 = b'\x40', b'\x20'

NAMES = ['v', 'this.v', 'this:v', 'this/v', 'this/:v', 'THIS.v', 'THIS:v', ':v', '::v', ':::v', '/:v', '/v', '/.v', './v', './:v', '.:v',
         '../:v', '..:v', '../v', '...v', '..v', '.v', '_parent.v', '_parent:v', '_parent/:v', '_level0.v', '_level0:v',
         '_level0/:v', '_root.v', '_root:v', '_root/:v', 'a.v', 'a:v', 'a/v', 'a/:v', 'a::v', 'a..v', 'a.b.v', 'a/b:v',
         'a:b:v', 'a.b:v', 'a:b.v', 'a/b.v', 'o.v', 'o:v', 'o/:v', 'o.p.v', 'o/p:v', 'o:p:v', '/a:v', '/a/:v', '/a.v', '/o:v',
         ':a:v', ':a.v', '.a.v', '_root.a.v', '_level0.a.v', '/:a.v', '/:a:v', '/:o.v',
         'this.a.v', 'this:a:v', 'this/a:v', 'this.o.v', 'this.this.v', ':this.v', 'a.this.v', 'a.this:v', 'a._parent.v',
         'a/..:v', 'a/../:v', '_parent.this.v', '_root.this.v', 'this._parent.v', 'this/..:v', 'this.._parent.v',
         'zz.v', 'zz:v', 'zz/:v', 'zz.yy.v', '_global.v', 'super.v', 'arguments.v', 'v.', 'v:', 'v/', 'v.v', 'v:v',
         ' v', 'v ', ' this.v', 'this .v', 'this. v', '', ' ', '.', ':', '/', '..', 'this.', 'this:', 'a.', 'a:']
HOLDERS = [('R', ''), ('C', 'c'), ('CA', 'c.a'), ('CAB', 'c.a.b'), ('RA', 'a'), ('RAB', 'a.b'), ('O', 'o'), ('OP', 'o.p'),
           ('CO', 'c.o'), ('L', 'l'), ('LA', 'l.a')]


def function(name, params, body):
    return _rec(0x9B, name.encode() + b'\0' + struct.pack('<H', len(params)) + b''.join(p.encode() + b'\0' for p in params)
                + struct.pack('<H', len(body))) + body


def function2(name, body):
    """DefineFunction2 as the compiler writes it: `this` preloaded into register 1."""
    return _rec(0x8E, name.encode() + b'\0' + struct.pack('<HBHH', 0, 2, 0x01 | 0x08 | 0x20, len(body))) + body


def with_(obj, body):
    return obj + _rec(0x94, struct.pack('<H', len(body))) + body


def when(cond, body):
    return cond + NOT + if_(len(body)) + body


def local(name, code):
    return push(name) + (code if isinstance(code, bytes) else push(code)) + DEFINE_LOCAL


def level0(path=''):
    return get_path('_level0', *[p for p in path.split('.') if p])


def call(name, *args):
    return call_method(level0(), name, *args)


def each_key(body):
    """for (k in h) body"""
    test = store_register(0) + push(None) + EQUALS2
    body = push('k') + push_register(0) + DEFINE_LOCAL + body
    loop = test + if_(len(body) + 5) + body
    return push('h') + ENUMERATE + loop + jump(-(len(loop) + 5))


add = lambda var, *pieces: set_var(var, concat(get_var(var), *pieces))
member = lambda obj, key: get_var(obj) + (key if isinstance(key, bytes) else push(key)) + GET_MEMBER
is_kind = lambda code, kind: code + TYPEOF + push(kind) + EQUALS2


def helpers():
    a = function('mark', ['on'], b''.join(                      # put the labels up, or take every v away
        local('h', level0(p)) + when(get_var('on'), get_var('h') + push('v', n) + SET_MEMBER)
        + when(get_var('on') + NOT, get_var('h') + push('v') + DELETE + POP) for n, p in HOLDERS))
    hit = add('s', ' ' , get_var('n'), '.', get_var('k')) + get_var('h') + get_var('k') + DELETE + POP
    a += function('hits', ['t', 'on', 'v'], local('s', '') + b''.join(
        local('h', level0(p)) + local('n', n) + each_key(when(member('h', get_var('k')) + push('N') + EQUALS2, hit)) for n, p in HOLDERS)
        + trace_expr(get_var('t'), ' ->', get_var('s'), ' | v=', get_var('v')) + call('mark', get_var('on')))
    a += function('gone', ['t', 'r'], local('s', '') + b''.join(
        local('h', level0(p)) + when(is_kind(get_var('h'), 'undefined') + NOT, when(is_kind(member('h', 'v'), 'undefined'), add('s', ' ' + n)))
        for n, p in HOLDERS)
        + trace_expr(get_var('t'), ' ', get_var('r'), ':', get_var('s')) + call('mark', push(1)))
    a += function('show', ['t', 'x'], trace_expr(get_var('t'), ' ', get_var('x') + TYPEOF, ' ', get_var('x')))
    return a


def obj(path):
    p = path.split('.')
    return get_path('_level0', *p[:-1]) + push(p[-1], 0) + INIT_OBJECT + SET_MEMBER


def write_movie(d, version, frames, prefix, name='test.swf', num=None):
    d.mkdir(parents=True, exist_ok=True)
    swf_file(d / name, frames, version, prefix=prefix)
    if name == 'test.swf':
        (d / 'test.toml').write_text(f'num_frames = {num or len(frames) + 2}\n')


def operations(ctx, names, keep=b''):
    """[code] of the four operations for the context `ctx`; `keep` runs after each write."""
    v = get_var('v')
    out = [call('mark', push(1)), b'', call('mark', push(0)), b'', b'']
    for n in names:
        q = ' "' + n + '"'
        out[0] += push(n, 'N') + SET_VARIABLE + call('hits', ctx + ' set' + q, push(1), v) + keep
        out[1] += call('show', ctx + ' get' + q, get_var(n))
        if n.strip(' .:/') not in ('', 'a', 'this'):
            out[3] += call('gone', ctx + ' del' + q, push(n) + DELETE2) + keep
        out[2] += push(n, 'N') + SET_VARIABLE + call('hits', ctx + ' new' + q, push(0), v) + push('v') + DELETE2 + POP
        out[4] += push(n, 'N') + DEFINE_LOCAL + call('hits', ctx + ' var' + q, push(1), v) + (push('v') + DELETE2 + POP if ctx in FUNCS else b'') + keep
    # set, get, del, var with the labels up; new without
    return [out[0], out[1], out[3], out[4], out[2]]


FUNCS = ('fun', 'meth', 'omet', 'loc', 'f2')


def tree(first):
    """Tags of a, b, c. `first`: character id of the sprites. The script of c is given by the caller."""
    return (define_sprite(first, [b'']) + define_sprite(first + 1, [place_object2(1, first, 'b', 0, 0)]))


def path_movie(out, version):
    d = out / f'avm1_names_path_v{version}'
    clip = operations('clip', NAMES)
    c = define_sprite(3, [place_object2(1, 2, 'a', 0, 0), b''] + [do_action(x) for x in clip] + [do_action(STOP)])
    setup = helpers() + obj('o') + obj('o.p') + obj('c.o') + call('mark', push(1))
    frames = [place_object2(1, 3, 'c', 0, 0) + place_object2(2, 2, 'a', 0, 0) + place_object2(3, 1, 'l', 0, 0) + do_action(setup)]
    frames += [b''] * 7                                                      # the clip's own frames
    frames += [do_action(x) for x in operations('root', NAMES)]

    def in_function(ctx, holder, make=function, keep=b''):
        code = b''
        for i, x in enumerate(operations(ctx, NAMES, keep)):
            f = f'{ctx}{i}'
            args = (f, [], keep + x) if make is function else (f, x)
            code += make(*args)
            if holder:
                code += set_member(level0(holder), f, get_var(f)) + call_method(level0(holder), f)
            else:
                code += push(0, f) + CALL_FUNCTION + POP
        return do_action(code)
    frames.append(in_function('fun', ''))
    frames.append(in_function('meth', 'c'))
    frames.append(in_function('omet', 'o'))
    frames.append(in_function('loc', 'c', keep=local('v', 'local')))
    if version >= 6:
        frames.append(in_function('f2', 'c', function2))
    frames.append(do_action(b''.join(with_(level0('o'), x) for x in operations('witho', NAMES))))
    frames.append(do_action(b''.join(with_(level0('c'), x) for x in operations('withc', NAMES))))
    frames.append(do_action(b''.join(push('/c') + SET_TARGET2 + x + _rec(0x8B, b'\0') for x in operations('tell', NAMES))))
    frames.append(do_action(push('child.swf', 'l') + _rec(0x9A, b'\x40')))
    frames += [b''] * 20
    frames.append(do_action(trace_str('end') + STOP))
    write_movie(d, version, frames, tree(1) + c)
    child = [place_object2(1, 2, 'a', 0, 0) + do_action(set_var('o', push(0) + INIT_OBJECT))] + [
        do_action(x) for x in operations('load', NAMES)] + [do_action(STOP)]
    write_movie(d, version, child, tree(1), 'child.swf')


ODD_FIELD_NAMES = ('::v', '.:v', '../v', '...v', 'this._parent.v', 'this/..:v', 'v.v', 'v:v')


def left_out(kind, version, line):
    """The lines of a capture whose code the fixtures leave out; the movies ask left() for the same names."""
    w = line.split(' ')
    if kind in ('lower', 'exact'):
        return len(w) > 1 and w[1] in dropped_classes(version) and w[0] in CONTEXTS
    if kind == 'var':
        return version < 6 and w[0] in ('again', 'gone') and w[1] in ('function', 'flash')
    if kind == 'field':
        name = line.split('"')[1] if '"' in line else ''
        return name.rstrip('0123456789') in ODD_FIELD_NAMES or name.startswith(('v900', 'v901'))
    if kind == 'more':
        return any(line.startswith(x) for x in more_dropped(version))
    return False


CONTEXTS = ('clip', 'empty', 'root', 'fun', 'meth', 'withc', 'withe', 'witho', 'tellc', 'telle', 'rootdel', 'celldel', 'emptydel', 'own')


def dropped_classes(version):
    return ('super', 'this') if version < 6 else ('super',)


def more_dropped(version):
    # what arguments.0 reads in the capture comes from the write to arguments.length before it
    out = ['local "arguments.', 'kind "list.length"', 'tell call "self"', 'tell call "../:self"']
    return tuple(out + (['virtual '] if version < 6 else []) + (['tell new "Made"'] if version == 6 else []))


CLASSES = ['Object', 'Function', 'Number', 'String', 'Boolean', 'Array', 'Date', 'Math', 'Color', 'Sound', 'XML', 'XMLNode', 'XMLSocket',
           'MovieClip', 'Button', 'TextField', 'TextFormat', 'TextSnapshot', 'LoadVars', 'LocalConnection', 'SharedObject', 'Mouse', 'Key',
           'Selection', 'Stage', 'System', 'Accessibility', 'Video', 'Camera', 'Microphone', 'Error', 'AsBroadcaster', 'NetConnection',
           'NetStream', 'ContextMenu', 'ContextMenuItem', 'MovieClipLoader', 'PrintJob', 'CustomActions', 'RemoteLSOUsage', 'AsSetupError',
           'flash', 'parseInt', 'parseFloat', 'isNaN', 'isFinite', 'escape', 'unescape', 'setInterval', 'clearInterval', 'setTimeout',
           'clearTimeout', 'ASSetPropFlags', 'ASSetNative', 'ASSetNativeAccessor', 'ASnative', 'ASconstructor', 'updateAfterEvent',
           'enableDebugConsole', 'showRedrawRegions', 'trace', 'eval', 'NaN', 'Infinity', 'newline', 'undefined', 'null', 'true', 'this',
           'super', 'arguments', 'Plain']
CALLED = ['Object', 'Number', 'String', 'Boolean', 'Array', 'Date', 'parseInt', 'parseFloat', 'isNaN', 'isFinite', 'escape', 'unescape']
CONSTRUCTED = ['Object', 'Number', 'String', 'Boolean', 'Array', 'Date', 'Color', 'Sound', 'XML', 'MovieClip', 'TextFormat', 'LoadVars',
               'Error', 'Button', 'Video']


def kinds(ctx, names, *more):
    """ctx name: typeof name, and typeof of what the other codes give (functions of the name)."""
    return b''.join(call('kinds', ctx + ' ' + n, *[f(n) for f in (get_var,) + more]) for n in names)


KINDS = function('kinds', ['t', 'p', 'q'], trace_expr(get_var('t'), ' ', get_var('p') + TYPEOF, ' ', get_var('q') + TYPEOF))


def class_movie(out, version, exact):
    d = out / f'avm1_names_{"exact" if exact else "lower"}_v{version}'
    names = [n if exact else n.lower() for n in CLASSES]
    fold = {n: (n if exact else n.lower()) for n in CLASSES}
    if FIXTURE:
        names = [n for n in names if n not in dropped_classes(version)]
    dot = lambda p: lambda n: level0(p) + push(n) + GET_MEMBER
    # clips that say what their own name leads to
    leaf = define_sprite(1, [b'', do_action(call('kinds', concat('own ', get_var('_name')), get_var('_name') + GET_VARIABLE,
                                                 get_var('_target') + GET_VARIABLE) + STOP)])
    empty = define_sprite(2, [b''])
    inside = b''.join(place_object2(i + 1, 2, n, 0, 0) for i, n in enumerate(names))
    c = define_sprite(3, [inside, b'', b'', do_action(kinds('clip', names, dot('c')) + STOP)])           # has such children itself
    e = define_sprite(4, [b'', b'', b'', b'', do_action(kinds('empty', names, dot('e')) + STOP)])       # only its parent has
    setup = KINDS + obj('o') + b''.join(set_member(level0('o'), n, 'text') for n in names)
    setup += function('fun', [], kinds('fun', names, dot(''))) + function('meth', [], kinds('meth', names, dot('c')))
    setup += set_member(level0('c'), 'meth', get_var('meth')) + set_member(level0('e'), 'meth', get_var('meth'))
    f0 = b''.join(place_object2(i + 1, 1, n, 0, 0) for i, n in enumerate(names))
    f0 += place_object2(201, 3, 'c', 0, 0) + place_object2(202, 4, 'e', 0, 0) + do_action(setup)
    frames = [f0] + [b''] * 6
    frames.append(do_action(kinds('root', names, dot(''))))
    frames.append(do_action(push(0, 'fun') + CALL_FUNCTION + POP + call_method(level0('c'), 'meth') + call_method(level0('e'), 'meth')))
    frames.append(do_action(with_(level0('c'), kinds('withc', names, dot('c'))) + with_(level0('e'), kinds('withe', names, dot('e')))
                            + with_(level0('o'), kinds('witho', names, dot('o')))))
    frames.append(do_action(push('/c') + SET_TARGET2 + kinds('tellc', names, dot('c')) + push('/e') + SET_TARGET2
                            + kinds('telle', names, dot('e')) + _rec(0x8B, b'\0')))
    called = lambda n: push('5', 1, n) + CALL_FUNCTION
    made = lambda n: push(0, n) + NEW_OBJECT
    frames.append(do_action(b''.join(call('kinds', 'call ' + fold[n], called(fold[n]), called(n)) for n in CALLED)
                            + b''.join(call('kinds', 'new ' + fold[n], made(fold[n]), made(n)) for n in CONSTRUCTED)))
    # without the class
    frames.append(do_action(b''.join(get_var('_global') + push(n) + DELETE + POP for n in CLASSES if n != 'Plain')
                            + kinds('rootdel', names, lambda n: get_var('_global') + push(n) + GET_MEMBER)
                            + push('/c') + SET_TARGET2 + kinds('celldel', names, dot('c')) + push('/e') + SET_TARGET2
                            + kinds('emptydel', names, dot('e')) + _rec(0x8B, b'\0') + trace_str('end') + STOP))
    write_movie(d, version, frames, leaf + empty + c + e)


def var_movie(out, version):
    d = out / f'avm1_names_var_v{version}'
    low = [n.lower() for n in CLASSES if n not in ('this', 'super')]
    dot = lambda p: lambda n: level0(p) + push(n) + GET_MEMBER
    glob = lambda n: get_var('_global') + push(n) + GET_MEMBER
    write = lambda ns: b''.join(set_var(n, 5) for n in ns)
    clip = define_sprite(2, [b'', do_action(write(low)), do_action(kinds('clip', low, dot('c'))),
                             do_action(kinds('clipglobal', low, glob) + STOP)])
    e = define_sprite(3, [b'', b'', b'', b'', do_action(kinds('empty', low, dot('e')) + STOP)])
    frames = [place_object2(1, 2, 'c', 0, 0) + place_object2(2, 3, 'e', 0, 0) + do_action(KINDS)] + [b''] * 6
    frames.append(do_action(write(low) + kinds('root', low, dot('')) + kinds('rootglobal', low, glob)))
    # `delete number` twice: the variable, then the class?
    dele = lambda n: push(n) + DELETE2
    frames.append(do_action(b''.join(call('show', 'delete ' + n, dele(n)) + call('kinds', 'deleted ' + n, get_var(n), glob(n))
                                     for n in low)))
    frames.append(do_action(b''.join(call('show', 'again ' + n, dele(n)) + call('kinds', 'gone ' + n, get_var(n), glob(n))
                                     for n in low if n not in ('asbroadcaster',) and not (FIXTURE and left_out('var', version, 'again ' + n))) + trace_str('end') + STOP))
    frames[0] += do_action(function('show', ['t', 'x'], trace_expr(get_var('t'), ' ', get_var('x') + TYPEOF, ' ', get_var('x'))))
    write_movie(d, version, frames, define_sprite(1, [b'']) + clip + e)


def numbered():
    """The names with a last part of their own: "a.b.v" is "a.b.v37"."""
    return [(i, n[:-1] + f'v{i}') for i, n in enumerate(NAMES) if n.endswith('v') and n != ':::v'] + [(900, 'v900.'), (901, 'v901:'), (902, 'v902/')]


def scan(label):
    """List every key v<number> of every object, in the order of the numbers."""
    code = b''
    for i, n in numbered():
        code += call('where', f'{label} "{n}"', f'v{i}')
    return code


WHERE = function('where', ['t', 'k'], local('s', '') + b''.join(
    local('h', level0(p)) + when(is_kind(get_var('h'), 'undefined') + NOT, when(is_kind(member('h', get_var('k')), 'undefined') + NOT,
         add('s', ' ' + n + '=', member('h', get_var('k'))))) for n, p in HOLDERS) + trace_expr(get_var('t'), ' ->', get_var('s')))


def basics():
    c = define_sprite(3, [place_object2(1, 2, 'a', 0, 0) + do_action(STOP), b''])
    place = place_object2(1, 3, 'c', 0, 0) + place_object2(2, 2, 'a', 0, 0) + place_object2(3, 1, 'l', 0, 0)
    return tree(1) + c, place, obj('o') + obj('o.p') + obj('c.o')


def load_movie(out, version):
    d = out / f'avm1_names_load_v{version}'
    defs, place, objs = basics()
    frames = [place + do_action(objs + WHERE)] + [b''] * 2
    for f, target in (('one.txt', 'c'), ('two.txt', '')):
        frames.append(do_action(push(f, target or '/') + _rec(0x9A, b'\xc0')))        # loadVariables(f, target)
        frames += [b''] * 15
        frames.append(do_action(scan('load ' + (target or 'root')) + b''.join(
            level0(p) + push(f'v{i}') + DELETE + POP for i, _ in numbered() for _, p in HOLDERS)))
    frames.append(do_action(trace_str('end') + STOP))
    write_movie(d, version, frames, defs)
    for f in ('one.txt', 'two.txt'):
        (d / f).write_text('first=1&' + '&'.join(f'{n}=N{i}' for i, n in numbered()) + '&last=1')


def field_movie(out, version):
    d = out / f'avm1_names_field_v{version}'
    defs, place, objs = basics()
    frames = [place + do_action(objs + WHERE)]
    for ctx in ('c', ''):
        make, read, write = b'', b'', b''
        for i, n in numbered():
            if FIXTURE and left_out('field', version, f'"{n}"'):
                continue
            f = f'{ctx or "r"}t{i}'
            make += b''.join(set_member(level0(p), f'v{i}', lab) for lab, p in HOLDERS)
            make += call_method(level0(ctx), 'createTextField', f, 1000 + i, 0, 0, 50, 20)
            make += set_member(level0(ctx) + push(f) + GET_MEMBER, 'variable', n)
            field = level0(ctx) + push(f) + GET_MEMBER
            read += trace_expr(f'field {ctx or "root"} "{n}" shows ', field + push('text') + GET_MEMBER)
            write += set_member(field, 'text', 'N')
            write += call('where', f'field {ctx or "root"} "{n}" written', f'v{i}')
        frames += [do_action(make), do_action(read), do_action(write)]
    frames.append(do_action(trace_str('end') + STOP))
    write_movie(d, version, frames, defs)


def try_write(ctx, name, probe=None):
    """SetVariable `name`, then what GetVariable `name` gives, what `probe` (code) gives, and Delete2 `name`."""
    q = f'{ctx} "{name}" '
    one = lambda what, code: call('show', q + what, code)
    out = one('before', get_var(name)) + push(name, 'N') + SET_VARIABLE + one('after', get_var(name))
    if probe:
        out += one('object', probe)
    return out + one('delete', push(name) + DELETE2) + one('gone', get_var(name))


def more_movie(out, version):
    """What the first movies left open: objects that are local to a function, inherited and built-in properties, arrays,
    functions and classes on the path, two `with`, functions and constructors called by a path, clips made by scripts."""
    d = out / f'avm1_names_more_v{version}'
    new = lambda *keys: b''.join(push(k, 'old') for k in keys) + push(len(keys)) + INIT_OBJECT
    show = function('show', ['t', 'x'], trace_expr(get_var('t'), ' ', get_var('x') + TYPEOF, ' ', get_var('x')))
    ret = b'\x3e'
    setup = show + set_var('o', new('v')) + set_member(get_var('o'), 'p', new('v')) + set_member(level0('c'), 'v', 'old')
    setup += set_member(level0('c'), 'o', new('v')) + set_member(level0('c.o'), 'only', new('v'))
    say = lambda s: function('', [], push(s) + ret)
    # local objects, with the property and without
    body = local('q', new('v')) + try_write('local', 'q.v', get_path('q', 'v')) + try_write('local', 'q.w', get_path('q', 'w'))
    body += try_write('local', 'q:w', get_path('q', 'w'))
    if not FIXTURE:
        body += try_write('local', 'arguments.length') + try_write('local', 'arguments.0') + try_write('local', 'arguments.new')
    body += function('inner', [], try_write('inner', 'q.v', get_path('q', 'v'))
                                                           + try_write('inner', 'q.w', get_path('q', 'w'))) + push(0, 'inner') + CALL_FUNCTION + POP
    frame1 = setup + function('f', ['x'], body) + push('arg', 1, 'f') + CALL_FUNCTION + POP
    # with
    frame1 += with_(level0('o'), try_write('with', 'p.v', get_path('o', 'p', 'v')) + try_write('with', 'p.w', get_path('o', 'p', 'w')))
    frame1 += with_(level0('c'), with_(level0('o'), try_write('two', 'o.v', level0('c.o') + push('v') + GET_MEMBER)
                                       + try_write('two', 'o.only.v', level0('c.o.only') + push('v') + GET_MEMBER)
                                       + try_write('two', 'o.w', level0('c.o') + push('w') + GET_MEMBER)
                                       + try_write('two', 'this.o.w')))
    # `this` with inherited and built-in properties
    frame2 = function('K', [], b'') + set_member(get_path('K', 'prototype'), 'v', 'inherited')
    frame2 += function('m', [], try_write('inherited', 'this.v', get_path('k', 'v')) + try_write('inherited', 'this.w', get_path('k', 'w')))
    frame2 += set_member(get_path('K', 'prototype'), 'm', get_var('m')) + set_var('k', push(0, 'K') + NEW_OBJECT) + call_method(get_var('k'), 'm')
    frame2 += try_write('path', 'k.v', get_path('k', 'v'))
    for n in ('this._x', 'this:_x', '_root._x', 'c._alpha', 'c:_x'):
        frame2 += push(n, 7) + SET_VARIABLE + call('show', f'built-in "{n}"', get_var(n)) + push(n, 100) + SET_VARIABLE
    frame2 += push('this._name', 'other') + SET_VARIABLE + call('show', 'built-in "this._name"', get_var('this._name'))
    frame2 += function('get', [], push('got') + ret) + function('put', ['x'], trace_expr('put ', get_var('x')))
    if not (FIXTURE and version < 6):
        frame2 += call_method(get_var('o'), 'addProperty', 'virtual', get_var('get'), get_var('put')) + try_write('virtual', 'o.virtual')
    # arrays, functions, classes
    frame3 = set_var('list', push('b', 'a', 2) + b'\x42') + set_var('num', 5)
    for n in ('list.0', 'list.1', 'list:5', 'list.length', 'show.v', 'K.v', 'Number.v', 'Math.v', 'Number.prototype.v', '_global.v', '_global.Number.v',
              'num.v', 'num.toString', 'c.gotoAndStop', 'this.gotoAndStop', 'gotoAndStop.v', 'undefined.v', 'null.v', 'true.v', '_root', '_root:', 'c', 'c/'):
        if FIXTURE and n == 'list.length':
            continue
        if n not in ('_root', '_root:', 'c', 'c/'):
            frame3 += try_write('kind', n)
        else:
            frame3 += call('show', f'kind "{n}"', get_var(n))
    # call and new by path
    for path in ('', 'c', 'c.a', 'o'):
        holder = level0(path)
        frame3 += holder + push('who') + function('', [], push(path or 'root') + ret) + SET_MEMBER
        frame3 += holder + push('self') + function('', [], push('this') + GET_VARIABLE + ret) + SET_MEMBER
        frame3 += holder + push('Made') + function('', [], set_member(get_var('this'), 'by', path or 'root')) + SET_MEMBER
    for n in ('who', 'this.who', ':who', '/:who', '/who', 'c.who', 'c:who', 'c/:who', 'c.a.who', 'c/a:who', 'o.who', 'o:who', '_root.who', '_level0:who',
              'zz.who', '.who', 'who.', 'this:who', '../:who', '_parent.who'):
        own = n.replace('who', 'self')
        cls = n.replace('who', 'Made')
        shown = lambda t, code: b'' if FIXTURE and t.startswith(more_dropped(version)) else call('show', t, code)
        calls = lambda ctx: (shown(f'{ctx} call "{n}"', push(0, n) + CALL_FUNCTION) + shown(f'{ctx} call "{own}"', push(0, own) + CALL_FUNCTION)
                             + set_var('made', push(0, cls) + NEW_OBJECT) + shown(f'{ctx} new "{cls}"', get_path('made', 'by')))
        frame3 += calls('root') + push('/c') + SET_TARGET2 + calls('tell') + _rec(0x8B, b'\0')
    # clips made by scripts, a text field and a button name; a variable beside a clip; Delete of nothing
    frame4 = b''
    for i, n in enumerate(('number', 'math', 'escape', 'plain')):
        root = get_var('_root')
        frame4 += call('show', f'none "{n}"', get_var(n)) + call_method(root, 'createEmptyMovieClip', n, 50 + i) + call('show', f'made "{n}"', get_var(n))
        frame4 += call_method(root, 'attachMovie', 'lib', n, 50 + i) + call('show', f'attached "{n}"', get_var(n))
        frame4 += set_var(n, 'variable') + call('show', f'variable "{n}"', get_var(n)) + call('show', f'member "{n}"', get_path('_root', n))
        frame4 += call('show', f'delete "{n}"', push(n) + DELETE2) + call('show', f'left "{n}"', get_var(n))
        frame4 += call_method(get_path('_root', n), 'removeMovieClip') + call('show', f'removed "{n}"', get_var(n))
        frame4 += call_method(root, 'createTextField', n, 50 + i, 0, 0, 10, 10) + call('show', f'field "{n}"', get_var(n) + TYPEOF)
        frame4 += call('show', f'delete field "{n}"', push(n) + DELETE2) + call('show', f'left field "{n}"', get_var(n) + TYPEOF)
    frame4 += set_var('n5', 1) + call('show', 'delete undefined.n5', get_var('nothing') + push('n5') + DELETE) + call('show', 'n5', get_var('n5'))
    frame4 += trace_str('end') + STOP
    a = define_sprite(1, [b''])
    c = define_sprite(2, [place_object2(1, 1, 'a', 0, 0)])
    lib = tag(56, struct.pack('<HH', 1, 1) + b'lib\0')
    frames = [place_object2(1, 2, 'c', 0, 0) + do_action(frame1), do_action(frame2), do_action(frame3), do_action(frame4)]
    write_movie(d, version, frames, a + c + lib)


ROWS = {'path': (5, 6, 7), 'lower': (5, 6, 8), 'exact': (6, 8), 'var': (5, 6, 8), 'more': (5, 6, 8), 'load': (8,), 'field': (8,)}


def fixtures(out, captures):
    global FIXTURE
    FIXTURE = True
    make = {'path': path_movie, 'lower': lambda o, v: class_movie(o, v, False), 'exact': lambda o, v: class_movie(o, v, True),
            'var': var_movie, 'more': more_movie, 'load': load_movie, 'field': field_movie}
    for kind, versions in ROWS.items():
        for v in versions:
            make[kind](out, v)
            name = f'avm1_names_{kind}_v{v}'
            keep, held = [], []
            for line in (captures / f'{name}.txt').read_text().splitlines():
                if line.startswith('Parameters of primitive'):      # belongs to the line after it
                    held += [line] if kind != 'field' else []
                    continue
                if not left_out(kind, v, line):
                    keep += held + [line]
                held = []
            (out / name / 'output.txt').write_text('\n'.join(keep) + '\n')


def main():
    if sys.argv[1] == '--fixtures':
        return fixtures(pathlib.Path(sys.argv[2]), pathlib.Path(sys.argv[3]))
    out = pathlib.Path(sys.argv[1])
    for v in VERSIONS:
        more_movie(out, v)
        path_movie(out, v)
        class_movie(out, v, False)
        class_movie(out, v, True)
        var_movie(out, v)
        load_movie(out, v)
        if v >= 6:
            field_movie(out, v)


if __name__ == '__main__':
    main()
