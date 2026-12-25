package {
import flash.display.*; import flash.geom.Matrix;
public class Test extends Sprite {
  public function Test() {
    var ws:Array=[20,25,30,40,50,60,70,75,80,90,100,110,120,125,140,150,160,170,180,190,200];
    for each (var q:String in ["high","low"]) {
      stage.quality=q;
      for each (var x0:int in [0,3,10]) for each (var bx:int in [0,7,20]) for each (var w:int in ws) {
        var s:Shape=new Shape(); var m:Matrix=new Matrix(); m.createGradientBox(w,10,0,bx,0);
        s.graphics.beginGradientFill("linear",[0,0xFF],[1,1],[0,255],m);
        s.graphics.drawRect(x0,0,230-x0,4); s.graphics.endFill();
        var bd:BitmapData=new BitmapData(230,4,false,0xFFFFFF); bd.draw(s);
        var o:String="";
        for (var x:int=Math.max(bx,x0);x<bx+w;x++) if (((x-bx)*256)%w==0 && x>bx) o+=" "+x+":"+(int(bd.getPixel(x,1))-int((x-bx)*256/w));
        if(o!="") trace(q+" "+x0+" "+bx+" "+w+o);
      }
    }
  }
}}
