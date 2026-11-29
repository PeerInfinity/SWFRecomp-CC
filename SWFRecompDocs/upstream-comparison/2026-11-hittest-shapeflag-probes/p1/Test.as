class Test {
  static var n = 0;
  static function t(label, x, y) {
    var c = _root.sq;
    trace(label + " (" + x + "," + y + ") shape=" + c.hitTest(x, y, true) + " bounds=" + c.hitTest(x, y, false));
  }
  static function pts(tag) {
    // sq covers root-local x in [100,200], y in [100,200]
    t(tag + " rootlocal", 150, 150);
    t(tag + " stage", 350, 150);
    t(tag + " C^-1Rp", -50, 150);
  }
  static function main() {
    var sq = _root.createEmptyMovieClip("sq", 1);
    sq.beginFill(0xFF0000); sq.moveTo(0,0); sq.lineTo(100,0); sq.lineTo(100,100); sq.lineTo(0,100); sq.lineTo(0,0); sq.endFill();
    sq._x = 100; sq._y = 100;
    trace("f1 untransformed"); pts("f1 base");
    _root._x = 200;
    trace("f1 root._x=200 same frame"); pts("f1 same");
    _root._x = 0;
    _root.onEnterFrame = function() {
      Test.n++;
      if (Test.n == 2) { trace("f3 base"); Test.pts("f3 base"); _root._x = 200; Test.pts("f3 same"); }
      if (Test.n == 3) { Test.pts("f4 prevframe"); _root._x = 0; Test.pts("f4 reset-same"); }
      if (Test.n == 5) { Test.pts("f6 reset-prev"); sq._x = 300; 
         Test.t("f6 clip._x=300 same old", 150, 150); Test.t("f6 clip._x=300 same new", 350, 150); }
      if (Test.n == 6) { Test.t("f7 clip prev old", 150, 150); Test.t("f7 clip prev new", 350, 150); trace("done"); delete _root.onEnterFrame; }
    };
  }
}
