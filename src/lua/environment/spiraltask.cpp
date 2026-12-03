/*
    spiraltask.cpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

// NOTE: i'm keeping this file as a base for yielding & resuming (httpget for example)

#include "lua/environment/spiraltask.hpp"

#include "game/gamevalues.hpp"

using namespace spiral::gamevalues;

namespace spiral::environment::spiraltask {

std::vector<SpiralTaskJob> job_list;

int spiraltask_wait(uint8_t *L) {
    double duration = 1.0 / 20.0;
    if (lua_type(L, 1) != LUA_TNONE)
        duration = luaL_checknumber(L, 1);

    SpiralTaskJob job{.tag = SpiralTaskJob::Wait,
                      .thread = L,
                      .elapsed = 0.0,
                      .duration = duration};

    job_list.push_back(job);

    return lua_yield(L);
}

// clang-format off
luaL_Reg lib[] = {
    {"wait", spiraltask_wait},
    {nullptr, nullptr}
};
// clang-format on
void process(uint8_t *L) {
    double dt = luaL_checknumber(L, 1);

    for (auto job_it = job_list.begin(); job_it < job_list.end();) {
        bool done = false;
        switch (job_it->tag) {
            case SpiralTaskJob::Wait:
                if ((job_it->elapsed += dt) >= job_it->duration)
                    done = true;
                break;
        }

        if (done) {
            // lua_pushnumber(job_it->thread, job_it->elapsed);
            // lua_resume(job_it->thread, L, 1);
            // job_it = job_list.erase(job_it);

            auto thread = job_it->thread;
            auto elapsed = job_it->elapsed;
            job_it = job_list.erase(job_it);

            lua_pushnumber(thread, elapsed);
            lua_resume(thread, L, 1);
        } else
            job_it++;
    }
}

void reset() {
    job_list.clear();
}

}  // namespace spiral::environment::spiraltask
