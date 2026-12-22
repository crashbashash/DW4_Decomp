namespace Gap {
namespace Sg {

igMetaObject *igAnimationStateList::_Meta;

igMetaObject *igAnimationStateList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationStateList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationStateList::retrieveVTablePointer()
{
    igAnimationStateList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationStateList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationStateList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationState::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationStateList",
        sizeof(igAnimationStateList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
