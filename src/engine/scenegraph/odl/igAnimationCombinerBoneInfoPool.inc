namespace Gap {
namespace Sg {

igMetaObject *igAnimationCombinerBoneInfoPool::_Meta;

igAnimationCombinerBoneInfoPool *igAnimationCombinerBoneInfoPool::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAnimationCombinerBoneInfoPool *)_Meta->createInstance(pool);
}

igMetaObject *igAnimationCombinerBoneInfoPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationCombinerBoneInfoPool::retrieveVTablePointer()
{
    igAnimationCombinerBoneInfoPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationCombinerBoneInfoPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationCombinerBoneInfoPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationCombinerBoneInfo::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igAnimationCombinerBoneInfoPool",
        sizeof(igAnimationCombinerBoneInfoPool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
