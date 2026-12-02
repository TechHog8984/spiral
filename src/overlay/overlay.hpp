/*
    overlay.hpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#pragma once

namespace spiral::overlay {

inline enum InitState {
    Preinit,
    Failed,
    Succeeded
} init_state = Preinit;

extern int window_width;
extern int window_height;

inline bool closed = false;

void init();
void cleanup();

void raylibFlush();
void raylibResyncBlend();

}  // namespace spiral::overlay
