#!/usr/bin/env python3
"""Writes test.swf: local time to UTC around the two US clock changes of 2025 (AVM1). The golden is Flash Player 32."""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '_lib'))

from avm1asm import *  # noqa: E402,F403
NEW=b'\x40'
def date(*a): return b''.join(push(v) for v in reversed(a))+push(len(a),'Date')+NEW
b=b''
for y,m,d,times in ((2025,2,9,[(1,0),(1,59),(2,0),(2,30),(2,59),(3,0),(3,30),(4,0)]),(2025,10,2,[(0,0),(0,30),(0,59),(1,0),(1,30),(1,59),(2,0),(2,30),(3,0)]),(2025,6,1,[(12,0)]),(2025,0,1,[(12,0)])):
    for h,mi in times:
        b+=push('d')+date(y,m,d,h,mi)+b'\x1D'
        c=lambda n: call_method(get_var('d'),n,discard=False)
        b+=concat(f'{y}-{m+1}-{d} {h}:{mi:02d} -> ',c('getTime'),' local ',c('getHours'),':',c('getMinutes'),' off ',c('getTimezoneOffset'))+TRACE
swf_file(HERE / 'test.swf',[do_action(b)]+[b'']*5+[do_action(STOP)],version=8,frame_rate=24)
