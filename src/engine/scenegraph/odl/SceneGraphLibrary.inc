bool g_SceneGraphLibrary_registered;

void Gap::_libIGSg_Init()
{
    if (!g_SceneGraphLibrary_registered) {
        g_SceneGraphLibrary_registered = 1;
    }
}
