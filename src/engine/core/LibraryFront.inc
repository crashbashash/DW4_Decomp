bool g_CoreLibrary_registered;

void CoreLibrary_MarkRegistered(void) {
    if (g_CoreLibrary_registered == 0) {
        g_CoreLibrary_registered = 1;
        igThreadManager::arkRegister();
        igThreadList::arkRegister();
        igThread::arkRegister();
        igErrorHandler::arkRegister();
        igContextExt::arkRegister();
    }
}

