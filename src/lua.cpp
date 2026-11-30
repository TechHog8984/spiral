/*
    lua.hpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#include "lua.hpp"

#include "gamevalues.hpp"

// NOTE: what the fuck...
#define LUAI_MAXCSTACK 1000000

#define LUA_REGISTRYINDEX (-LUAI_MAXCSTACK - 2000)
#define LUA_ENVIRONINDEX (-LUAI_MAXCSTACK - 2001)
#define LUA_GLOBALSINDEX (-LUAI_MAXCSTACK - 2002)

typedef int (*lua_CFunction)(uint8_t *L);
typedef int (*lua_Continuation)(uint8_t *L, int status);

namespace spiral::lua {

int lua_ref(uint8_t *L, int idx) {
    gamevalues::lua_pushvalue(L, LUA_REGISTRYINDEX);
    int ref = gamevalues::lua_objlen(L, -1);
    gamevalues::lua_settop(L, -2);
    ref++;

    gamevalues::lua_pushvalue(L, idx);
    gamevalues::lua_rawseti(L, LUA_REGISTRYINDEX, ref);

    return ref;
}
void lua_pushstring(uint8_t *L, const char *str) {
    gamevalues::lua_pushlstring(L, str, strlen(str));
}

int luaL_checkboolean(uint8_t* L, int narg)
{
    gamevalues::luaL_checktype(L, narg, LUA_TBOOLEAN);
    return gamevalues::lua_toboolean(L, narg);
}

}  // namespace spiral::lua
