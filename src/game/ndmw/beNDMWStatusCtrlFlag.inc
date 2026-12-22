igMetaObject *g_beNDMWStatusCtrlFlag_metaObject;
igMetaField *g_beNDMWStatusCtrlFlag_impItemsMetaField;

beNDMWStatusCtrlFlag *beNDMWStatusCtrlFlag_Create(int allocator) {
    beNDMWStatusCtrlFlag_EnsureRegistered();
    return (beNDMWStatusCtrlFlag *)igMetaObject_CreateInstance(g_beNDMWStatusCtrlFlag_metaObject, (igMemoryPoolView *)allocator);
}

igMetaObject *beNDMWStatusCtrlFlag_GetMetaObject(void) {
    igMetaObject *g = g_beNDMWStatusCtrlFlag_metaObject;
    int t;
    if (!g || !(t = (g->_validity & 4) != 0))
        beNDMWStatusCtrlFlag_EnsureRegistered();
    return g_beNDMWStatusCtrlFlag_metaObject;
}

int beNDMWStatusCtrlFlag_GetVTable(void) {
    beNDMWStatusCtrlFlag obj;
    int vtable;
    int *impItemsRef;

    igObject_InitHeader(&obj);
    obj._subWindow = 0;
    obj._mother = 0;
    obj._textCloseTypeList = 0;
    obj._textCloseNameList = 0;
    obj._modelCloseInfoNameList = 0;
    obj._modelCloseRamNoList = 0;
    obj._modelCloseSeqNameList = 0;
    *(int **)&obj._vtable = &g_beNDMWStatusCtrlFlag_vtable[0];
    impItemsRef = &obj._impItems;
    *impItemsRef = 0;
    vtable = *(int *)((char *)&obj + g_objectSystem->vtableProbeOffset);
    *(int **)&obj._vtable = &g_beNDMWStatusCtrlFlag_vtable[0];
    igSmartPointer_igIntList_Destruct((igSmartPointer<igObject> *)impItemsRef, -1);
    beNDMWWindowCtrl_Destroy((beNDMWWindowCtrl *)&obj, (long long)0);
    return vtable;
}

void beNDMWStatusCtrlFlag_EnsureRegistered(void)
{
    igMetaObject_RunStaticInit(beNDMWStatusCtrlFlag_Register);
}

static igMetaObjectCallback g_beNDMWStatusCtrlFlag_callbackList[] = { Gap::Core::igIntList::arkRegister, 0 };

CallbackArray *beNDMWStatusCtrlFlag_Register(void) {
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        0, /* abstract */
        &g_beNDMWStatusCtrlFlag_metaObject,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        beNDMWStatusCtrlFlag_GetMetaObjectFunction,
        "beNDMWStatusCtrlFlag",
        0x58, /* instance size */
        beNDMWStatusCtrlFlag_GetVTable,
        beNDMWStatusCtrlFlag_InitFields,
        0, /* extra callback item */
        g_beNDMWStatusCtrlFlag_callbackList /* callback list */
    );
}

void beNDMWStatusCtrlFlag_GetMetaObjectFunction(void)
{
    beNDMWStatusCtrlFlag_GetMetaObject();
}

static FieldFactory g_beNDMWStatusCtrlFlag_ctorTable[] = {
    igObjectRefMetaField_Create,
};
static const char *g_beNDMWStatusCtrlFlag_fieldTable[] = {
    "_impItems",
};
static igMetaField **g_beNDMWStatusCtrlFlag_fieldHandles[] = {
    &g_beNDMWStatusCtrlFlag_impItemsMetaField,
};
static int g_beNDMWStatusCtrlFlag_fieldOffsets[] = {
    84,
};

void beNDMWStatusCtrlFlag_InitFields(void) {
    int base;
    void *impItems;
    igMetaObject *meta;

    meta = g_beNDMWStatusCtrlFlag_metaObject;
    base = igMetaObject_GetFieldCount(meta);
    igMetaObject_CreateFields(meta, g_beNDMWStatusCtrlFlag_ctorTable, 1);
    impItems = (void *)(igMetaObject_GetFieldAt(meta, base));
    ((igObjectRefMetaField *)impItems)->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    ((igRefMetaField *)impItems)->_construct = 1;
    igMetaObject_NameFields(meta, g_beNDMWStatusCtrlFlag_fieldTable, g_beNDMWStatusCtrlFlag_fieldHandles, g_beNDMWStatusCtrlFlag_fieldOffsets, base);
}

