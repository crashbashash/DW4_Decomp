namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlEditBit::_Meta;
igMetaField *beNDMWShopCtrlEditBit::k_editBit;
igMetaField *beNDMWShopCtrlEditBit::k_editMax;

beNDMWShopCtrlEditBit *beNDMWShopCtrlEditBit::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrlEditBit *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopCtrlEditBit::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlEditBit::retrieveVTablePointer()
{
    beNDMWShopCtrlEditBit temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrlEditBit::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrlEditBit::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrlEditBit",
        sizeof(beNDMWShopCtrlEditBit),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShopCtrlEditBit::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_editBit", "_editMax" };
    static igMetaField **enumStorage[] = { &k_editBit, &k_editMax };
    static int offsets[] = { 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

