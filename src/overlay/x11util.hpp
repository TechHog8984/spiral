/*
    x11util.hpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#pragma once

#define Font X11Font
#include <X11/Xutil.h>
#undef Font

namespace spiral::x11util {

bool init();
void cleanup();

struct GameWindow {
    int x, y, w, h;
    bool ok;
};

GameWindow findGameWindow();
bool allowPassthrough();

void captureInputOn();
void captureInputOff();

struct MouseState {
    int x, y;
    bool left, right;
};

MouseState getMouseState();
bool isKeyDown(KeySym sym);

}  // namespace spiral::x11util
