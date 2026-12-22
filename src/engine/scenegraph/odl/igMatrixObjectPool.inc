namespace Gap {
namespace Sg {

igMetaObject *igMatrixObjectPool::_Meta;

igMetaObject *igMatrixObjectPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMatrixObjectPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMatrixObjectPool::retrieveVTablePointer()
{
    igMatrixObjectPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMatrixObjectPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMatrixObjectPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMatrixObject::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igMatrixObjectPool",
        sizeof(igMatrixObjectPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
