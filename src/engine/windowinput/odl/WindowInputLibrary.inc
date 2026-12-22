bool g_WindowInputLibrary_registered;

void Gap::_libIGDisplay_Init()
{
    if (g_WindowInputLibrary_registered == 0) {
        g_WindowInputLibrary_registered = 1;
    }
}
