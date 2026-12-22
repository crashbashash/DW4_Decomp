igMetaObject *g_beNDMWShopCtrlDigilabo_metaObject;
igMetaField *g_beNDMWShopCtrlDigilabo_playerNoListMetaField;
igMetaField *g_beNDMWShopCtrlDigilabo_digimonNoListMetaField;
igMetaField *g_beNDMWShopCtrlDigilabo_wpuNoListListMetaField;
igMetaField *g_beNDMWShopCtrlDigilabo_isDigimonChangeMetaField;
igMetaField *g_beNDMWShopCtrlDigilabo_isWeaponChangeMetaField;
igMetaField *g_beNDMWShopCtrlDigilabo_topMenuMetaField;
igMetaField *g_beNDMWShopCtrlDigilabo_isDemoRunMetaField;

beNDMWShopCtrlDigilabo *beNDMWShopCtrlDigilabo_Create(int allocator) {
    beNDMWShopCtrlDigilabo_EnsureRegistered();
    return (beNDMWShopCtrlDigilabo *)igMetaObject_CreateInstance(g_beNDMWShopCtrlDigilabo_metaObject, (igMemoryPoolView *)allocator);
}

igMetaObject *beNDMWShopCtrlDigilabo_GetMetaObject(void) {
    igMetaObject *g = g_beNDMWShopCtrlDigilabo_metaObject;
    int t;
    if (!g || !(t = (g->_validity & 4) != 0))
        beNDMWShopCtrlDigilabo_EnsureRegistered();
    return g_beNDMWShopCtrlDigilabo_metaObject;
}

int beNDMWShopCtrlDigilabo_GetVTable(void) {
    beNDMWShopCtrlDigilabo obj;
    int vtable;

    igObject_InitHeader(&obj);
    obj._subWindow = 0;
    obj._mother = 0;
    obj._textCloseTypeList = 0;
    obj._textCloseNameList = 0;
    obj._modelCloseInfoNameList = 0;
    obj._modelCloseRamNoList = 0;
    obj._modelCloseSeqNameList = 0;
    *(int **)&obj._vtable = &g_beNDMWShopCtrlDigilabo_vtable[0];
    obj._playerNoList = 0;
    obj._digimonNoList = 0;
    obj._wpuNoListList = 0;
    vtable = *(int *)((char *)&obj + g_objectSystem->vtableProbeOffset);
    *(int **)&obj._vtable = &g_beNDMWShopCtrlDigilabo_vtable[0];
    igSmartPointer_igIntListList_Destruct((igSmartPointer<igObject> *)&obj._wpuNoListList, -1);
    igSmartPointer_igIntList_Destruct((igSmartPointer<igObject> *)&obj._digimonNoList, -1);
    igSmartPointer_igIntList_Destruct((igSmartPointer<igObject> *)&obj._playerNoList, -1);
    beNDMWWindowCtrl_Destroy((beNDMWWindowCtrl *)&obj, (long long)0);
    return vtable;
}

void beNDMWShopCtrlDigilabo_EnsureRegistered(void)
{
    igMetaObject_RunStaticInit(beNDMWShopCtrlDigilabo_Register);
}

static igMetaObjectCallback g_beNDMWShopCtrlDigilabo_callbackList[] = { Gap::Core::igIntList::arkRegister, Gap::Core::igIntListList::arkRegister, 0 };

CallbackArray *beNDMWShopCtrlDigilabo_Register(void) {
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        0, /* abstract */
        &g_beNDMWShopCtrlDigilabo_metaObject,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        beNDMWShopCtrlDigilabo_GetMetaObjectFunction,
        "beNDMWShopCtrlDigilabo",
        0x6c, /* instance size */
        beNDMWShopCtrlDigilabo_GetVTable,
        beNDMWShopCtrlDigilabo_InitFields,
        0, /* extra callback item */
        g_beNDMWShopCtrlDigilabo_callbackList /* callback list */
    );
}

void beNDMWShopCtrlDigilabo_GetMetaObjectFunction(void)
{
    beNDMWShopCtrlDigilabo_GetMetaObject();
}

static FieldFactory g_beNDMWShopCtrlDigilabo_ctorTable[] = {
    igObjectRefMetaField_Create,
    igObjectRefMetaField_Create,
    igObjectRefMetaField_Create,
    igBoolMetaField_Create,
    igBoolMetaField_Create,
    igIntMetaField_Create,
    igBoolMetaField_Create,
};
static const char *g_beNDMWShopCtrlDigilabo_fieldTable[] = {
    "_playerNoList",
    "_digimonNoList",
    "_wpuNoListList",
    "_isDigimonChange",
    "_isWeaponChange",
    "_topMenu",
    "_isDemoRun",
};
static igMetaField **g_beNDMWShopCtrlDigilabo_fieldHandles[] = {
    &g_beNDMWShopCtrlDigilabo_playerNoListMetaField,
    &g_beNDMWShopCtrlDigilabo_digimonNoListMetaField,
    &g_beNDMWShopCtrlDigilabo_wpuNoListListMetaField,
    &g_beNDMWShopCtrlDigilabo_isDigimonChangeMetaField,
    &g_beNDMWShopCtrlDigilabo_isWeaponChangeMetaField,
    &g_beNDMWShopCtrlDigilabo_topMenuMetaField,
    &g_beNDMWShopCtrlDigilabo_isDemoRunMetaField,
};
static int g_beNDMWShopCtrlDigilabo_fieldOffsets[] = {
    84,
    88,
    92,
    96,
    97,
    100,
    104,
};

void beNDMWShopCtrlDigilabo_InitFields(void) {
    int base;
    void *wpuNoListList;
    void *digimonNoList;
    void *playerNoList;
    igMetaObject *meta;

    meta = g_beNDMWShopCtrlDigilabo_metaObject;
    base = igMetaObject_GetFieldCount(meta);
    igMetaObject_CreateFields(meta, g_beNDMWShopCtrlDigilabo_ctorTable, 7);
    playerNoList = (void *)(igMetaObject_GetFieldAt(meta, base));
    ((igObjectRefMetaField *)playerNoList)->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    ((igRefMetaField *)playerNoList)->_construct = 1;
    digimonNoList = (void *)(igMetaObject_GetFieldAt(meta, base + 1));
    ((igObjectRefMetaField *)digimonNoList)->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
    ((igRefMetaField *)digimonNoList)->_construct = 1;
    wpuNoListList = (void *)(igMetaObject_GetFieldAt(meta, base + 2));
    ((igObjectRefMetaField *)wpuNoListList)->_metaObject = (int)Gap::Core::igIntListList::getClassTypeLazy();
    ((igRefMetaField *)wpuNoListList)->_construct = 1;
    igMetaObject_NameFields(meta, g_beNDMWShopCtrlDigilabo_fieldTable, g_beNDMWShopCtrlDigilabo_fieldHandles, g_beNDMWShopCtrlDigilabo_fieldOffsets, base);
}

