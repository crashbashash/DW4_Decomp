namespace Gap {
namespace Bec {

igMetaObject *beDBManager::_Meta;

beDBManager *beDBManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beDBManager *)_Meta->createInstance(pool);
}

igMetaObject *beDBManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beDBManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDBManager::retrieveVTablePointer()
{
    beDBManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beDBManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDBManager::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beDBManager",
        sizeof(beDBManager),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

