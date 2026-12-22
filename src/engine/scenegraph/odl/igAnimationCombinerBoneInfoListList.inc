namespace Gap {
namespace Sg {

igMetaObject *igAnimationCombinerBoneInfoListList::_Meta;

igMetaObject *igAnimationCombinerBoneInfoListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationCombinerBoneInfoListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationCombinerBoneInfoListList::retrieveVTablePointer()
{
    igAnimationCombinerBoneInfoListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationCombinerBoneInfoListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationCombinerBoneInfoListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationCombinerBoneInfoList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationCombinerBoneInfoListList",
        sizeof(igAnimationCombinerBoneInfoListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
