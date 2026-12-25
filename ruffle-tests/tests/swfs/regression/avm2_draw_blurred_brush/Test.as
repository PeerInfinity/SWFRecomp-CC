package {
	import flash.display.*;
	import flash.filters.BlurFilter;
	import flash.geom.Matrix;
	// A radial-gradient disc, plain and blurred five ways, through BitmapData.draw with stage.quality set
	// to "low" and "high" at run time. Each 34 x 34 result is shown twice, opaque: its colour, then its
	// alpha as grey. Rows: low colour, low alpha, high colour, high alpha.
	public class Test extends Sprite {
		public function Test() {
			var row:int = 0;
			for each (var q:String in ["low", "high"]) {
				stage.quality = q;
				var col:int = 0;
				for each (var c:Array in [[0, 1], [2, 3], [4, 1], [4, 3], [5, 3], [7.5, 2]]) {
					var s:Sprite = new Sprite(), m:Matrix = new Matrix();
					m.createGradientBox(20, 20, 0, -10, -10);
					s.graphics.beginGradientFill(GradientType.RADIAL, [0xffffff, 0x0000ff], [1, 0], [0, 255], m);
					s.graphics.drawCircle(0, 0, 10); s.graphics.endFill();
					if (c[0] > 0) s.filters = [new BlurFilter(c[0], c[0], c[1])];
					var b:BitmapData = new BitmapData(34, 34, true, 0);
					b.draw(s, new Matrix(1, 0, 0, 1, 17, 17));
					var rgb:BitmapData = new BitmapData(34, 34, false, 0), a:BitmapData = new BitmapData(34, 34, false, 0);
					for (var y:int = 0; y < 34; y++) for (var x:int = 0; x < 34; x++) {
						var p:uint = b.getPixel32(x, y);
						rgb.setPixel(x, y, p);
						a.setPixel(x, y, (p >>> 24) * 0x010101);
					}
					show(rgb, col * 34, row * 34);
					show(a, col * 34, row * 34 + 34);
					col++;
				}
				row += 2;
			}
			trace("ok");
		}
		private function show(d:BitmapData, x:int, y:int):void {
			var b:Bitmap = new Bitmap(d);
			b.x = x; b.y = y;
			addChild(b);
		}
	}
}
