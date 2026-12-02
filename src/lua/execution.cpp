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
#include "lua/lua.hpp"

namespace spiral::execution {

uint8_t *game_state = nullptr;
uint8_t *spiral_state = nullptr;

void initializeState(uint8_t *game_state_in) {
    // don't initialize if there's an active game state still
    if (game_state)
        return;

    puts("[spiral::execution.initializeState] initializing...");

    game_state = game_state_in;

    spiral_state = gamevalues::lua_newthread(game_state);
    lua::lua_ref(game_state, -1);
    gamevalues::lua_settop(game_state, -2);

    printf(
        "[spiral::execution.initializeState] main state: %p, spiral state: %p\n",
        game_state, spiral_state);

    {
        auto L = spiral_state;

        // luaL_sandboxthread
        gamevalues::lua_createtable(L, 0, 0);
        gamevalues::lua_createtable(L, 0, 0);
        gamevalues::lua_pushvalue(L, LUA_GLOBALSINDEX);
        gamevalues::lua_rawsetfield(L, -2, "__index");
        gamevalues::lua_setreadonly(L, -1, true);
        gamevalues::lua_setmetatable(L, -2);
        gamevalues::lua_replace(L, LUA_GLOBALSINDEX);
        // gamevalues::lua_setsafeenv(L, LUA_GLOBALSINDEX, 1);

        int top = gamevalues::lua_gettop(L);

        // game:GetService("RunService").RenderStepped:Connect(drawing_process)

        gamevalues::lua_getfield(L, LUA_GLOBALSINDEX, "game");
        gamevalues::lua_getfield(L, -1, "GetService");
        gamevalues::lua_pushvalue(L, -2);
        lua::lua_pushstring(L, "RunService");
        gamevalues::lua_call(L, 2, 1);

        gamevalues::lua_getfield(L, -1, "RenderStepped");
        gamevalues::lua_getfield(L, -1, "Connect");
        gamevalues::lua_pushvalue(L, -2);
        gamevalues::lua_pushcclosurek(L, environment::drawing::process,
                                      "drawing_process", 0, nullptr);
        gamevalues::lua_call(L, 2, 1);

        gamevalues::lua_settop(L, top);
    }


    environment::apply(spiral_state);

    puts("[spiral::execution.initializeState] initialization finished.");
}

void onGameStateClose() {
    puts("[spiral::execution.onGameStateClose] cleaning up...");

    game_state = nullptr;

    environment::drawing::clearRenderConnectionList();

    puts("[spiral::execution.onGameStateClose] clean up finished.");
}

void runCode(const std::string &code) {
    size_t bytecode_size;
    char *bytecode = gamevalues::luau_compile(code.c_str(), code.size(),
                                              nullptr, &bytecode_size);
    if (bytecode == 0) {
        puts("[spiral::execution.runCode] failed to allocate bytecode.");
        return;
    }

    uint8_t *L = gamevalues::lua_newthread(spiral_state);
    gamevalues::lua_settop(spiral_state, -2);

    int result =
        gamevalues::luau_load(L, "@spiral", bytecode, bytecode_size, 0);
    free(bytecode);

    if (result != 0) {
        const char *error = gamevalues::lua_tolstring(L, -1, nullptr);
        printf("[spiral::execution.runCode] compile/load error: %s\n", error);
        gamevalues::lua_settop(L, -2);
        return;
    }

    if (gamevalues::lua_pcall(L, 0, 0, 0) != 0) {
        const char *error = gamevalues::lua_tolstring(L, -1, nullptr);
        printf("[spiral::execution.runCode] runtime error: %s\n", error);
        gamevalues::lua_settop(L, -2);
        return;
    }
}

}  // namespace spiral::execution
