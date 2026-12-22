namespace Gap {
namespace Sg {

igMetaObject *igTimeAttrPool::_Meta;

igMetaObject *igTimeAttrPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTimeAttrPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTimeAttrPool::retrieveVTablePointer()
{
    igTimeAttrPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTimeAttrPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTimeAttrPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTimeAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igTimeAttrPool",
        sizeof(igTimeAttrPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
