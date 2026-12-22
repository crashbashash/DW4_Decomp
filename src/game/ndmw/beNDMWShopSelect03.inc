namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect03::_Meta;

beNDMWShopSelect03 *beNDMWShopSelect03::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopSelect03 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopSelect03::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect03::retrieveVTablePointer()
{
    beNDMWShopSelect03 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopSelect03::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopSelect03::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopSelect03",
        sizeof(beNDMWShopSelect03),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

