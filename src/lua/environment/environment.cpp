/*
    environment.cpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#include "lua/environment/environment.hpp"

#include <cstdio>
#include <string_view>

#include "core/logging.hpp"
#include "game/gamevalues.hpp"
#include "lua/environment/drawing.hpp"
#include "lua/environment/spiraltask.hpp"
#include "lua/execution.hpp"
#include "lua/lua.hpp"

using namespace spiral::gamevalues;

namespace spiral::environment {

template <bool global = true>
inline void add(uint8_t *L, const char *name, lua_CFunction func) {
    lua_pushcclosurek(L, func, name, 0, nullptr);
    lua_rawsetfield(L, global ? LUA_GLOBALSINDEX : -2, name);
}
template <bool global = true>
inline void registerLib(uint8_t *L, luaL_Reg *lib) {
    for (luaL_Reg *r = lib; r->name; r++)
        add<global>(L, r->name, r->func);
}

void apply(uint8_t *L) {
    lua_setreadonly(L, LUA_GLOBALSINDEX, false);

    add(L, "print", [](uint8_t *L) -> int {
        std::string content;
        content.reserve(32);

        int n = lua_gettop(L);
        for (int i = 1; i <= n; i++) {
            if (i > 1)
                content += '\t';

            size_t l;
            const char *s = luaL_tolstring(L, i, &l);

            content += std::string_view(s, l);

            lua_settop(L, -2);
        }
        content += '\n';

        logging::print(content);
        return 0;
    });

    add(L, "getrawmetatable", [](uint8_t *L) -> int {
        luaL_checkany(L, 1);

        if (!lua_getmetatable(L, 1))
            lua_pushnil(L);
        return 1;
    });
    add(L, "setrawmetatable", [](uint8_t *L) -> int {
        // NOTE: we could also just lua_insert(L, 2) before the setmetatable
        // call for consistency sake...
        if (lua_gettop(L) > 2)
            luaL_error(L, "too many arguments to setrawmetatable! expected 2");

        luaL_checkany(L, 1);
        if (!(lua_isnil(L, 2) || lua_istable(L, 2)))
            luaL_error(
                L,
                "invalid argument #2 to setrawmetatable; expected nil or table");

        lua_setmetatable(L, 1);
        return 0;
    });

    add(L, "getreg", [](uint8_t *L) -> int {
        lua_pushvalue(L, LUA_REGISTRYINDEX);
        return 1;
    });
    add(L, "getgenv", [](uint8_t *L) -> int {
        lua_pushvalue(execution::spiral_state, LUA_GLOBALSINDEX);
        lua_xmove(execution::spiral_state, L, 1);
        return 1;
    });

    add(L, "isreadonly", [](uint8_t *L) -> int {
        luaL_checktype(L, 1, LUA_TTABLE);

        lua_pushboolean(L, lua_getreadonly(L, 1));
        return 1;
    });
    add(L, "setreadonly", [](uint8_t *L) -> int {
        luaL_checktype(L, 1, LUA_TTABLE);

        lua_setreadonly(L, 1, lua::luaL_checkboolean(L, 2));
        return 0;
    });

    add(L, "getnamecallmethod", [](uint8_t *L) -> int {
        auto namecall = luastate_namecall(L);
        const char *method = namecall ? getstr(namecall) : NULL;
        if (method)
            lua::lua_pushstring(L, method);
        else
            luaL_error(L, "not in namecall context!");

        return 1;
    });

    registerLib(L, drawing::lib);

    // lua_createtable(L, 0, 0);
    // registerLib<false>(L, spiraltask::lib);
    // lua_rawsetfield(L, LUA_GLOBALSINDEX, "spiraltask");
}

int renderStepped(uint8_t *L) {
    int top = lua_gettop(L);

    drawing::process(L);
    lua_settop(L, top);

    // spiraltask::process(L);
    // lua_settop(L, top);

    return 0;
}

}  // namespace spiral::environment
