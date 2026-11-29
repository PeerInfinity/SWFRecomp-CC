// Source for regression/avm1_hittest_shapeflag_stale_matrix (test.swf).
//
// Pins: Flash Player 32's MovieClip.hitTest(x, y, true) in the frame where the
// clip's matrix changed. It gates on the clip's CURRENT bounds, then tests the
// shape with the matrix the clip had BEFORE the change (the one the last render,
// or the first shape hitTest since it, used). From the next frame on, the shape
// test uses the current matrix. hitTest(x, y, false) uses the current matrix
// throughout.
// Ruffle (origin/master ebaaae867, 2026-11-29) uses the current matrix for both;
// it differs from FP32 on the two "moved" shape rows. This is the mechanism
// behind the upstream avm1/movieclip_hittest_shapeflag "root transformed" diff
// (ruffle-rs/ruffle#3244 describes the same symptom).
// Probes and verdict: SWFRecompDocs/upstream-comparison/2026-11-hittest-shapeflag.md
//
// output.txt is the FP32 capture (tools/flash-oracle/run_trace.py; Linux and
// Windows 32,0,0,465 byte-identical).
//
// Build:
//   ~/CC/mtasc/bin/mtasc -cp ~/CC/mtasc/ocaml/mtasc/std -main \
//     -header 500:100:30 HitTestStale.as -swf test.swf -version 8
class HitTestStale {
    static var tick = 0;
    static function square(m, x0) {
        m.moveTo(x0, 0); m.lineTo(x0 + 100, 0); m.lineTo(x0 + 100, 100);
        m.lineTo(x0, 100); m.lineTo(x0, 0);
    }
    static function main() {
        // Two 100x100 squares in one clip: local x [0,100] and [200,300].
        var clip = _root.createEmptyMovieClip("c", 1);
        clip.beginFill(0xFF0000); square(clip, 0); square(clip, 200); clip.endFill();
        _root.onEnterFrame = function() {
            HitTestStale.tick++;
            var c = _root.c;
            if (HitTestStale.tick == 2) {
                c._x = 150; // squares now at x [150,250] and [350,450]
                trace("moved: c._x = 150");
                trace("hitTest(400, 50, true)  = " + c.hitTest(400, 50, true) + "  // inside the moved right square");
                trace("hitTest(275, 50, true)  = " + c.hitTest(275, 50, true) + "  // gap now; the right square before the move");
                trace("hitTest(400, 50, false) = " + c.hitTest(400, 50, false) + "  // bounds");
            } else if (HitTestStale.tick == 3) {
                trace("next frame");
                trace("hitTest(400, 50, true)  = " + c.hitTest(400, 50, true));
                trace("hitTest(275, 50, true)  = " + c.hitTest(275, 50, true));
                delete _root.onEnterFrame;
            }
        };
    }
}
