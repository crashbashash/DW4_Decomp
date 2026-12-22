namespace Gap {
namespace Sg {

igMetaObject *igVertexBlendMatrixAttrPool::_Meta;

igMetaObject *igVertexBlendMatrixAttrPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVertexBlendMatrixAttrPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVertexBlendMatrixAttrPool::retrieveVTablePointer()
{
    igVertexBlendMatrixAttrPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVertexBlendMatrixAttrPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexBlendMatrixAttrPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVertexBlendMatrixAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igVertexBlendMatrixAttrPool",
        sizeof(igVertexBlendMatrixAttrPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
