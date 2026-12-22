namespace Gap {
namespace Bec {

igMetaObject *beNumberCtrl::_Meta;

beNumberCtrl *beNumberCtrl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNumberCtrl *)_Meta->createInstance(pool);
}

igMetaObject *beNumberCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNumberCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNumberCtrl::retrieveVTablePointer()
{
    beNumberCtrl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNumberCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNumberCtrl::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNumberCtrl",
        sizeof(beNumberCtrl),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

