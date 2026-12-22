namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrl50::_Meta;
igMetaField *beNDMWShopCtrl50::k_cursor;
igMetaField *beNDMWShopCtrl50::k_conItemNo;
igMetaField *beNDMWShopCtrl50::k_diskCnt;
igMetaField *beNDMWShopCtrl50::k_kazu;
igMetaField *beNDMWShopCtrl50::k_tanka;

beNDMWShopCtrl50 *beNDMWShopCtrl50::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopCtrl50 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopCtrl50::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrl50::retrieveVTablePointer()
{
    beNDMWShopCtrl50 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopCtrl50::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopCtrl50::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopCtrl50",
        sizeof(beNDMWShopCtrl50),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShopCtrl50::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_cursor", "_conItemNo", "_diskCnt", "_kazu", "_tanka" };
    static igMetaField **enumStorage[] = { &k_cursor, &k_conItemNo, &k_diskCnt, &k_kazu, &k_tanka };
    static int offsets[] = { 84, 88, 92, 96, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

