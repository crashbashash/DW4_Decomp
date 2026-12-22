namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect34::_Meta;

beNDMWShopSelect34 *beNDMWShopSelect34::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopSelect34 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopSelect34::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect34::retrieveVTablePointer()
{
    beNDMWShopSelect34 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopSelect34::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopSelect34::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopSelect34",
        sizeof(beNDMWShopSelect34),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

