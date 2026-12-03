/*
    lua.hpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#include "lua/lua.hpp"

#include "game/gamevalues.hpp"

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

lua_CFunction lua_tocfunction(uint8_t *L, int idx) {
    auto o = gamevalues::luaA_toobject(L, idx);
    return (!iscfunction(o)) ? NULL : (lua_CFunction) clvalue_f(clvalue(o));
}

int luaL_checkboolean(uint8_t *L, int narg) {
    gamevalues::luaL_checktype(L, narg, LUA_TBOOLEAN);
    return gamevalues::lua_toboolean(L, narg);
}

}  // namespace spiral::lua
