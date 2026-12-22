namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopTitle00::_Meta;

beNDMWShopTitle00 *beNDMWShopTitle00::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopTitle00 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopTitle00::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopTitle00::retrieveVTablePointer()
{
    beNDMWShopTitle00 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopTitle00::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopTitle00::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowTitle::arkRegisterInternal,
        beNDMWWindowTitle::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopTitle00",
        sizeof(beNDMWShopTitle00),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

