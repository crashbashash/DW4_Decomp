namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrl50::_Meta;
igMetaField *beNDMWShopCtrl50::k_cursor;
igMetaField *beNDMWShopCtrl50::k_conItemNo;
igMetaField *beNDMWShopCtrl50::k_diskCnt;
igMetaField *beNDMWShopCtrl50::k_kazu;
igMetaField *beNDMWShopCtrl50::k_tanka;

beNDMWShopCtrl50 *beNDMWShopCtrl50::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrl50 *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrl50::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrl50::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrl50",
        sizeof(beNDMWShopCtrl50),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShopCtrl50::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_cursor", "_conItemNo", "_diskCnt", "_kazu", "_tanka" };
    static igMetaField **enumStorage[] = { &k_cursor, &k_conItemNo, &k_diskCnt, &k_kazu, &k_tanka };
    static int offsets[] = { 84, 88, 92, 96, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

