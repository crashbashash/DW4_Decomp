namespace Gap {
namespace Sg {

igMetaObject *igTextureMatrixAttrPool::_Meta;

igMetaObject *igTextureMatrixAttrPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igTextureMatrixAttrPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTextureMatrixAttrPool::retrieveVTablePointer()
{
    igTextureMatrixAttrPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTextureMatrixAttrPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTextureMatrixAttrPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTextureMatrixAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igTextureMatrixAttrPool",
        sizeof(igTextureMatrixAttrPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
