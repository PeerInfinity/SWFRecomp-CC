class Test {
  static var n = 0;
  static function t(label, x) {
    var c = _root.c;
    trace(label + " x=" + x + " shape=" + c.hitTest(x, 50, true) + " bounds=" + c.hitTest(x, 50, false));
  }
  static function box(m, x0) { m.moveTo(x0,0); m.lineTo(x0+100,0); m.lineTo(x0+100,100); m.lineTo(x0,100); m.lineTo(x0,0); }
  static function main() {
    // c: two squares, local x in [0,100] and [200,300]; y in [0,100]
    var cc = _root.createEmptyMovieClip("c", 1);
    cc.beginFill(0xFF0000); box(cc, 0); box(cc, 200); cc.endFill();
    _root.onEnterFrame = function() {
      Test.n++;
      var c:MovieClip = _root.c;
      if (Test.n == 2) {
        trace("-- c._x = 150, same frame (old A[0,100] B[200,300]; new A[150,250] B[350,450])");
        c._x = 150;
        Test.t("same: new A + old B", 225);
        Test.t("same: new gap + old B", 275);
        Test.t("same: new gap + old gap", 325);
        Test.t("same: new B only", 400);
      }
      if (Test.n == 3) {
        trace("-- next frame");
        Test.t("next: new A", 225); Test.t("next: gap", 275); Test.t("next: new B", 400);
      }
      if (Test.n == 4) {
        trace("-- move away and back in the same frame");
        c._x = 500; c._x = 150; Test.t("back: A", 225); Test.t("back: B", 400);
      }
      if (Test.n == 5) {
        trace("-- c._x = 0 then read c._width first");
        c._x = 0; var w = c._width; var b = c.getBounds(_root); Test.t("afterread: old A", 50); Test.t("afterread: new... A", 50);
      }
      if (Test.n == 6) {
        trace("-- c._xscale = 50 same frame (new A[0,50] B[100,150])");
        c._xscale = 50; Test.t("scale: new A only", 25); Test.t("scale: new B, old gap", 125); Test.t("scale: new gap, old A", 75);
      }
      if (Test.n == 7) { trace("-- next"); Test.t("scale next: B", 125); Test.t("scale next: gap", 75); delete _root.onEnterFrame; trace("done"); }
    };
  }
}
