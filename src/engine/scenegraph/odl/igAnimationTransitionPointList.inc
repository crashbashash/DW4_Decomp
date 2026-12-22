namespace Gap {
namespace Sg {

igMetaObject *igAnimationTransitionPointList::_Meta;

igMetaObject *igAnimationTransitionPointList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationTransitionPointList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationTransitionPointList::retrieveVTablePointer()
{
    igAnimationTransitionPointList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationTransitionPointList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationTransitionPointList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationTransitionPoint::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationTransitionPointList",
        sizeof(igAnimationTransitionPointList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
