// p6 (2026-11-29): where exactly does FP32's Drawing-API hitTest(x, y, true) switch, around edges at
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
    rect("a", 1, 100, 20, 200, 120);
    rect("b", 2, 300.5, 20.5, 400.5, 120.5);
    rect("c", 3, 500.25, 20.25, 600.75, 120.75);
    rect("d", 4, 650.1, 20.3, 750.7, 120.9);
    var t = _root.createEmptyMovieClip("t", 5);
    t.beginFill(0xFF00FF); t.moveTo(100, 150); t.lineTo(200, 250); t.lineTo(100, 250);
    t.lineTo(100, 150); t.endFill();
    var u = _root.createEmptyMovieClip("u", 6);
    u.beginFill(0xFFFF00); u.moveTo(400, 150); u.lineTo(400, 250); u.lineTo(300, 250);
    u.lineTo(400, 150); u.endFill();
    var s = rect("s", 7, -50, -50, 50, 50); s._x = 600; s._y = 200; s._xscale = 50; s._yscale = 50;
    _root.onEnterFrame = function() {
      Test.n++;
      if (Test.n == 2) {
        Test.scanX("a", _root.a, 98.5, 101.5, 70); Test.scanX("a", _root.a, 198.5, 201.5, 70);
        Test.scanY("a", _root.a, 18.5, 21.5, 150); Test.scanY("a", _root.a, 118.5, 121.5, 150);
        Test.scanX("b", _root.b, 299, 302, 70); Test.scanX("b", _root.b, 399, 402, 70);
        Test.scanY("b", _root.b, 19, 22, 350); Test.scanY("b", _root.b, 119, 122, 350);
        Test.scanX("c", _root.c, 499, 502, 70); Test.scanX("c", _root.c, 599, 602, 70);
        Test.scanY("c", _root.c, 19, 22, 550); Test.scanY("c", _root.c, 119, 122, 550);
        Test.scanX("d", _root.d, 649, 652, 70); Test.scanX("d", _root.d, 749, 752, 70);
        Test.scanY("d", _root.d, 19, 22, 700); Test.scanY("d", _root.d, 119, 122, 700);
        Test.scanX("t right diag (x=y-50)", _root.t, 148, 152, 200);
        Test.scanX("t right diag (x=y-50)", _root.t, 148, 152, 200.3);
        Test.scanX("u left diag (x=650-y)", _root.u, 348, 352, 200);
        Test.scanX("u left diag (x=650-y)", _root.u, 348, 352, 200.3);
        Test.scanX("s scaled 0.5, world x[575,625]", _root.s, 573, 577, 200);
        Test.scanX("s scaled 0.5, world x[575,625]", _root.s, 623, 627, 200);
        Test.scanY("s scaled 0.5, world y[175,225]", _root.s, 173, 177, 600);
        Test.scanY("s scaled 0.5, world y[175,225]", _root.s, 223, 227, 600);
        delete _root.onEnterFrame;
      }
    };
  }
}
