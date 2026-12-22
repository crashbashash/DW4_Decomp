igMetaObject *g_beSelectCtrl_metaObject;
igMetaField *g_beSelectCtrl_padManagerMetaField;
igMetaField *g_beSelectCtrl_isEnableCtrlMetaField;

beSelectCtrl *beSelectCtrl_CreateInstance(int allocator) {
    beSelectCtrl_EnsureRegistered();
    return (beSelectCtrl *)igMetaObject_CreateInstance(g_beSelectCtrl_metaObject, (igMemoryPoolView *)allocator);
}

igMetaObject *beSelectCtrl_GetOrCreateMetaObject(void) {
    if (g_beSelectCtrl_metaObject == 0) {
        g_beSelectCtrl_metaObject = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    }
    return g_beSelectCtrl_metaObject;
}

void *beSelectCtrl_GetMetaObject(void) {
    igMetaObject *g = g_beSelectCtrl_metaObject;
    if (!g || ((g->_validity & 4) != 0) == false) {
        beSelectCtrl_EnsureRegistered();
    }
    return g_beSelectCtrl_metaObject;
}

int beSelectCtrl_GetVTable(void) {
    beSelectCtrl obj;
    int vtable;
    igObject **infoListSlot;
    char **nameSlot;

    igObject_InitHeader(&obj);
    nameSlot = (char **)&obj._name;
    *nameSlot = 0;
    obj._vtable = (int)&g_beBaseInfoManager_vtable[0];
    infoListSlot = (igObject **)&obj._infoList;
    *infoListSlot = 0;
    obj._vtable = (int)&g_beSelectCtrl_vtable[0];
    vtable = *(int *)((char *)&obj + g_objectSystem->vtableProbeOffset);
    obj._vtable = (int)&g_beBaseInfoManager_vtable[0];
    igObjectRef_Release(infoListSlot);
    obj._vtable = (int)&g_igNamedObject_vtable[0];
    igStringRef_Release(nameSlot);
    return vtable;
}

void beSelectCtrl_EnsureRegistered(void)
{
    igMetaObject_RunStaticInit(beSelectCtrl_Register);
}

static igMetaObjectCallback g_beSelectCtrl_callbackList[] = { bePadManager_EnsureRegistered, 0 };

CallbackArray *beSelectCtrl_Register(void) {
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        0, /* abstract */
        &g_beSelectCtrl_metaObject,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager_GetPublishedMetaObject,
        beSelectCtrl_GetMetaObjectFunction,
        "beSelectCtrl",
        0x28, /* instance size */
        beSelectCtrl_GetVTable,
        beSelectCtrl_InitFields,
        0, /* extra callback item */
        g_beSelectCtrl_callbackList /* callback list */
    );
}

void beSelectCtrl_GetMetaObjectFunction(void)
{
    beSelectCtrl_GetMetaObject();
}

static FieldFactory g_beSelectCtrl_ctorTable[] = {
    igObjectRefMetaField_Create,
    igBoolMetaField_Create,
};
static const char *g_beSelectCtrl_fieldTable[] = {
    "_padManager",
    "_isEnableCtrl",
};
static igMetaField **g_beSelectCtrl_fieldHandles[] = {
    &g_beSelectCtrl_padManagerMetaField,
    &g_beSelectCtrl_isEnableCtrlMetaField,
};
static int g_beSelectCtrl_fieldOffsets[] = {
    32,
    36,
};

void beSelectCtrl_InitFields(void) {
    int base;
    void *padManager;
    igMetaObject *meta;

    meta = g_beSelectCtrl_metaObject;
    base = igMetaObject_GetFieldCount(meta);
    igMetaObject_CreateFields(meta, g_beSelectCtrl_ctorTable, 2);
    padManager = (void *)(igMetaObject_GetFieldAt(meta, base));
    ((igObjectRefMetaField *)padManager)->_metaObject = (int)bePadManager_GetOrCreateMetaObject();
    ((igObjectRefMetaField *)padManager)->_refCounted = 0;
    ((Gap::Core::igBoolMetaField *)(igMetaObject_GetFieldAt(meta, base + 1)))->setDefault(1);
    igMetaObject_NameFields(meta, g_beSelectCtrl_fieldTable, g_beSelectCtrl_fieldHandles, g_beSelectCtrl_fieldOffsets, base);
}

