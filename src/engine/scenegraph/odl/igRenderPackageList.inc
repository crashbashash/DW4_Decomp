namespace Gap {
namespace Sg {

igMetaObject *igRenderPackageList::_Meta;

igMetaObject *igRenderPackageList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igRenderPackageList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igRenderPackageList::retrieveVTablePointer()
{
    igRenderPackageList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igRenderPackageList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igRenderPackageList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igRenderPackage::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNonRefCountedObjectList::arkRegisterInternal,
        igNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "igRenderPackageList",
        sizeof(igRenderPackageList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
