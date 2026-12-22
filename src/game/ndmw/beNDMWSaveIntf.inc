igMetaObject *g_beNDMWSaveIntf_metaObject;
igMetaField *g_beNDMWSaveIntf_padManagerMetaField;
igMetaField *g_beNDMWSaveIntf_systemMetaField;
igMetaField *g_beNDMWSaveIntf_kindHardMetaField;

beNDMWSaveIntf *beNDMWSaveIntf_CreateInstance(int allocator) {
    beNDMWSaveIntf_EnsureRegistered();
    return (beNDMWSaveIntf *)igMetaObject_CreateInstance(g_beNDMWSaveIntf_metaObject, (igMemoryPoolView *)allocator);
}

igMetaObject *beNDMWSaveIntf_GetOrCreateMetaObject(void) {
    if (g_beNDMWSaveIntf_metaObject == 0) {
        g_beNDMWSaveIntf_metaObject = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    }
    return g_beNDMWSaveIntf_metaObject;
}

void *beNDMWSaveIntf_GetMetaObject(void) {
    igMetaObject *g = g_beNDMWSaveIntf_metaObject;
    if (!g || ((g->_validity & 4) != 0) == false) {
        beNDMWSaveIntf_EnsureRegistered();
    }
    return g_beNDMWSaveIntf_metaObject;
}

int beNDMWSaveIntf_GetVTable(void) {
    beNDMWSaveIntf obj;
    int vtable;

    igObject_InitHeader(&obj);
    obj._name = 0;
    obj._infoList = 0;
    *(int **)&obj._vtable = &g_beNDMWSaveIntf_vtable[0];
    obj._padManager = 0;
    vtable = *(int *)((char *)&obj + g_objectSystem->vtableProbeOffset);
    *(int **)&obj._vtable = &g_beNDMWSaveIntf_vtable[0];
    igSmartPointer_bePadManager_Destruct((igSmartPointer<igObject> *)&obj._padManager, -1);
    beBaseInfoManager_Destroy((beBaseInfoManager *)&obj, 0);
    return vtable;
}

void beNDMWSaveIntf_EnsureRegistered(void)
{
    igMetaObject_RunStaticInit(beNDMWSaveIntf_Register);
}

static igMetaObjectCallback g_beNDMWSaveIntf_callbackList[] = { Gap::Bec::bePadManager::arkRegister, Gap::Bec::beSystem::arkRegister, 0 };

CallbackArray *beNDMWSaveIntf_Register(void) {
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        0, /* abstract */
        &g_beNDMWSaveIntf_metaObject,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager_GetPublishedMetaObject,
        beNDMWSaveIntf_GetMetaObjectFunction,
        "beNDMWSaveIntf",
        0x2c, /* instance size */
        beNDMWSaveIntf_GetVTable,
        beNDMWSaveIntf_InitFields,
        0, /* extra callback item */
        g_beNDMWSaveIntf_callbackList /* callback list */
    );
}

void beNDMWSaveIntf_GetMetaObjectFunction(void)
{
    beNDMWSaveIntf_GetMetaObject();
}

static FieldFactory g_beNDMWSaveIntf_ctorTable[] = {
    igObjectRefMetaField_Create,
    igObjectRefMetaField_Create,
    igIntMetaField_Create,
};
static const char *g_beNDMWSaveIntf_fieldTable[] = {
    "_padManager",
    "_system",
    "_kindHard",
};
static igMetaField **g_beNDMWSaveIntf_fieldHandles[] = {
    &g_beNDMWSaveIntf_padManagerMetaField,
    &g_beNDMWSaveIntf_systemMetaField,
    &g_beNDMWSaveIntf_kindHardMetaField,
};
static int g_beNDMWSaveIntf_fieldOffsets[] = {
    36,
    32,
    40,
};

void beNDMWSaveIntf_InitFields(void) {
    int base;
    void *system;
    void *padManager;
    igMetaObject *meta;

    meta = g_beNDMWSaveIntf_metaObject;
    base = igMetaObject_GetFieldCount(meta);
    igMetaObject_CreateFields(meta, g_beNDMWSaveIntf_ctorTable, 3);
    padManager = (void *)(igMetaObject_GetFieldAt(meta, base));
    ((igObjectRefMetaField *)padManager)->_metaObject = (int)Gap::Bec::bePadManager::getClassTypeLazy();
    system = (void *)(igMetaObject_GetFieldAt(meta, base + 1));
    ((igObjectRefMetaField *)system)->_metaObject = (int)Gap::Bec::beSystem::getClassTypeLazy();
    ((igObjectRefMetaField *)system)->_refCounted = 0;
    igMetaObject_NameFields(meta, g_beNDMWSaveIntf_fieldTable, g_beNDMWSaveIntf_fieldHandles, g_beNDMWSaveIntf_fieldOffsets, base);
}

