/*
    lua.hpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#pragma once

#include <cstdint>

// NOTE: what the fuck...
#define LUAI_MAXCSTACK 1000000

#define LUA_REGISTRYINDEX (-LUAI_MAXCSTACK - 2000)
#define LUA_ENVIRONINDEX (-LUAI_MAXCSTACK - 2001)
#define LUA_GLOBALSINDEX (-LUAI_MAXCSTACK - 2002)

typedef int (*lua_CFunction)(uint8_t *L);
typedef int (*lua_Continuation)(uint8_t *L, int status);

struct luaL_Reg {
    const char *name;
    lua_CFunction func;
};

#define LUA_TNONE (-1)

enum lua_Type {
    LUA_TNIL = 0,
    LUA_TBOOLEAN,

    LUA_TLIGHTUSERDATA,
    LUA_TNUMBER,
    LUA_TINTEGER,

    LUA_TVECTOR,

    LUA_TSTRING,

    LUA_TTABLE,
    LUA_TFUNCTION,
    LUA_TUSERDATA,
    LUA_TTHREAD,
    LUA_TBUFFER,

    LUA_TPROTO,
    LUA_TUPVAL,
    LUA_TDEADKEY,
};
enum lua_Status
{
    LUA_OK = 0,
    LUA_YIELD,
    LUA_ERRRUN,
    LUA_ERRSYNTAX,
    LUA_ERRMEM,
    LUA_ERRERR,
    LUA_BREAK,
};

// clang-format off

#define lua_iserror(s) (s != LUA_OK && s != LUA_YIELD && s != LUA_BREAK)

#define lua_isnil(L, n) (gamevalues::lua_type(L, (n)) == LUA_TNIL)
#define lua_istable(L, n) (gamevalues::lua_type(L, (n)) == LUA_TTABLE)

#define luaL_error(L, fmt, ...) gamevalues::luaL_errorL(L, fmt, ##__VA_ARGS__)

// from currfuncname (has string "__namecall")
#define luastate_namecall(L) *(uint64_t*)(L + 0x70)
#define getstr(ts) &((char*)ts)[0x18]

// from anywhere that pushes anything
#define ttype(o) (*(uint32_t*)((char*)o + 0xc))

#define clvalue(o) (*(uint64_t*)o)
// from luau lua_tocfunction. verify at luaF_newCclosure / luaF_newLclosure
#define clvalue_isc(v) (*(uint8_t*)((char*)v + 3))
/*
    from luau lua_tocfunction.
    verify at lua_pushcclosurek after luaF_newCclosure call
*/
#define clvalue_f(o) (*(lua_CFunction*)(o + 0x18))

#define iscfunction(o) (ttype(o) == LUA_TFUNCTION && clvalue_isc(clvalue(o)))


// clang-format on

namespace spiral::lua {

int lua_ref(uint8_t *L, int idx);
// NOTE: doesn't push nil
void lua_pushstring(uint8_t *L, const char *str);

lua_CFunction lua_tocfunction(uint8_t *L, int idx);

int luaL_checkboolean(uint8_t *L, int narg);

}  // namespace spiral::lua
