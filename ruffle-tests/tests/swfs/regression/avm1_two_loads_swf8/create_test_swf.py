#!/usr/bin/env python3
"""Writes test.swf of avm1_two_loads_swf6, _swf7 and _swf8: two overlapping loads of different files on one XML and
one LoadVars. Prints every onLoad with what it finds. The goldens are Flash Player 32 captures."""
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))
from avm1asm import STOP, SET_MEMBER, TRACE, call_method, concat, do_action, get_path, get_var, push, swf_file  # noqa: E402

NEW_OBJECT = b'\x40'


def function(params, body):
    """Anonymous DefineFunction (type 1), left on the stack."""
    p = b'\0' + struct.pack('<H', len(params)) + b''.join(x.encode() + b'\0' for x in params)
    p += struct.pack('<H', len(body))
    return b'\x9B' + struct.pack('<H', len(p)) + p + body


def new(name, *arg_code):
    return b''.join(reversed(arg_code)) + push(len(arg_code), name) + NEW_OBJECT


def set_new(var, value_code):
    return push(var) + value_code + b'\x1D'


def handler(obj, name, params, body):
    return get_var(obj) + push(name) + function(params, body) + SET_MEMBER


def two_loads(version):
    b = b''
    b += set_new('x', new('XML'))
    b += handler('x', 'onLoad', ['ok'],
                 concat('XML onLoad ', get_var('ok'), ' doc=', call_method(get_var('x'), 'toString', discard=False))
                 + TRACE)
    b += call_method(get_var('x'), 'load', push('a.xml')) + call_method(get_var('x'), 'load', push('b.xml'))
    b += set_new('v', new('LoadVars'))
    b += handler('v', 'onLoad', ['ok'],
                 concat('LoadVars onLoad ', get_var('ok'), ' a=', get_path('v', 'a'), ' b=', get_path('v', 'b'))
                 + TRACE)
    b += call_method(get_var('v'), 'load', push('a.txt')) + call_method(get_var('v'), 'load', push('b.txt'))
    b += push('loads issued') + TRACE
    swf_file(HERE.parent / f'avm1_two_loads_swf{version}' / 'test.swf', [do_action(b)] + [b''] * 28 + [do_action(STOP)],
             version=version, frame_rate=24)


for v in (6, 7, 8):
    two_loads(v)
