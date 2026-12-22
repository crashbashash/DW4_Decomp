namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlSell::_Meta;

beNDMWShopCtrlSell *beNDMWShopCtrlSell::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrlSell *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopCtrlSell::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlSell::retrieveVTablePointer()
{
    beNDMWShopCtrlSell temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrlSell::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrlSell::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrlSell",
        sizeof(beNDMWShopCtrlSell),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

