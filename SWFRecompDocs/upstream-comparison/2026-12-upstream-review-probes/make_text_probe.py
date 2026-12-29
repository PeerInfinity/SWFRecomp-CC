"""AVM1 probe for Flash Player 32: scope, createTextField, TextFormat. Usage: make_text_probe.py <dir with avm1asm.py> <out dir>"""
import sys,struct,os
sys.path.insert(0,sys.argv[1])
from avm1asm import *
T=trace_concat; DL2=op(0x41); DL=op(0x3C); PO=op(0x17)
def func(name,body): 
    p=name.encode()+b'\0'+struct.pack('<HH',0,len(body)); return bytes([0x9B])+struct.pack('<H',len(p))+p+body
def call0(n): return push(0,n)+op(0x3D)+PO
def mk(v):
    f=( func('f',push('xx')+DL2+push('xx',5)+SETVAR+T('in f xx=',get('xx')))+call0('f')
      +T('A after f: typeof xx=',typeof_('xx'))
      +push('yy',7)+SETVAR+T('B _root.yy=',get('_root.yy'))
      +push('zz',1)+SETVAR+func('g',push('zz')+DL2+T('C in g after var zz: typeof zz=',typeof_('zz')))+call0('g')
      +push('r')+push(10,10,100,100,1,'tf',6)[:0]+push(100,300,10,10,1,'tf',6)+push('this')+GETVAR+push('createTextField')+CALLM+SETVAR
      +T('D typeof ret=',typeof_('r'),' typeof tf=',typeof_('tf'))
      +get('tf')+push('text',42)+SETMEM+T('E text=',get('tf.text'),' ',get('tf.text')+TYPEOF)
      +push('tx')+push(0,'TextFormat')+NEWOBJ+SETVAR
      +T('F new TextFormat: color=',get('tx.color'),' ',get('tx.color')+TYPEOF,' size=',get('tx.size'),' ',get('tx.size')+TYPEOF,' font=',get('tx.font'),' ',get('tx.font')+TYPEOF,' align=',get('tx.align'))
      +push('ty')+push(0x112233,20,'Arial',3,'TextFormat')+NEWOBJ+SETVAR
      +T('G ctor args: font=',get('ty.font'),' size=',get('ty.size'),' color=',get('ty.color'))
      +get('tf')+push('textColor',0xFF0000)+SETMEM
      +get('tx')+push('size',30)+SETMEM
      +get('tx')+push(1)+get('tf')+push('setNewTextFormat')+CALLM+PO
      +T('H setNewTextFormat({size:30 only}): textColor=',get('tf.textColor'),' newfmt.color=',push(0)+get('tf')+push('getNewTextFormat')+CALLM+push('color')+GETMEM,' newfmt.size=',push(0)+get('tf')+push('getNewTextFormat')+CALLM+push('size')+GETMEM)
      +get('tf')+push('_x',55)+SETMEM+T('I _x=',get('tf._x'),' _width=',get('tf._width'),' _height=',get('tf._height'))
      +T('J new TextField: ',push(0,'TextField')+NEWOBJ+TYPEOF)+push('q')+push(1)+op(0x3E)[:0]+SETVAR+T('done')+STOP)
    return swf(v,b'',[doaction(f)])
for v in (6,7,8):
    d=os.path.join(sys.argv[2],'v%d'%v); os.makedirs(d,exist_ok=True); open(d+'/test.swf','wb').write(mk(v)); open(d+'/test.toml','w').write('num_frames = 1\n'); open(d+'/output.txt','w').write('')
