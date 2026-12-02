/*
    drawing.hpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#pragma once

#include <vector>

#include "lua/lua.hpp"

namespace spiral::environment::drawing {

struct RenderJob {
    enum {
        Line
    } tag;

    struct LineData {
        double x1;
        double y1;
        double x2;
        double y2;
        double thickness;
    };

    union {
        LineData line;
    };
};

extern luaL_Reg lib[];
int process(uint8_t *L);

void swapJobQueue(std::vector<RenderJob> &local_queue);

void clearRenderConnectionList();

}  // namespace spiral::environment::drawing
