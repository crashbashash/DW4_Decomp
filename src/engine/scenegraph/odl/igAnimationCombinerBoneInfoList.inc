namespace Gap {
namespace Sg {

igMetaObject *igAnimationCombinerBoneInfoList::_Meta;

igMetaObject *igAnimationCombinerBoneInfoList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationCombinerBoneInfoList::retrieveVTablePointer()
{
    igAnimationCombinerBoneInfoList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationCombinerBoneInfoList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationCombinerBoneInfoList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationCombinerBoneInfo::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationCombinerBoneInfoList",
        sizeof(igAnimationCombinerBoneInfoList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
