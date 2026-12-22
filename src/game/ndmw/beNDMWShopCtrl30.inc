namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrl30::_Meta;
igMetaField *beNDMWShopCtrl30::k_bankMenu;

beNDMWShopCtrl30 *beNDMWShopCtrl30::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrl30 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopCtrl30::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrl30::retrieveVTablePointer()
{
    beNDMWShopCtrl30 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrl30::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrl30::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrl30",
        sizeof(beNDMWShopCtrl30),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShopCtrl30::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_bankMenu" };
    static igMetaField **enumStorage[] = { &k_bankMenu };
    static int offsets[] = { 84 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

