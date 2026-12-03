/*
    spiraltask.hpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#pragma once

#include "lua/lua.hpp"

namespace spiral::environment::spiraltask {

struct SpiralTaskJob {
    enum {
        Wait
    } tag;

    uint8_t *thread;

    union {
        struct {
            double elapsed;
            double duration;
        };
    };
};

extern luaL_Reg lib[];
void process(uint8_t *L);

void reset();

}  // namespace spiral::environment::spiraltask

