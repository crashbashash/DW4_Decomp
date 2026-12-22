namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlA2::_Meta;

beNDMWShopCtrlA2 *beNDMWShopCtrlA2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrlA2 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopCtrlA2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlA2::retrieveVTablePointer()
{
    beNDMWShopCtrlA2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrlA2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrlA2::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrlA2",
        sizeof(beNDMWShopCtrlA2),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

