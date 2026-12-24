// Section `recreate` of the probe FP32 ran: SWFRecomp-CC-history,
// session31-fanout-reports/w2-local-oracles/w2-avm2-text/probe_rest.as, trace rest.lnx.txt.
// The other sections are cut, so this file itself was not run in Flash.
package {
import flash.display.*;
import flash.filters.BlurFilter;
import flash.geom.*;
import flash.text.*;
import flash.text.engine.*;

public class Test extends Sprite {
    public function Test() {
        // 4. What recreateTextLine resets.
        recreate();
        trace("// Done");
    }

    private function recreate():void {
        var b:TextBlock = new TextBlock(new TextElement("abc abc", new ElementFormat()));
        var l:TextLine = b.createTextLine(null, 500);
        addChild(l);
        l.filters = [new BlurFilter()];
        l.scrollRect = new Rectangle(1, 2, 3, 4);
        l.transform.colorTransform = new ColorTransform(.5, .5, .5, .5, 1, 2, 3, 4);
        l.cacheAsBitmap = true;
        l.mouseEnabled = false; l.mouseChildren = false; l.doubleClickEnabled = true;
        l.userData = "u";
        b.recreateTextLine(l, null, 500);
        trace("recreate", l.filters.length, l.scrollRect, l.transform.colorTransform, l.cacheAsBitmap,
            l.mouseEnabled, l.mouseChildren, l.doubleClickEnabled, l.userData);
    }

}
}
