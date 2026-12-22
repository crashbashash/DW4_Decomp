/* lua.h - stock Lua 4.0.1's API, with the pool the game gave lua_open. */
#ifndef DW4_LUA_LUA_H
#define DW4_LUA_LUA_H

#include "dw4/core/igMemory.h"
#include "dw4/support/gap_classes.h"

/* Stock Lua 4.0.1's API (lua.h, lualib.h), compiled as C++ like the rest of Lua. */
struct lua_State;
typedef int (*lua_CFunction)(lua_State *L);
enum { LUA_TUSERDATA, LUA_TNIL, LUA_TNUMBER, LUA_TSTRING, LUA_TTABLE, LUA_TFUNCTION };
enum { LUA_ERRRUN = 1, LUA_ERRFILE, LUA_ERRSYNTAX, LUA_ERRMEM, LUA_ERRERR };
lua_State *lua_open(int stacksize, igMemoryPool *pool);
void lua_close(lua_State *L);
int lua_gettop(lua_State *L);
void lua_settop(lua_State *L, int index);
void lua_pushvalue(lua_State *L, int index);
void lua_remove(lua_State *L, int index);
void lua_insert(lua_State *L, int index);
int lua_type(lua_State *L, int index);
int lua_tag(lua_State *L, int index);
double lua_tonumber(lua_State *L, int index);
const char *lua_tostring(lua_State *L, int index);
lua_CFunction lua_tocfunction(lua_State *L, int index);
void *lua_touserdata(lua_State *L, int index);
void lua_pushnil(lua_State *L);
void lua_pushnumber(lua_State *L, double n);
void lua_pushstring(lua_State *L, const char *s);
void lua_pushcclosure(lua_State *L, lua_CFunction fn, int n);
void lua_pushusertag(lua_State *L, void *u, int tag);
void lua_gettable(lua_State *L, int index);
void lua_rawget(lua_State *L, int index);
void lua_rawgeti(lua_State *L, int index, int n);
void lua_getglobals(lua_State *L);
int lua_getref(lua_State *L, int ref);
void lua_newtable(lua_State *L);
void lua_settable(lua_State *L, int index);
void lua_rawset(lua_State *L, int index);
void lua_rawseti(lua_State *L, int index, int n);
void lua_settagmethod(lua_State *L, int tag, const char *event);
int lua_ref(lua_State *L, int lock);
int lua_dofile(lua_State *L, const char *filename);
int lua_dostring(lua_State *L, const char *str);
int lua_dobuffer(lua_State *L, const char *buffer, unsigned int size, const char *name);
int lua_newtag(lua_State *L);
void lua_settag(lua_State *L, int tag);
int lua_next(lua_State *L, int index);
int lua_getn(lua_State *L, int index);
void lua_baselibopen(lua_State *L);
void lua_strlibopen(lua_State *L);
void lua_mathlibopen(lua_State *L);

#define lua_pop(L, n) lua_settop(L, -(n)-1)
#define lua_pushcfunction(L, f) lua_pushcclosure(L, f, 0)

#endif
