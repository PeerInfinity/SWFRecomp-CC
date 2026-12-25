#!/usr/bin/env python3
"""AVM1 BitmapData.draw(bitmap, null, null, blendMode) and draw(clip, ...), read with
getPixel32: 11 modes over 6 x 6 alphas, then modes given as numbers and unknown names.
The colours are those of avm2_blend_alpha. Usage: create_test_swf.py [out.swf]"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "_lib"))
from avm1asm import (CALL_METHOD, GET_MEMBER, _rec, call_method, concat, do_action, get_var, push,  # noqa: E402
                     set_var, swf_file, trace_expr)

MODES = ['normal', 'multiply', 'screen', 'lighten', 'darken', 'difference', 'add', 'subtract', 'invert', 'overlay', 'hardlight']
ALPHAS = [0x01, 0x55, 0x80, 0xc8, 0xfe, 0xff]
NEW_METHOD = _rec(0x53)


def bitmap(var, argb, transparent=True):
    args = b''.join(push(v) for v in (float(argb), transparent, 1, 1))
    return set_var(var, args + push(4) + get_var('disp') + push('BitmapData') + NEW_METHOD)


def draw(source, mode, matrix=True):
    """d.draw(source, new Matrix(), null, mode); with null for the matrix nothing is drawn"""
    return push(mode, None) + (get_var('m') if matrix else push(None)) + get_var(source) + push(4) + get_var('d') + push('draw') + CALL_METHOD + _rec(0x17)


def pixel():
    n = call_method(get_var('d'), 'getPixel32', 0, 0, discard=False)
    return push(16, 1) + n + push('toString') + CALL_METHOD


def line(label, source, mode, da, transparent=True, matrix=True):
    code = set_var('line', label + ':')
    for sa in ALPHAS:
        code += bitmap('d', da << 24 | 0xff4080, transparent)
        if source == 's':
            code += bitmap('s', sa << 24 | 0xeeaa22)
        else:                                          # a clip holding one rectangle of the alpha
            code += call_method(get_var('c'), 'clear')
            code += call_method(get_var('c'), 'beginFill', 0xeeaa22, sa * 100.0 / 255)
            for i, (x, y) in enumerate(((0, 0), (4, 0), (4, 4), (0, 4), (0, 0))):
                code += call_method(get_var('c'), 'lineTo' if i else 'moveTo', x, y)
            code += call_method(get_var('c'), 'endFill')
        code += draw(source, mode, matrix) + set_var('line', concat(get_var('line'), ' ', pixel()))
    return do_action(code + trace_expr(get_var('line')))


out = do_action(set_var('disp', get_var('flash') + push('display') + GET_MEMBER)
                + set_var('m', push(0) + get_var('flash') + push('geom') + GET_MEMBER + push('Matrix') + NEW_METHOD)
                + call_method(get_var('_root'), 'createEmptyMovieClip', 'c', 1))
for m in MODES:
    for a in ALPHAS:
        out += line(f'{m} {a:x}', 's', m, a)
    out += line(f'{m} opaque', 's', m, 0xff, False)
    out += line(f'{m} clip 80', 'c', m, 0x80)
    out += line(f'{m} clip opaque', 'c', m, 0xff, False)
for m in (0, 1, 2, 3, 8, 14, 15, 'layer', 'alpha', 'erase', 'MULTIPLY', 'nonsense'):
    out += line(f'mode {m}', 's', m, 0x80) + line(f'mode {m} clip', 'c', m, 0x80)
out += line('null matrix', 's', 'normal', 0x80, matrix=False) + line('null matrix clip', 'c', 'multiply', 0x80, matrix=False)
swf_file(Path(sys.argv[1]) if len(sys.argv) > 1 else HERE / 'test.swf', [out], w=100, h=100)
