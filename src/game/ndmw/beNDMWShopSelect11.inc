namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect11::_Meta;

beNDMWShopSelect11 *beNDMWShopSelect11::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopSelect11 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopSelect11::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect11::retrieveVTablePointer()
{
    beNDMWShopSelect11 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopSelect11::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopSelect11::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopSelect11",
        sizeof(beNDMWShopSelect11),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

