/*
    drawing.cpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#include "lua/environment/drawing.hpp"

#include "game/gamevalues.hpp"
#include "lua/lua.hpp"
#include "overlay/overlay.hpp"

using namespace spiral::gamevalues;

namespace spiral::environment::drawing {

std::vector<int> render_connection_list;

std::vector<RenderJob> job_queue;
std::mutex job_queue_mutex;

void queueJob(const RenderJob &job) {
    job_queue.push_back(job);
}

int drawing_newrenderconnection(uint8_t *L) {
    luaL_checktype(L, 1, LUA_TFUNCTION);
    render_connection_list.push_back(lua::lua_ref(L, 1));

    return 0;
}

int drawing_line(uint8_t *L) {
    double x1 = luaL_checknumber(L, 1);
    double y1 = luaL_checknumber(L, 2);
    double x2 = luaL_checknumber(L, 3);
    double y2 = luaL_checknumber(L, 4);
    double thickness = 1;
    if (lua_type(L, 5) != LUA_TNONE)
        thickness = luaL_checknumber(L, 5);

    RenderJob job{.tag = RenderJob::Line, .line = {x1, y1, x2, y2, thickness}};
    queueJob(job);
    return 0;
}

int drawing_getwindowsize(uint8_t *L) {
    gamevalues::lua_getfield(L, LUA_GLOBALSINDEX, "Vector2");
    gamevalues::lua_getfield(L, -1, "new");
    gamevalues::lua_pushnumber(L, overlay::window_width);
    gamevalues::lua_pushnumber(L, overlay::window_height);
    gamevalues::lua_call(L, 2, 1);
    return 1;
}

// clang-format off
luaL_Reg lib[] = {
    {"newrenderconnection", drawing_newrenderconnection},
    {"drawline", drawing_line},
    {"getwindowsize", drawing_getwindowsize},
    {nullptr, nullptr}
};
// clang-format on

int process(uint8_t *L) {
    job_queue.clear();
    for (const auto &ref : render_connection_list) {
        gamevalues::lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
        gamevalues::lua_pcall(L, 0, 0, 0);
    }

    return 0;
}

void swapJobQueue(std::vector<RenderJob> &local_queue) {
    std::lock_guard<std::mutex> lock(job_queue_mutex);
    local_queue.swap(job_queue);
}

void clearRenderConnectionList() {
    render_connection_list.clear();
}

}  // namespace spiral::environment::drawing
