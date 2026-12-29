"""DefineText with two records in two fonts. Usage: make_two_font_text.py <regression/avm1_edittext_placed_cxform> <regression/avm1_definetext_matrix/create_test_swf.py> <out.swf>"""
import sys,struct,pathlib
sys.path.insert(0,sys.argv[1]); import create_test_swf as base
exec(open(sys.argv[2]).read().split("def definetext")[0].split("import create_test_swf as base")[1].split("\n",1)[1])
def rec(font,rgb,yoff):
    b=bytes([0x80|8|4|1])+struct.pack('<H',font)+bytes(rgb)+struct.pack('<h',yoff)+struct.pack('<H',1024)+bytes([2])
    w=base.BW()
    for _ in range(2): w.u(0,1); w.sb(500,10)
    return b+w.bytes()
dt=struct.pack('<H',20)+base.rect(-2000,2000,-2000,2000)+matrix(1,0,0,1,200,1000)+bytes([1,10])+rec(1,(255,0,0),0)+rec(2,(0,0,255),1200)+bytes([0])
tags=[base.tag(9,b'\xff\xff\xff'),base.font2(1),base.font2(2),base.tag(11,dt),base.tag(26,bytes([6])+struct.pack('<HH',1,20)+matrix(1,0,0,1,0,0)),base.tag(1,b''),base.tag(0,b'')]
body=base.rect(0,4000,0,3000)+struct.pack('<HH',30<<8,1)+b''.join(tags)
open(sys.argv[3],'wb').write(b'FWS'+bytes([8])+struct.pack('<I',8+len(body))+body)
