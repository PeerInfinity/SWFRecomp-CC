// The "Edges: Fast / Accurate" switch of the browser builds (emcc --pre-js, so
// every page that loads the build has it; build scripts: SWF_EDGE_SWITCH=0 leaves
// it and the scan out).
//
// The build holds both ways of drawing edges at quality HIGH (stroke_snap.h,
// HIGH_SCAN=2). Which one a run takes is the environment variable SWF_HIGH_SCAN,
// read once, so it is set here before the runtime starts and a change reloads the
// page. In this order: ?edges=fast or ?edges=accurate in the address, the last
// choice on this site (localStorage), EDGES_DEFAULT.
//
// A page shows the switch by having an empty element with the id "swf-edges".
var EDGES_DEFAULT = 'accurate';   // or 'fast': the only place that says it

(function() {
    var KEY = 'swfrecomp.edges';
    function known(v) { return v === 'fast' || v === 'accurate' ? v : null; }
    function asked() {
        try { return known(new URLSearchParams(location.search).get('edges')); } catch (e) { return null; }
    }
    function stored() {
        try { return known(localStorage.getItem(KEY)); } catch (e) { return null; }
    }
    var edges = asked() || stored() || EDGES_DEFAULT;
    Module['edges'] = edges;

    var before = Module['preRun'] || [];
    if (typeof before === 'function') before = [before];
    Module['preRun'] = before.concat(function() {
        ENV['SWF_HIGH_SCAN'] = edges === 'accurate' ? '2' : '0';
    });

    var place = typeof document !== 'undefined' && document.getElementById('swf-edges');
    if (!place) return;
    var label = document.createElement('label'), select = document.createElement('select');
    label.title = 'Accurate draws edges as Flash Player does. Fast lets the graphics card smooth them. Changing it restarts the movie.';
    label.textContent = 'Edges: ';
    [['fast', 'Fast'], ['accurate', 'Accurate']].forEach(function(o) {
        select.add(new Option(o[1], o[0], false, o[0] === edges));
    });
    select.addEventListener('change', function() {
        var kept = false;
        try { localStorage.setItem(KEY, select.value); kept = stored() === select.value; } catch (e) {}
        var url = new URL(location.href);
        if (kept && !asked()) { location.reload(); return; }
        // The address wins over the stored choice, and stands in for it where there is none.
        url.searchParams.set('edges', select.value);
        url.hash = '';   // else a change of the address alone might not load the page anew
        location.replace(url.href);
    });
    label.appendChild(select);
    place.textContent = '';
    place.appendChild(label);
})();
