namespace Gap {
namespace Bec {

igMetaObject *beHitLandDeliv::_Meta;

beHitLandDeliv *beHitLandDeliv::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beHitLandDeliv *)_Meta->createInstance(pool);
}

igMetaObject *beHitLandDeliv::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beHitLandDeliv::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandDeliv::retrieveVTablePointer()
{
    beHitLandDeliv temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beHitLandDeliv::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beHitLandDeliv::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beHitLandDeliv",
        sizeof(beHitLandDeliv),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

