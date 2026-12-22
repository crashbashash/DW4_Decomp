#include "dw4/core/igFile.h"
#include "src/engine/lua/LuaLibrary.h"

/* The game's lua_dofile: Lua's own reads through stdio, this one through an igFile. */
int lua_dofile(lua_State *L, const char *filename) {
    igSmartPointer<igFile> file(igFile::_instantiateRef());

    if (file->fopen(filename, "rb") == 0) {
        return LUA_ERRFILE;
    }
    file->fseek(0, SEEK_END);
    int size = file->ftell();
    char *buffer = (char *)luaM_realloc(L, 0, size);
    if (buffer == 0) {
        file->fclose();
        return LUA_ERRMEM;
    }
    file->fseek(0, SEEK_SET);
    file->fread(buffer, size, 1);
    file->fclose();
    int result = lua_dobuffer(L, buffer, size, filename);
    luaM_realloc(L, buffer, 0);
    return result;
}
