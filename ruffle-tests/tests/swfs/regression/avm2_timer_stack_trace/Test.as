// The stack a Timer listener runs in: Flash's Timer is AS3 code, so its methods show.
package {
import flash.display.Sprite;
import flash.events.TimerEvent;
import flash.utils.Timer;
public class Test extends Sprite {
    public function Test() {
        var t:Timer = new Timer(10, 2);
        t.addEventListener(TimerEvent.TIMER, onTimer);
        t.addEventListener(TimerEvent.TIMER_COMPLETE, onComplete);
        t.start();
    }
    private function onTimer(e:TimerEvent):void { trace(new Error("timer").getStackTrace()); }
    private function onComplete(e:TimerEvent):void { trace(new Error("complete").getStackTrace()); }
}
}
