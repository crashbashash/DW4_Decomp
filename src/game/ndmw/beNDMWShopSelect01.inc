namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect01::_Meta;

beNDMWShopSelect01 *beNDMWShopSelect01::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopSelect01 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopSelect01::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect01::retrieveVTablePointer()
{
    beNDMWShopSelect01 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopSelect01::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopSelect01::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopSelect01",
        sizeof(beNDMWShopSelect01),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

