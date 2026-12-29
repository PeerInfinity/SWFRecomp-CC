"""Where Flash draws text field text. Usage: make_text_position_probe.py <regression dir> <out dir> [swf version]
Font A: ascent 768, descent 256, leading 128 (em 1024). Font B: the same glyph, ascent 1024, descent 512.
Glyph "I": filled box x 128..384, y -640..0 (baseline at 0), advance 512.
At size 32, 1 px = 32 em units: box 8x20 px, 4 px from the pen; advance 16. At size 20: box 5x12.5 px, 2.5 from the pen."""
import sys,struct,os
sys.path[:0]=[sys.argv[1]+'/avm1_edittext_placed_cxform',sys.argv[1]+'/avm1_set_new_text_format_instance']
import create_test_swf as b
from avm1asm import *
V=int(sys.argv[3]) if len(sys.argv)>3 else 8
def font(fid,name,asc,desc,lead):
    w=b.BW(); w.u(1,4); w.u(0,4)
    for v in (0,0,0,1,0,1): w.u(v,1)
    n=b.nbits_s(128,-640); w.u(n,5); w.sb(128,n); w.sb(-640,n); w.u(1,1)
    for dx,dy in ((256,0),(0,640),(-256,0),(0,-640)):
        n=b.nbits_s(dx,dy); w.u(3,2); w.u(n-2,4); w.u(0,1); w.u(1 if dy else 0,1); w.sb(dy or dx,n)
    w.u(0,6); g=w.bytes()
    d=struct.pack('<H',fid)+bytes([0x80,1,len(name)])+name+struct.pack('<HHH',1,4,4+len(g))+g+b'I'
    return b.tag(48,d+struct.pack('<HHhh',asc,desc,lead,512)+b.rect(128,384,-640,0)+struct.pack('<H',0))
code=b''
def field(n,x,y,w,h,text,size,font='FA',fmt={},props={},runs=()):
    global code
    code+=callm('_root','createTextField',n,DEPTH[0],x,y,w,h); DEPTH[0]+=1
    f=dict(size=size,font=font,**fmt)
    code+=push('t',0,'TextFormat')+NEWOBJ+SETVAR
    for k,v in f.items(): code+=get('t')+push(k,v)+SETMEM
    for k,v in dict(embedFonts=True,multiline=True,selectable=False,**props).items(): code+=get(n)+push(k,v)+SETMEM
    code+=callm(n,'setNewTextFormat')[:0]+get('t')+push(1)+get(n)+push('setNewTextFormat')+CALLM+POP
    code+=get(n)+push('text',text)+SETMEM
    for i,j,sz in runs:
        code+=push('t',0,'TextFormat')+NEWOBJ+SETVAR+get('t')+push('size',sz)+SETMEM
        code+=get('t')+push(j,i,3)+get(n)+push('setTextFormat')+CALLM+POP
    global tr
    tr+=trace_concat(n,' x=',get(n+'._x'),' y=',get(n+'._y'),' w=',get(n+'._width'),' h=',get(n+'._height'),' textWidth=',get(n+'.textWidth'),' textHeight=',get(n+'.textHeight'))
DEPTH=[10]; tr=b''
field('a_size20',0,0,90,90,'II',20)
field('b_size32',100,0,90,90,'II',32)
field('c_lines',200,0,90,90,'I\rI',32)
field('d_leading6',300,0,90,90,'I\rI',32,fmt=dict(leading=6))
field('e_right',0,100,90,90,'I',32,fmt=dict(align='right'))
field('f_center',100,100,90,90,'I',32,fmt=dict(align='center'))
field('g_margin',200,100,90,90,'I\rI',32,fmt=dict(leftMargin=10,indent=5))
field('h_mixed',300,100,90,90,'II',32,runs=((0,1,20),))
field('i_fontB',0,200,90,90,'I',32,font='FB')
field('j_autoleft',100,200,90,90,'I',32,props=dict(autoSize='left'))
field('k_autocenter',200,200,90,90,'I',32,props=dict(autoSize='center'))
field('l_autoright',300,200,90,90,'I',32,props=dict(autoSize='right'))
# DefineEditText with box x -10..80, y -30..60 px, placed at (20,340): does the text start at the box or at the origin?
et=struct.pack('<H',5)+b.rect(-200,1600,-600,1200)+bytes([0x85,0x31])+struct.pack('<HH',1,640)+b'\0\0\0\xff'+bytes([0])+struct.pack('<HHHh',0,0,0,0)+b.s('')+b.s('I')
tr+=trace_concat('m_tag x=',get('m_tag._x'),' y=',get('m_tag._y'),' w=',get('m_tag._width'),' h=',get('m_tag._height'))
tags=[b.tag(9,b'\xff\xff\xff'),font(1,b'FA',768,256,128),font(2,b'FB',1024,512,128),b.tag(37,et),b.place2(1,5,400,6800,name='m_tag'),b.tag(12,code+tr+trace_concat('done')+STOP+b'\0'),b.SHOW,b.tag(0,b'')]
body=b.rect(0,8000,0,8400)+struct.pack('<HH',30<<8,1)+b''.join(tags)
o=sys.argv[2]; os.makedirs(o,exist_ok=True)
open(o+'/test.swf','wb').write(b'FWS'+bytes([V])+struct.pack('<I',8+len(body))+body)
open(o+'/test.toml','w').write('num_ticks = 1\n\n[player_options]\nwith_renderer = { optional = false, quality = "high" }\n'); open(o+'/output.txt','w').write('done\n')
