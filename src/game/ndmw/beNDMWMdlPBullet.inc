namespace Gap {
namespace Bec {

igMetaObject *beNDMWMdlPBullet::_Meta;

beNDMWMdlPBullet *beNDMWMdlPBullet::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMdlPBullet *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMdlPBullet::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMdlPBullet::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMdlPBullet::retrieveVTablePointer()
{
    beNDMWMdlPBullet temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMdlPBullet::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMdlPBullet::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beModelCtrl::arkRegisterInternal,
        beModelCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWMdlPBullet",
        sizeof(beNDMWMdlPBullet),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

