bool g_DataPumpLibrary_registered;

void Gap::_libIGDataPump_Init()
{
    if (g_DataPumpLibrary_registered == 0) {
        g_DataPumpLibrary_registered = 1;
    }
}
