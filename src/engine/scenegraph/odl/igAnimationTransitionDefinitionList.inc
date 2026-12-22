namespace Gap {
namespace Sg {

igMetaObject *igAnimationTransitionDefinitionList::_Meta;

igMetaObject *igAnimationTransitionDefinitionList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationTransitionDefinitionList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationTransitionDefinitionList::retrieveVTablePointer()
{
    igAnimationTransitionDefinitionList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationTransitionDefinitionList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationTransitionDefinitionList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationTransitionDefinition::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationTransitionDefinitionList",
        sizeof(igAnimationTransitionDefinitionList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
