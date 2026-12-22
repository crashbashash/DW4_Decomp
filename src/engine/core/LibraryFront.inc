unsigned char g_CoreLibrary_registered;

void CoreLibrary_MarkRegistered(void) {
    if (g_CoreLibrary_registered == 0) {
        g_CoreLibrary_registered = 1;
        Gap::Core::igThreadManager::arkRegister();
        Gap::Core::igThreadList::arkRegister();
        Gap::Core::igThread::arkRegister();
        Gap::Core::igErrorHandler::arkRegister();
        Gap::Core::igContextExt::arkRegister();
    }
}

