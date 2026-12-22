bool g_InsightLibrary_registered;

void InsightLibrary_MarkRegistered(void) {
    if (g_InsightLibrary_registered == 0) {
        g_InsightLibrary_registered = 1;
    }
}

/* Retail's out-of-line copy of igInfoManager's destructor; nothing in this library destroys a manager. */
void *igInfoManager_Destroy(igInfoManager *manager, short flags) {
    if (manager != 0) {
        *(int **)manager = g_igInfoManager_vtable;
        if (manager != 0) {
            *(int **)manager = g_igNamedObject_vtable;
            if (&manager->_name) {
                releaseString(manager->_name);
            }
        }
        if (flags > 0) {
            Gap::Core::igObject::operator delete(manager);
        }
    }
    return manager;
}

