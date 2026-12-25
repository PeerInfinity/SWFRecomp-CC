#!/usr/bin/env python3
"""NetStream events in AVM2: seek, pause, resume, play(null), close(), dispose(), and a seek past the end.

Three streams, one after the other, 30 fps. They make the calls of the probes ns_seek, ns_close and ns_paused_end in
SWFRecomp-CC-history:SWFRecompDocs/plans/session32-fanout-reports/wave-1-captures/w3-avm2-media/ at the same frames,
and output.txt is those three FP32 Linux captures without what we leave out here:
- the frame number, `time` and `bufferLength` of each line: they vary between runs of Flash;
- the lines `next`, which only show `time`; Seek.Complete comes before or after the next frame's from case to case;
- NetStream.Buffer.Full and onMetaData: we send the first Buffer.Full earlier than Flash and none after a seek of a paused
  stream, as the golden of avm2/netstream_seek_flv wants.
Usage: create_test_swf.py [out.swf]   (test_video.flv is the one of avm2/netstream_seek_flv)"""
import sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "_lib"))
from abcasm import Movie  # noqa: E402

FLV = 'test_video.flv'
SEEK = [(15, 'seek', 0.5), (30, 'seek', 1.5), (45, 'seek', 0.5), (60, 'seek', 0),
        (75, 'pause'), (77, 'seek', 2), (90, 'resume')]
CLOSE = [(15, 'play', None), (25, 'resume'), (40, 'play', FLV), (60, 'seek', 99), (75, 'seek', 0),
         (90, 'close'), (95, 'seek', 0), (105, 'play', FLV), (120, 'dispose'),
         (125, 'play', FLV)]
PAUSED_END = [(15, 'pause'), (20, 'seek', 99), (35, 'resume'), (50, 'togglePause'),
              (60, 'togglePause')]

m = Movie(version=15, base='flash.display.MovieClip')
for name, kind in (('nc', None), ('ns', None), ('n', 'int')):
    m.slot(name, kind)


def new(c, cls, *args):
    c.op('findpropstrict', cls)
    for a in args:
        a()
    c.op('constructprop', cls, len(args))


def call(c, method, *args):
    shown = '%s(%s)' % (method, ', '.join(map(str, args)))
    c.trace(shown)
    c.get(0).op('getproperty', 'ns')
    for a in args:
        c.push(a)
    c.op('callpropvoid', method, len(args))
    c.trace('after ' + shown)


def start(c):
    c.get(0)
    new(c, 'flash.net.NetStream', lambda: c.get(0).op('getproperty', 'nc'))
    c.op('setproperty', 'ns')
    c.get(0).op('getproperty', 'ns').get(0).op('setproperty', 'client')
    c.get(0).op('getproperty', 'ns').push('netStatus').get(0).op('getproperty', 'status')
    c.op('callpropvoid', 'addEventListener', 2)
    call(c, 'play', FLV)


f = m.method('status', params=1)
info = lambda k: f.get(1).op('getproperty', 'info').op('getproperty', k)     # noqa: E731
info('code')
f.push('NetStream.Buffer.Full').op('ifeq', 'out')
info('code')
for sep, key in ((' ', 'level'), (' [', 'description')):
    f.push(sep).op('add')
    info(key)
    f.op('add')
f.push(']').op('add').op('coerce_a').set(2).trace(lambda: f.get(2))
f.at('out').op('returnvoid')
m.method('onMetaData', params=1).op('returnvoid')

steps, base = [], 0
for part, length in ((SEEK, 105), (CLOSE, 150), (PAUSED_END, 80)):
    if base:
        steps.append((base, start))
    for at, *what in part:
        steps.append((base + at, lambda c, w=what: call(c, *w)))
    base += length
    steps.append((base - 1, lambda c: (c.trace('done'), c.get(0).op('getproperty', 'ns').op('callpropvoid', 'close', 0))))
t = m.method('tick', params=1)
t.get(0).get(0).op('getproperty', 'n').op('increment_i').op('setproperty', 'n')
for i, (frame, do) in enumerate(steps):
    t.get(0).op('getproperty', 'n').push(frame).op('ifne', 's%d' % i)
    do(t)
    t.at('s%d' % i)
t.op('returnvoid')
c = m.iinit
c.get(0)
new(c, 'flash.net.NetConnection')
c.op('setproperty', 'nc')
c.get(0).op('getproperty', 'nc').push(None).op('callpropvoid', 'connect', 1)
c.get(0).push('enterFrame').get(0).op('getproperty', 'tick').op('callpropvoid', 'addEventListener', 2)
start(c)
m.save(sys.argv[1] if len(sys.argv) > 1 else HERE / 'test.swf')
