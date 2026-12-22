namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect52::_Meta;

beNDMWShopSelect52 *beNDMWShopSelect52::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopSelect52 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopSelect52::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect52::retrieveVTablePointer()
{
    beNDMWShopSelect52 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopSelect52::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopSelect52::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopSelect52",
        sizeof(beNDMWShopSelect52),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

