namespace Gap {
namespace Bec {

igMetaObject *beActionStarter::_Meta;

beActionStarter *beActionStarter::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beActionStarter *)_Meta->createInstance(pool);
}

igMetaObject *beActionStarter::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beActionStarter::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beActionStarter::retrieveVTablePointer()
{
    beActionStarter temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beActionStarter::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beActionStarter::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beActionStarter",
        sizeof(beActionStarter),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

