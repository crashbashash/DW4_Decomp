bool g_InsightLibrary_registered;

void Gap::_libIGInsight_Init()
{
    if (!g_InsightLibrary_registered) {
        g_InsightLibrary_registered = 1;
    }
}

