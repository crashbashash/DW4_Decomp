namespace Gap {
namespace Sg {

igMetaObject *igProjectionMatrixAttrPool::_Meta;

igMetaObject *igProjectionMatrixAttrPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igProjectionMatrixAttrPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igProjectionMatrixAttrPool::retrieveVTablePointer()
{
    igProjectionMatrixAttrPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igProjectionMatrixAttrPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igProjectionMatrixAttrPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igProjectionMatrixAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igProjectionMatrixAttrPool",
        sizeof(igProjectionMatrixAttrPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
