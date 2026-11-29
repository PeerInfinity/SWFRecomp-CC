// p7v6 (built -version 6) (2026-11-29): y and x switch points of FP32 Drawing-API hitTest(x, y, true) for integer and fractional edges.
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
    var e = [20, 21, 20.5, 20.25, 20.75, 20.05, 20.95];
    for (var i = 0; i < e.length; i++) {
      var x0 = 20 + i * 110 + (e[i] - 20), y0 = e[i];
      rect("r" + i, i + 1, x0, y0, x0 + 80, y0 + 100);
    }
    _root.onEnterFrame = function() {
      Test.n++;
      if (Test.n == 2) {
        for (var i = 0; i < e.length; i++) {
          var c = _root["r" + i], x0 = 20 + i * 110 + (e[i] - 20), y0 = e[i];
          trace("-- edge offset " + e[i] + ": x[" + x0 + "," + (x0 + 80) + "] y[" + y0 + "," + (y0 + 100) + "]");
          Test.scanY("top", c, Math.floor(y0) - 2, Math.floor(y0) + 2, x0 + 40);
          Test.scanY("bottom", c, Math.floor(y0) + 98, Math.floor(y0) + 102, x0 + 40);
          Test.scanX("left", c, Math.floor(x0) - 2, Math.floor(x0) + 2, y0 + 50);
          Test.scanX("right", c, Math.floor(x0) + 78, Math.floor(x0) + 82, y0 + 50);
        }
        trace("-- stage " + Stage.width + "x" + Stage.height + " scaleMode=" + Stage.scaleMode + " align=" + Stage.align);
        delete _root.onEnterFrame;
      }
    };
  }
}
