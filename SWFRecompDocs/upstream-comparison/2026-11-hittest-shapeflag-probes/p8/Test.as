// p8 (2026-11-29): FP32 Drawing-API hitTest edge grid (edges at 1/8 px steps) and points along diagonal edges.
// whole, half and quarter pixels? Prints the first/last hit x (or y) in 0.01 px steps.
// Build: mtasc -cp <mtasc std> -main -header 800:300:30 Test.as -swf test.swf -version 8
class Test {
  static var n = 0;
  static function rect(name, d, x0, y0, x1, y1) {
    var m = _root.createEmptyMovieClip(name, d);
    m.beginFill(0xFF0000); m.moveTo(x0, y0); m.lineTo(x1, y0); m.lineTo(x1, y1);
    m.lineTo(x0, y1); m.lineTo(x0, y0); m.endFill();
    return m;
  }
  static function scanX(lbl, c, xa, xb, y) {
    var s = "", prev = null;
    for (var i = 0; i <= Math.round((xb - xa) * 100); i++) {
      var x = Math.round((xa + i / 100) * 100) / 100;
      var h = c.hitTest(x, y, true);
      if (h != prev) { s += " " + x + ":" + (h ? "T" : "F"); prev = h; }
    }
    trace(lbl + " y=" + y + s);
  }
  static function scanY(lbl, c, ya, yb, x) {
    var s = "", prev = null;
    for (var i = 0; i <= Math.round((yb - ya) * 100); i++) {
      var y = Math.round((ya + i / 100) * 100) / 100;
      var h = c.hitTest(x, y, true);
      if (h != prev) { s += " " + y + ":" + (h ? "T" : "F"); prev = h; }
    }
    trace(lbl + " x=" + x + s);
  }
  static function main() {
    var e = [20.1, 20.125, 20.15, 20.2, 20.375, 20.625, 20.8, 20.85, 20.875, 20.9];
    for (var i = 0; i < e.length; i++) {
      var x0 = 10 + i * 60 + (e[i] - 20), y0 = e[i];
      rect("r" + i, i + 1, x0, y0, x0 + 40, y0 + 40);
    }
    var u = _root.createEmptyMovieClip("u", 20);   // left diagonal (450,220)-(550,120), filled right
    u.beginFill(0xFFFF00); u.moveTo(550, 120); u.lineTo(550, 220); u.lineTo(450, 220); u.lineTo(550, 120); u.endFill();
    var v = _root.createEmptyMovieClip("v", 21);   // right diagonal (600,120)-(700,220), filled left
    v.beginFill(0xFF00FF); v.moveTo(600, 120); v.lineTo(700, 220); v.lineTo(600, 220); v.lineTo(600, 120); v.endFill();
    var w = _root.createEmptyMovieClip("w", 22);   // shallow left edge (100,220)-(300,120), filled right/below
    w.beginFill(0x00FFFF); w.moveTo(300, 120); w.lineTo(300, 220); w.lineTo(100, 220); w.lineTo(300, 120); w.endFill();
    _root.onEnterFrame = function() {
      Test.n++;
      if (Test.n == 2) {
        for (var i = 0; i < e.length; i++) {
          var c = _root["r" + i], x0 = 10 + i * 60 + (e[i] - 20), y0 = e[i];
          trace("-- edge offset " + e[i] + ": x[" + x0 + "," + (x0 + 40) + "] y[" + y0 + "," + (y0 + 40) + "]");
          Test.scanY("top", c, Math.floor(y0) - 2, Math.floor(y0) + 2, x0 + 20);
          Test.scanY("bottom", c, Math.floor(y0) + 38, Math.floor(y0) + 42, x0 + 20);
          Test.scanX("left", c, Math.floor(x0) - 2, Math.floor(x0) + 2, y0 + 20);
          Test.scanX("right", c, Math.floor(x0) + 38, Math.floor(x0) + 42, y0 + 20);
        }
        var s = "";
        for (var y = 121; y < 220; y++) s += _root.u.hitTest(670 - y, y, true) ? "T" : "F";
        trace("u on-edge (670-y, y) y=121..219: " + s);
        s = "";
        for (var y = 121; y < 220; y++) s += _root.v.hitTest(480 + y, y, true) ? "T" : "F";
        trace("v on-edge (480+y, y) y=121..219: " + s);
        s = "";
        for (var y = 121; y < 220; y++) s += _root.w.hitTest(540 - 2 * y, y, true) ? "T" : "F";
        trace("w on-edge (540-2y, y) y=121..219: " + s);
        delete _root.onEnterFrame;
      }
    };
  }
}
