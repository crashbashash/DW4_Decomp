bool g_LuaLibrary_registered;

void Gap::_libIGLua_Init()
{
    if (g_LuaLibrary_registered == 0) {
        g_LuaLibrary_registered = 1;
    }
}
