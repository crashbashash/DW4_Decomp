namespace Gap {
namespace Sg {

igMetaObject *igModelViewMatrixAttrPool::_Meta;

igMetaObject *igModelViewMatrixAttrPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igModelViewMatrixAttrPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igModelViewMatrixAttrPool::retrieveVTablePointer()
{
    igModelViewMatrixAttrPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igModelViewMatrixAttrPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igModelViewMatrixAttrPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igModelViewMatrixAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igModelViewMatrixAttrPool",
        sizeof(igModelViewMatrixAttrPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
