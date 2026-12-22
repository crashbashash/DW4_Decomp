namespace Gap {
namespace Sg {

igMetaObject *igAnimationCombinerList::_Meta;

igMetaObject *igAnimationCombinerList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationCombinerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationCombinerList::retrieveVTablePointer()
{
    igAnimationCombinerList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationCombinerList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationCombinerList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationCombiner::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationCombinerList",
        sizeof(igAnimationCombinerList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
