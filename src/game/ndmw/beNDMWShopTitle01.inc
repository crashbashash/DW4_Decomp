namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopTitle01::_Meta;

beNDMWShopTitle01 *beNDMWShopTitle01::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopTitle01 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopTitle01::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopTitle01::retrieveVTablePointer()
{
    beNDMWShopTitle01 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopTitle01::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopTitle01::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowTitle::arkRegisterInternal,
        beNDMWWindowTitle::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopTitle01",
        sizeof(beNDMWShopTitle01),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

