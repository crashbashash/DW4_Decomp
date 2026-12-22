namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlEBullet::_Meta;

beNDMWMdlEBullet *beNDMWMdlEBullet::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlEBullet *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlEBullet::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlEBullet::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlEBullet::retrieveVTablePointer()
{
    beNDMWMdlEBullet temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlEBullet::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlEBullet::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrl::arkRegisterInternal,
        beModelCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlEBullet",
        sizeof(beNDMWMdlEBullet),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

