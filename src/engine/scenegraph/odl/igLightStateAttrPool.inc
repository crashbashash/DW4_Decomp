namespace Gap {
namespace Sg {

igMetaObject *igLightStateAttrPool::_Meta;

igMetaObject *igLightStateAttrPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLightStateAttrPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLightStateAttrPool::retrieveVTablePointer()
{
    igLightStateAttrPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLightStateAttrPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLightStateAttrPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLightStateAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igLightStateAttrPool",
        sizeof(igLightStateAttrPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
