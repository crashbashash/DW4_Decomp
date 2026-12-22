namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrl10::_Meta;
igMetaField *beNDMWShopCtrl10::k_xdataMenu;
igMetaField *beNDMWShopCtrl10::k_parameter;

beNDMWShopCtrl10 *beNDMWShopCtrl10::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrl10 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopCtrl10::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrl10::retrieveVTablePointer()
{
    beNDMWShopCtrl10 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrl10::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrl10::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrl10",
        sizeof(beNDMWShopCtrl10),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShopCtrl10::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_xdataMenu", "_parameter" };
    static igMetaField **enumStorage[] = { &k_xdataMenu, &k_parameter };
    static int offsets[] = { 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

