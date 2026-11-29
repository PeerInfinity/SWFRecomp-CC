class Test {
  static var n = 0;
  static function t(label, x) {
    trace(label + " x=" + x + " shape=" + _root.c.hitTest(x, 50, true));
  }
  static function main() {
    var cc = _root.createEmptyMovieClip("c", 1);
    cc.beginFill(0xFF0000); cc.moveTo(0,0); cc.lineTo(100,0); cc.lineTo(100,100); cc.lineTo(0,100); cc.lineTo(0,0); cc.endFill();
    trace("-- frame 1, never rendered: move, no hitTest yet");
    cc._x = 200; t("f1 at new", 250);
    trace("-- frame 1: hitTest done, move again");
    cc._x = 400; t("f1 at newer", 450); t("f1 at previous", 250);
    _root.onEnterFrame = function() {
      Test.n++;
      if (Test.n == 1) { trace("-- frame 2"); Test.t("f2 at 400", 450); Test.t("f2 at 200", 250);
        _root.c._visible = false; }
      if (Test.n == 2) { trace("-- frame 3, invisible since f2; move"); _root.c._x = 0; Test.t("f3 at 0", 50); Test.t("f3 at 400", 450); }
      if (Test.n == 3) { Test.t("f4 at 0 (invisible, rendered?)", 50); Test.t("f4 at 400", 450); delete _root.onEnterFrame; trace("done"); }
    };
  }
}
