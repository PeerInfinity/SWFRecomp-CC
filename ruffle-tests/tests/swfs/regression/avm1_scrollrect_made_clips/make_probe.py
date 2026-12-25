#!/usr/bin/env python3
"""scrollRect on clips that a script made, at quality LOW. Six rows show the same picture (a
blue box of 60 x 50 px with a red one of 12 x 14 in it, cropped to 37 x 26 at (5, 6)), so
each row should look like row 0. Columns: 0, 30, 100, 225 degrees, and 0 and 45 scaled 1.5 x 0.75.
  row 0  a clip of the timeline
  row 1  attachMovie, the scrollRect on the clip
  row 2  createEmptyMovieClip, drawn with beginFill / lineTo
  row 3  an empty holder with the scrollRect, the picture attached inside it
  row 4  an empty holder with the scrollRect, a drawn clip inside it
  row 5  attachMovie, the scrollRect on the clip; one more is hidden below it (not cropped, _visible = false)
Then trace: the scrollRect read back, _width / _height, getBounds(_root), and hitTest at a point
inside the crop, one in the box but outside the crop, and one far away, for rows 0 to 2 of column 0.
Run from the root of SWFRecomp-CC."""
import pathlib
import sys

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
import avm1asm as a

NEW_METHOD = a._rec(0x53)
COLS = [(0, 100, 100), (30, 100, 100), (100, 100, 100), (225, 100, 100), (0, 150, 75), (45, 150, 75)]


def num(v):
    return a.push(float(v))


def call(obj, method, *args):
    return a.call_method(a.get_path('_root', *obj), method, *args)


def place(obj, r, c):
    ang, sx, sy = COLS[c]
    clip = a.get_path('_root', *obj)
    code = b''
    for prop, v in (('_x', 70 + 110 * c), ('_y', 60 + 110 * r), ('_xscale', sx), ('_yscale', sy), ('_rotation', ang)):
        code += a.set_member(clip, prop, num(v))
    return code + scroll(clip)


def scroll(clip):
    rect = (a.push(26.0, 37.0, 6.0, 5.0, 4) + a.get_path('flash', 'geom') + a.push('Rectangle') + NEW_METHOD)
    return a.set_member(clip, 'scrollRect', rect)


def box(obj, x, y, w, h, rgb):
    code = call(obj, 'beginFill', num(rgb), num(100)) + call(obj, 'moveTo', num(x), num(y))
    for px, py in ((x + w, y), (x + w, y + h), (x, y + h), (x, y)):
        code += call(obj, 'lineTo', num(px), num(py))
    return code + call(obj, 'endFill')


def draw(obj):
    return box(obj, 0, 0, 60, 50, 0x0066CC) + box(obj, 20, 12, 12, 14, 0xCC0000)


def export(char_id, name):
    return a.tag(56, (1).to_bytes(2, 'little') + char_id.to_bytes(2, 'little') + name.encode() + b'\0')


prefix = a.define_shape_rect(1, 60, 50, (0, 102, 204)) + a.define_shape_rect(2, 12, 14, (204, 0, 0))
prefix += a.define_sprite(3, [a.place_object2(1, 1, tx=0, ty=0) + a.place_object2(2, 2, tx=20 * 20, ty=12 * 20)])
prefix += export(3, 'pic')
frame = b''.join(a.place_object2(10 + c, 3, name='r0c%d' % c, tx=0, ty=0) for c in range(6))
script = a.push('_quality', 'LOW') + a.SET_VARIABLE
depth = 100
for c in range(6):
    script += place(('r0c%d' % c,), 0, c)
    for r in range(1, 6):
        n = 'r%dc%d' % (r, c)
        depth += 1
        if r in (1, 5):
            script += call((), 'attachMovie', a.push('pic'), a.push(n), num(depth))
        else:
            script += call((), 'createEmptyMovieClip', a.push(n), num(depth))
        if r == 2:
            script += draw((n,))
        if r == 3:
            script += call((n,), 'attachMovie', a.push('pic'), a.push('in'), num(1))
        if r == 4:
            script += call((n,), 'createEmptyMovieClip', a.push('in'), num(1)) + draw((n, 'in'))
        script += place((n,), r, c)
script += call((), 'attachMovie', a.push('pic'), a.push('hid'), num(99)) + a.set_member(a.get_path('_root', 'hid'), '_visible', a.push(False))
for r in range(3):
    n = 'r%dc0' % r
    y = 60 + 110 * r
    clip = a.get_path('_root', n)
    script += a.trace_expr(a.push(n + ' '), a.get_path('_root', n, 'scrollRect'), a.push(' size '), a.get_path('_root', n, '_width'),
                           a.push(' x '), a.get_path('_root', n, '_height'))
    parts = [a.push(n + ' bounds')]
    script += a.set_var('b', a.call_method(clip, 'getBounds', a.get_path('_root'), discard=False))
    for k in ('xMin', 'yMin', 'xMax', 'yMax'):
        parts += [a.push(' '), a.get_path('b', k)]
    script += a.trace_expr(*parts)
    parts = [a.push(n + ' hit')]
    for px, py in ((75, y + 5), (110, y + 5), (69, y - 3), (300, y + 5)):
        for shape in (False, True):
            parts += [a.push(' '), a.call_method(clip, 'hitTest', num(px), num(py), a.push(shape), discard=False)]
    script += a.trace_expr(*parts)
a.swf_file(HERE / 'test.swf', [frame + a.do_action(script), b''], w=680, h=660, prefix=prefix)
