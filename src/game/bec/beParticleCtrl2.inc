namespace Gap {
namespace Bec {

igMetaObject *beParticleCtrl2::_Meta;

beParticleCtrl2 *beParticleCtrl2::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beParticleCtrl2 *)_Meta->createInstance(pool);
}

igMetaObject *beParticleCtrl2::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beParticleCtrl2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beParticleCtrl2::retrieveVTablePointer()
{
    beParticleCtrl2 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beParticleCtrl2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beParticleCtrl2::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beParticleCtrl2",
        sizeof(beParticleCtrl2),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

