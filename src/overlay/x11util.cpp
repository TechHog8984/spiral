/*
    x11util.cpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

// vibecoded using Sonnet 5.5

#include "overlay/x11util.hpp"

#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/shape.h>
#include <unistd.h>

#include <cstring>

static const char *TARGET_CLASS = "io.playvortex.Vortex";
static const char *OVERLAY_TITLE = "spiral_overlay";

static Display *g_dpy = nullptr;
static Window g_cached = 0;

namespace spiral::x11util {

bool init() {
    g_dpy = XOpenDisplay(nullptr);
    return g_dpy != nullptr;
}
void cleanup() {
    if (g_dpy)
        XCloseDisplay(g_dpy);
    g_dpy = nullptr;
}


static bool getWindowPid(Window w, long &pid) {
    Atom a = XInternAtom(g_dpy, "_NET_WM_PID", False);
    Atom t;
    int f;
    unsigned long n, after;
    unsigned char *d = nullptr;
    if (XGetWindowProperty(g_dpy, w, a, 0, 1, False, XA_CARDINAL, &t, &f, &n,
                           &after, &d) != Success ||
        !d)
        return false;
    pid = *(long *)d;
    XFree(d);
    return true;
}

static bool isTargetClass(Window w) {
    XClassHint ch{};
    if (!XGetClassHint(g_dpy, w, &ch))
        return false;
    bool ok = ch.res_class && strcmp(ch.res_class, TARGET_CLASS) == 0;
    if (ch.res_name)
        XFree(ch.res_name);
    if (ch.res_class)
        XFree(ch.res_class);
    return ok;
}

static bool isOverlay(Window w) {
    char *name = nullptr;
    if (XFetchName(g_dpy, w, &name) && name) {
        bool mine = strcmp(name, OVERLAY_TITLE) == 0;
        XFree(name);
        return mine;
    }
    return false;
}

static GameWindow toGameWindow(Window w) {
    XWindowAttributes a;
    if (!XGetWindowAttributes(g_dpy, w, &a) || a.map_state != IsViewable)
        return {0, 0, 0, 0, false};
    int x, y;
    Window c;
    XTranslateCoordinates(g_dpy, w, DefaultRootWindow(g_dpy), 0, 0, &x, &y, &c);
    return {x, y, a.width, a.height, true};
}

GameWindow findGameWindow() {
    if (g_cached) {
        GameWindow r = toGameWindow(g_cached);
        if (r.ok)
            return r;
        g_cached = 0;
    }

    Atom list = XInternAtom(g_dpy, "_NET_CLIENT_LIST", False);
    Atom t;
    int f;
    unsigned long n, after;
    unsigned char *d = nullptr;
    if (XGetWindowProperty(g_dpy, DefaultRootWindow(g_dpy), list, 0, 4096,
                           False, XA_WINDOW, &t, &f, &n, &after,
                           &d) != Success ||
        !d)
        return {0, 0, 0, 0, false};

    Window *wins = (Window *)d;
    GameWindow best{0, 0, 0, 0, false};
    long bestArea = 0;

    for (unsigned long i = 0; i < n; i++) {
        if (isOverlay(wins[i]))
            continue;

        long pid = -1;
        bool pidOk = getWindowPid(wins[i], pid) && pid == getpid();
        if (!pidOk && !isTargetClass(wins[i]))
            continue;

        GameWindow r = toGameWindow(wins[i]);
        long area = (long)r.w * r.h;
        if (r.ok && area > bestArea) {
            best = r;
            bestArea = area;
            g_cached = wins[i];
        }
    }
    XFree(d);
    return best;
}

static Window g_overlay = 0;

static Window findOverlay() {
    if (g_overlay)
        return g_overlay;

    Atom list = XInternAtom(g_dpy, "_NET_CLIENT_LIST", False);
    Atom t;
    int f;
    unsigned long n, after;
    unsigned char *d = nullptr;
    if (XGetWindowProperty(g_dpy, DefaultRootWindow(g_dpy), list, 0, 4096,
                           False, XA_WINDOW, &t, &f, &n, &after,
                           &d) != Success ||
        !d)
        return 0;

    Window *wins = (Window *)d;
    for (unsigned long i = 0; i < n; i++) {
        if (isOverlay(wins[i])) {
            g_overlay = wins[i];
            break;
        }
    }
    XFree(d);
    return g_overlay;
}

static void setInputHint(Window w, bool wantsFocus) {
    XWMHints hints{};
    hints.flags = InputHint;
    hints.input = wantsFocus ? True : False;
    XSetWMHints(g_dpy, w, &hints);
}

bool allowPassthrough() {
    Window ov = findOverlay();
    if (!ov)
        return false;

    XShapeCombineRectangles(g_dpy, ov, ShapeInput, 0, 0, nullptr, 0, ShapeSet,
                            0);
    setInputHint(ov, false);
    XFlush(g_dpy);
    return true;
}

void captureInputOn() {
    Window ov = findOverlay();
    if (!ov)
        return;

    XShapeCombineMask(g_dpy, ov, ShapeInput, 0, 0, None, ShapeSet);
    setInputHint(ov, true);
    XSetInputFocus(g_dpy, ov, RevertToParent, CurrentTime);
    XFlush(g_dpy);
}

void captureInputOff() {
    Window ov = findOverlay();
    if (!ov)
        return;

    XShapeCombineRectangles(g_dpy, ov, ShapeInput, 0, 0, nullptr, 0, ShapeSet,
                            0);
    setInputHint(ov, false);
    if (g_cached)
        XSetInputFocus(g_dpy, g_cached, RevertToParent, CurrentTime);
    XFlush(g_dpy);
}

MouseState getMouseState() {
    Window r, c;
    int rx, ry, wx, wy;
    unsigned mask;
    XQueryPointer(g_dpy, DefaultRootWindow(g_dpy), &r, &c, &rx, &ry, &wx, &wy,
                  &mask);
    return {rx, ry, (mask & Button1Mask) != 0, (mask & Button3Mask) != 0};
}

bool isKeyDown(KeySym sym) {
    char keys[32];
    XQueryKeymap(g_dpy, keys);
    KeyCode kc = XKeysymToKeycode(g_dpy, sym);
    return kc && (keys[kc / 8] & (1 << (kc % 8)));
}

}  // namespace spiral::x11util
