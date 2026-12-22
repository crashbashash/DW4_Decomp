bool g_InsightLibrary_registered;

void Gap::_libIGInsight_Init()
{
    if (g_InsightLibrary_registered == 0) {
        g_InsightLibrary_registered = 1;
    }
}

/* Retail's file holds the destructor and the vtable of igInfoManager, which only a use of them puts there; the function
 * that used them is not in the executable, and what it was is not known. */
void igInfoManager_DeleteArray(igInfoManager *managers)
{
    delete[] managers;
}

