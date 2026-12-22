namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelectA0::_Meta;

beNDMWShopSelectA0 *beNDMWShopSelectA0::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopSelectA0 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopSelectA0::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelectA0::retrieveVTablePointer()
{
    beNDMWShopSelectA0 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopSelectA0::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopSelectA0::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopSelectA0",
        sizeof(beNDMWShopSelectA0),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

