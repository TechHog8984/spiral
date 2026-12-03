/*
    environment.hpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#pragma once

#include <cstdint>

namespace spiral::environment {

void apply(uint8_t *L);
int renderStepped(uint8_t *L);

}  // namespace spiral::environment
