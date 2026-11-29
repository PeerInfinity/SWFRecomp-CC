// p4 (2026-11-29): is a point exactly on a shape's edge inside for hitTest(x, y, true)?
// Build: mtasc -cp <mtasc std> -main -header 600:200:30 Test.as -swf test.swf -version 8
class Test {
  static var n = 0;
  static function t(label, c, x, y) {
    trace(label + " (" + x + "," + y + ") shape=" + c.hitTest(x, y, true));
  }
  static function circle(m, cx, cy, r) {
    var k = Math.tan(Math.PI / 8) * r, s = Math.sin(Math.PI / 4) * r;
    m.moveTo(cx + r, cy);
    m.curveTo(cx + r, cy + k, cx + s, cy + s); m.curveTo(cx + k, cy + r, cx, cy + r);
    m.curveTo(cx - k, cy + r, cx - s, cy + s); m.curveTo(cx - r, cy + k, cx - r, cy);
    m.curveTo(cx - r, cy - k, cx - s, cy - s); m.curveTo(cx - k, cy - r, cx, cy - r);
    m.curveTo(cx + k, cy - r, cx + s, cy - s); m.curveTo(cx + r, cy - k, cx + r, cy);
  }
  static function main() {
    var sq = _root.createEmptyMovieClip("sq", 1);
    sq.beginFill(0xFF0000); sq.moveTo(100, 20); sq.lineTo(200, 20); sq.lineTo(200, 120);
    sq.lineTo(100, 120); sq.lineTo(100, 20); sq.endFill();
    var ci = _root.createEmptyMovieClip("ci", 2);
    ci.beginFill(0x0000FF); circle(ci, 0, 0, 50); ci.endFill();
    ci._x = 400; ci._y = 70;
    _root.onEnterFrame = function() {
      Test.n++;
      var q = _root.sq, k = _root.ci;
      if (Test.n == 2) {
        trace("-- square x[100,200] y[20,120]");
        Test.t("left", q, 100, 70); Test.t("right", q, 200, 70);
        Test.t("top", q, 150, 20); Test.t("bottom", q, 150, 120);
        Test.t("tl", q, 100, 20); Test.t("tr", q, 200, 20);
        Test.t("bl", q, 100, 120); Test.t("br", q, 200, 120);
        trace("-- circle r=50 at (400,70)");
        Test.t("left", k, 350, 70); Test.t("right", k, 450, 70);
        Test.t("top", k, 400, 20); Test.t("bottom", k, 400, 120);
        trace("-- circle _xscale=300 (radius 150 in x), same frame");
        k._xscale = 300;
        Test.t("old right", k, 450, 70); Test.t("new right", k, 550, 70);
      }
      if (Test.n == 3) {
        trace("-- next frame (x radius 150)");
        Test.t("right", k, 550, 70); Test.t("left", k, 250, 70);
        Test.t("inside", k, 540, 70);
        trace("-- _root._x = 100, _root._xscale = 50, same frame");
        _root._x = 100; _root._xscale = 50;
        // root-local p -> world 100 + p/2; old circle right edge world x = 550
        Test.t("old right", k, 900, 70); Test.t("old left", k, 300, 70);
        Test.t("old inside", k, 880, 70);
      }
      if (Test.n == 4) {
        trace("-- next frame");
        Test.t("right", k, 900, 70); Test.t("left", k, 300, 70);
        _root._x = 0; _root._xscale = 100;
        delete _root.onEnterFrame;
      }
    };
  }
}
