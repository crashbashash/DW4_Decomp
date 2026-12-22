namespace Gap {
namespace Sg {

igMetaObject *igSkeletonBoneInfoList::_Meta;

igMetaObject *igSkeletonBoneInfoList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igSkeletonBoneInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igSkeletonBoneInfoList::retrieveVTablePointer()
{
    igSkeletonBoneInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igSkeletonBoneInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igSkeletonBoneInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSkeletonBoneInfo::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igSkeletonBoneInfoList",
        sizeof(igSkeletonBoneInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
