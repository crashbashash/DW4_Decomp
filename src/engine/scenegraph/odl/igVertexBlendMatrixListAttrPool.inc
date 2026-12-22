namespace Gap {
namespace Sg {

igMetaObject *igVertexBlendMatrixListAttrPool::_Meta;

igMetaObject *igVertexBlendMatrixListAttrPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVertexBlendMatrixListAttrPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVertexBlendMatrixListAttrPool::retrieveVTablePointer()
{
    igVertexBlendMatrixListAttrPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVertexBlendMatrixListAttrPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexBlendMatrixListAttrPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVertexBlendMatrixListAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igVertexBlendMatrixListAttrPool",
        sizeof(igVertexBlendMatrixListAttrPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
