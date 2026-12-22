unsigned char g_InsightLibrary_registered;

void InsightLibrary_MarkRegistered(void) {
    if (g_InsightLibrary_registered == 0) {
        g_InsightLibrary_registered = 1;
    }
}

/* Retail's out-of-line copy of igInfoManager's destructor; nothing in this library destroys a manager. */
void *igInfoManager_Destroy(igInfoManager *manager, short flags) {
    if (manager != 0) {
        manager->_vtable = (int)g_igInfoManager_vtable;
        if (manager != 0) {
            manager->_vtable = (int)g_igNamedObject_vtable;
            if (&manager->_name) {
                releaseString((const char *)manager->_name);
            }
        }
        if (flags > 0) {
            Memory_FreeBufferAliasC(manager);
        }
    }
    return manager;
}

/* Retail's out-of-line copy of igInfoManager::getClassMeta; no unit that builds it takes its address here. */
extern "C" igMetaObject *igInfoManager_GetPublishedMetaObject(void) {
    return Gap::Insight::igInfoManager::getClassMeta();
}
