namespace Gap {
namespace Sg {

igMetaObject *igSkeletonList::_Meta;

igMetaObject *igSkeletonList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igSkeletonList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSkeletonList::retrieveVTablePointer()
{
    igSkeletonList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSkeletonList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSkeletonList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSkeleton::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igSkeletonList",
        sizeof(igSkeletonList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
