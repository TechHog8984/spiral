/*
    execution.cpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#include "lua/execution.hpp"

#include <cstdint>

#include "game/gamevalues.hpp"
#include "lua/environment/drawing.hpp"
#include "lua/environment/environment.hpp"
#include "lua/environment/spiraltask.hpp"
#include "lua/lua.hpp"

using namespace spiral::gamevalues;

namespace spiral::execution {

uint8_t *game_state = nullptr;
uint8_t *spiral_state = nullptr;

lua_CFunction task_defer = nullptr;

void initializeState(uint8_t *game_state_in) {
    // don't initialize if there's an active game state still
    if (game_state)
        return;

    puts("[spiral::execution.initializeState] initializing...");

    game_state = game_state_in;

    spiral_state = lua_newthread(game_state);
    lua::lua_ref(game_state, -1);
    lua_settop(game_state, -2);

    printf(
        "[spiral::execution.initializeState] main state: %p, spiral state: %p\n",
        game_state, spiral_state);

    {
        auto L = spiral_state;

        {
            // luaL_sandboxthread
            lua_createtable(L, 0, 0);
            lua_createtable(L, 0, 0);
            lua_pushvalue(L, LUA_GLOBALSINDEX);
            lua_rawsetfield(L, -2, "__index");
            lua_setreadonly(L, -1, true);
            lua_setmetatable(L, -2);
            lua_replace(L, LUA_GLOBALSINDEX);
            // lua_setsafeenv(L, LUA_GLOBALSINDEX, 1);
        }

        {
            lua_getfield(L, LUA_GLOBALSINDEX, "task");
            lua_getfield(L, -1, "defer");

            task_defer = lua::lua_tocfunction(L, -1);

            lua_settop(L, -3);
        }

        {
            // game:GetService("RunService").RenderStepped:Connect(environment::renderStepped)

            int top = lua_gettop(L);

            lua_getfield(L, LUA_GLOBALSINDEX, "game");
            lua_getfield(L, -1, "GetService");
            lua_pushvalue(L, -2);
            lua::lua_pushstring(L, "RunService");
            lua_call(L, 2, 1);

            lua_getfield(L, -1, "RenderStepped");
            lua_getfield(L, -1, "Connect");
            lua_pushvalue(L, -2);
            lua_pushcclosurek(L, environment::renderStepped,
                              "spiral_renderStepped", 0, nullptr);
            lua_call(L, 2, 1);

            lua_settop(L, top);
        }
    }


    environment::apply(spiral_state);

    puts("[spiral::execution.initializeState] initialization finished.");
}

void onGameStateClose() {
    puts("[spiral::execution.onGameStateClose] cleaning up...");

    game_state = nullptr;
    task_defer = nullptr;

    environment::drawing::reset();
    environment::spiraltask::reset();

    puts("[spiral::execution.onGameStateClose] clean up finished.");
}

void runCode(const std::string &code) {
    size_t bytecode_size;
    char *bytecode =
        luau_compile(code.c_str(), code.size(), nullptr, &bytecode_size);
    if (bytecode == 0) {
        puts("[spiral::execution.runCode] failed to allocate bytecode.");
        return;
    }

    // NOTE: our threads do not work with the task scheduler yet, so do not
    // enable this
    constexpr bool use_defer = false;

    uint8_t *L = lua_newthread(spiral_state);
    lua_settop(spiral_state, -2);

    if (use_defer)
        lua_pushcclosurek(L, task_defer, "task.defer", 0, nullptr);

    int result = luau_load(L, "@spiral", bytecode, bytecode_size, 0);
    free(bytecode);

    if (result != 0) {
        const char *error = lua_tolstring(L, -1, nullptr);
        printf("[spiral::execution.runCode] compile/load error: %s\n", error);
        lua_settop(L, -2);
        return;
    }

    /*
        FIXME: ignore below we NEED to integrate with task scheduler (we need thread metadata)
        for any yielding to work

        ~~we need to use lua_resume for yielding, but task.defer should take care
        of that for us so we should be good to just pcall it~~
    */
    if (lua_iserror(lua_pcall(L, use_defer, 0, 0))) {
    // if (lua_iserror(lua_resume(L, spiral_state, 0))) {
        const char *error = lua_tolstring(L, -1, nullptr);
        printf("[spiral::execution.runCode] runtime error: %s\n", error);
        lua_settop(L, -2);
        return;
    }
}

}  // namespace spiral::execution
