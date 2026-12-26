/* xgrab: dump the X window tree (to stderr) and write the root window as a
 * binary PPM (to argv[1]). Used by run_image.py --screen to screenshot the
 * Flash projector under Xvfb.
 *
 * xgrab --type TEXT [delay_ms]: give the largest toplevel window keyboard
 * focus (no click), then type TEXT with XTest, delay_ms between characters
 * (default 150). Used by run_trace.py --type for input-driven fixtures.
 *
 * xgrab --mouse STEPS [delay_ms]: replay real mouse input on the stage (the
 * largest child window of the largest toplevel), delay_ms after each step
 * (default 250). STEPS is space-separated: "x,y" moves, "D" / "U" press and
 * release the left button, "+" / "-" one notch of the wheel up / down. Used by
 * run_trace.py --mouse.
 *
 * xgrab --resize WxH: give the largest child of the largest toplevel (the
 * projector's drawing area) this size by resizing the toplevel. Used by
 * direct_shot.py --window.
 *
 * Build: gcc -O2 -o xgrab xgrab.c -lX11 -lXtst */
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <X11/extensions/XTest.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static Window best_win; static int best_area, best_x, best_y, best_w, best_h;

static void tree(Display *d, Window w, int depth, int ox, int oy) {
    XWindowAttributes a;
    if (!XGetWindowAttributes(d, w, &a)) return;
    char *name = NULL;
    XFetchName(d, w, &name);
    if (a.map_state == IsViewable && depth > 0 && a.width * a.height > best_area && a.width < 4000) {
        best_area = a.width * a.height; best_win = w;
        best_x = ox + a.x; best_y = oy + a.y; best_w = a.width; best_h = a.height;
    }
    if (a.map_state == IsViewable)
        fprintf(stderr, "%*sWIN 0x%lx abs=%d,%d size=%dx%d name=%s\n", depth * 2, "", w,
                ox + a.x, oy + a.y, a.width, a.height, name ? name : "");
    if (name) XFree(name);
    Window root, parent, *kids = NULL;
    unsigned n = 0;
    if (XQueryTree(d, w, &root, &parent, &kids, &n)) {
        for (unsigned i = 0; i < n; i++) tree(d, kids[i], depth + 1, ox + a.x + a.border_width, oy + a.y + a.border_width);
        if (kids) XFree(kids);
    }
}

