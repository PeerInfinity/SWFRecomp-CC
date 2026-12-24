package { import flash.display.Sprite; public class Test extends Sprite { public function Test() {
 var L:Array=[[2025,2,9,[[1,0],[1,59],[2,0],[2,30],[2,59],[3,0],[3,30],[4,0]]],[2025,10,2,[[0,0],[0,30],[0,59],[1,0],[1,30],[1,59],[2,0],[2,30],[3,0]]],[2025,6,1,[[12,0]]],[2025,0,1,[[12,0]]]];
 for each (var r:Array in L) for each (var t:Array in r[3]) {
  var d:Date=new Date(r[0],r[1],r[2],t[0],t[1]);
  var e:Date=new Date(2025,5,1); e.setFullYear(r[0],r[1],r[2]); e.setHours(t[0],t[1]);
  var p:Number=Date.parse((r[1]+1)+"/"+r[2]+"/"+r[0]+" "+t[0]+":"+(t[1]<10?"0":"")+t[1]+":00");
  trace(r[0]+"-"+(r[1]+1)+"-"+r[2]+" "+t[0]+":"+(t[1]<10?"0":"")+t[1]+" -> "+d.getTime()+" local "+d.getHours()+":"+d.getMinutes()+" off "+d.getTimezoneOffset()+" set "+e.getTime()+" parse "+p);
 } } } }
