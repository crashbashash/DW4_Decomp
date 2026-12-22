namespace Gap {
namespace Bec {

igMetaObject *beLightCtrl::_Meta;

beLightCtrl *beLightCtrl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beLightCtrl *)_Meta->createInstance(pool);
}

igMetaObject *beLightCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beLightCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beLightCtrl::retrieveVTablePointer()
{
    beLightCtrl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beLightCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beLightCtrl::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beLightCtrl",
        sizeof(beLightCtrl),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

