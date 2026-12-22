namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlDiskSell::_Meta;
igMetaField *beNDMWShopCtrlDiskSell::k_diskIdList;
igMetaField *beNDMWShopCtrlDiskSell::k_cursor;
igMetaField *beNDMWShopCtrlDiskSell::k_maxSell;
igMetaField *beNDMWShopCtrlDiskSell::k_kazu;
igMetaField *beNDMWShopCtrlDiskSell::k_tanka;

beNDMWShopCtrlDiskSell *beNDMWShopCtrlDiskSell::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrlDiskSell *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrlDiskSell::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrlDiskSell::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrlDiskSell",
        sizeof(beNDMWShopCtrlDiskSell),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopCtrlDiskSell::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_diskIdList", "_cursor", "_maxSell", "_kazu", "_tanka" };
    static igMetaField **enumStorage[] = { &k_diskIdList, &k_cursor, &k_maxSell, &k_kazu, &k_tanka };
    static int offsets[] = { 84, 88, 92, 96, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

