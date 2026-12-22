namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelectB0::_Meta;

beNDMWShopSelectB0 *beNDMWShopSelectB0::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopSelectB0 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopSelectB0::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelectB0::retrieveVTablePointer()
{
    beNDMWShopSelectB0 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWShopSelectB0::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopSelectB0::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowSelect::arkRegisterInternal,
        beNDMWWindowSelect::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopSelectB0",
        sizeof(beNDMWShopSelectB0),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

