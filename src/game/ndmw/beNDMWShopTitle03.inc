namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopTitle03::_Meta;

beNDMWShopTitle03 *beNDMWShopTitle03::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopTitle03 *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWShopTitle03::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopTitle03::retrieveVTablePointer()
{
    beNDMWShopTitle03 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWShopTitle03::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopTitle03::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowTitle::arkRegisterInternal,
        beNDMWWindowTitle::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopTitle03",
        sizeof(beNDMWShopTitle03),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

