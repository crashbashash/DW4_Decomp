namespace Gap {
namespace Sg {

igMetaObject *igBlendMatricesAttrPool::_Meta;

igMetaObject *igBlendMatricesAttrPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBlendMatricesAttrPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBlendMatricesAttrPool::retrieveVTablePointer()
{
    igBlendMatricesAttrPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBlendMatricesAttrPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBlendMatricesAttrPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igBlendMatricesAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igBlendMatricesAttrPool",
        sizeof(igBlendMatricesAttrPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
