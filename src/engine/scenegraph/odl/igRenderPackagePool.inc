namespace Gap {
namespace Sg {

igMetaObject *igRenderPackagePool::_Meta;

igMetaObject *igRenderPackagePool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRenderPackagePool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRenderPackagePool::retrieveVTablePointer()
{
    igRenderPackagePool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRenderPackagePool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRenderPackagePool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRenderPackage::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igRenderPackagePool",
        sizeof(igRenderPackagePool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
