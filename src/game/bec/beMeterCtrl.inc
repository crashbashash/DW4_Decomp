namespace Gap {
namespace Bec {

igMetaObject *beMeterCtrl::_Meta;

beMeterCtrl *beMeterCtrl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beMeterCtrl *)_Meta->createInstance(pool);
}

igMetaObject *beMeterCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMeterCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMeterCtrl::retrieveVTablePointer()
{
    beMeterCtrl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMeterCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMeterCtrl::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beMeterCtrl",
        sizeof(beMeterCtrl),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