int main(int argc, char **argv) {
    Display *d = XOpenDisplay(NULL);
    if (!d) { fprintf(stderr, "no display\n"); return 1; }
    Window r = DefaultRootWindow(d);
    if (argc >= 3 && strcmp(argv[1], "--type") == 0) {
        /* toplevel children of root only, so the root itself is skipped */
        Window rr, pp, *kids = NULL; unsigned n = 0;
        XQueryTree(d, r, &rr, &pp, &kids, &n);
        for (unsigned i = 0; i < n; i++) tree(d, kids[i], 1, 0, 0);
        if (!best_win) { fprintf(stderr, "no window\n"); return 1; }
        int delay = argc >= 4 ? atoi(argv[3]) : 150;
        XSetInputFocus(d, best_win, RevertToParent, CurrentTime);
        /* No click: clicking empty stage clears Flash's text focus (measured
         * on avm1_edittext_html_typed_runs). Keyboard focus on the toplevel
         * is enough for Selection.setFocus'd fields. */
        XSync(d, False); usleep(delay * 1000);
        for (const char *c = argv[2]; *c; c++) {
            char name[2] = {*c, 0};
            /* ESC and newline in TEXT press Escape and Return (file dialogs) */
            KeySym ks = *c == 27 ? XK_Escape : *c == '\n' ? XK_Return : XStringToKeysym(name);
            KeyCode kc = XKeysymToKeycode(d, ks);
            int shift = (*c >= 'A' && *c <= 'Z');
            KeyCode sk = XKeysymToKeycode(d, XK_Shift_L);
            if (shift) XTestFakeKeyEvent(d, sk, True, 0);
            XTestFakeKeyEvent(d, kc, True, 0); XTestFakeKeyEvent(d, kc, False, 0);
            if (shift) XTestFakeKeyEvent(d, sk, False, 0);
            XFlush(d); usleep(delay * 1000);
        }
        fprintf(stderr, "typed into 0x%lx %dx%d\n", best_win, best_w, best_h);
        return 0;
    }
    if (argc >= 3 && strcmp(argv[1], "--mouse") == 0) {
        Window rr, pp, *kids = NULL; unsigned n = 0;
        XQueryTree(d, r, &rr, &pp, &kids, &n);
        for (unsigned i = 0; i < n; i++) tree(d, kids[i], 1, 0, 0);
        if (!best_win) { fprintf(stderr, "no window\n"); return 1; }
        Window top = best_win; int tx = best_x, ty = best_y;
        XQueryTree(d, top, &rr, &pp, &kids, &n);
        best_area = 0;
        for (unsigned i = 0; i < n; i++) tree(d, kids[i], 1, tx, ty);
        int delay = argc >= 4 ? atoi(argv[3]) : 250, steps = 0;
        for (char *s = strtok(argv[2], " "); s; s = strtok(NULL, " "), steps++) {
            int x, y;
            if (*s == 'D' || *s == 'U') XTestFakeButtonEvent(d, 1, *s == 'D', 0);
            else if ((*s == '+' || *s == '-') && s[1] == 0) {
                /* X11: button 4 is the wheel up, 5 down */
                XTestFakeButtonEvent(d, *s == '+' ? 4 : 5, True, 0);
                XTestFakeButtonEvent(d, *s == '+' ? 4 : 5, False, 0);
            }
            else if (sscanf(s, "%d,%d", &x, &y) == 2)
                XTestFakeMotionEvent(d, -1, best_x + x, best_y + y, 0);
            XFlush(d); usleep(delay * 1000);
        }
        fprintf(stderr, "%d mouse steps on 0x%lx at %d,%d %dx%d\n", steps, best_win, best_x, best_y, best_w, best_h);
        return 0;
    }
    if (argc >= 3 && strcmp(argv[1], "--resize") == 0) {
        Window rr, pp, *kids = NULL; unsigned n = 0; int w, h;
        if (sscanf(argv[2], "%dx%d", &w, &h) != 2) return 1;
        XQueryTree(d, r, &rr, &pp, &kids, &n);
        for (unsigned i = 0; i < n; i++) tree(d, kids[i], 1, 0, 0);
        if (!best_win) { fprintf(stderr, "no window\n"); return 1; }
        Window top = best_win; int tx = best_x, ty = best_y;
        XQueryTree(d, top, &rr, &pp, &kids, &n);
        best_area = 0; best_y = ty;
        for (unsigned i = 0; i < n; i++) tree(d, kids[i], 1, tx, ty);
        /* the menu bar above the drawing area keeps its height */
        XResizeWindow(d, top, w, h + (best_y - ty));
        XSync(d, False);
        return 0;
    }
    tree(d, r, 0, 0, 0);
    if (argc < 2) return 0;
    XWindowAttributes a;
    XGetWindowAttributes(d, r, &a);
    XImage *im = XGetImage(d, r, 0, 0, a.width, a.height, AllPlanes, ZPixmap);
    if (!im) { fprintf(stderr, "XGetImage failed\n"); return 1; }
    FILE *f = fopen(argv[1], "wb");
    fprintf(f, "P6\n%d %d\n255\n", a.width, a.height);
    for (int y = 0; y < a.height; y++)
        for (int x = 0; x < a.width; x++) {
            unsigned long p = XGetPixel(im, x, y);
            unsigned char rgb[3] = {(p >> 16) & 255, (p >> 8) & 255, p & 255};
            fwrite(rgb, 1, 3, f);
        }
    fclose(f);
    return 0;
}
