namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlDiskSell::_Meta;
igMetaField *beNDMWShopCtrlDiskSell::k_diskIdList;
igMetaField *beNDMWShopCtrlDiskSell::k_cursor;
igMetaField *beNDMWShopCtrlDiskSell::k_maxSell;
igMetaField *beNDMWShopCtrlDiskSell::k_kazu;
igMetaField *beNDMWShopCtrlDiskSell::k_tanka;

beNDMWShopCtrlDiskSell *beNDMWShopCtrlDiskSell::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopCtrlDiskSell *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopCtrlDiskSell::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlDiskSell::retrieveVTablePointer()
{
    beNDMWShopCtrlDiskSell temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopCtrlDiskSell::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopCtrlDiskSell::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopCtrlDiskSell",
        sizeof(beNDMWShopCtrlDiskSell),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopCtrlDiskSell::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_diskIdList", "_cursor", "_maxSell", "_kazu", "_tanka" };
    static igMetaField **enumStorage[] = { &k_diskIdList, &k_cursor, &k_maxSell, &k_kazu, &k_tanka };
    static int offsets[] = { 84, 88, 92, 96, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

