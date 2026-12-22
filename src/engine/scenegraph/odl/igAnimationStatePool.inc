namespace Gap {
namespace Sg {

igMetaObject *igAnimationStatePool::_Meta;

igAnimationStatePool *igAnimationStatePool::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igAnimationStatePool *)_Meta->createInstance(pool);
}

igMetaObject *igAnimationStatePool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationStatePool::retrieveVTablePointer()
{
    igAnimationStatePool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationStatePool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationStatePool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationState::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectPool::arkRegisterInternal,
        igObjectPool::getClassMeta,
        getClassMetaSafe,
        "igAnimationStatePool",
        sizeof(igAnimationStatePool),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
