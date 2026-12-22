namespace Gap {
namespace Sg {

igMetaObject *igAnimationList::_Meta;

igMetaObject *igAnimationList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationList::retrieveVTablePointer()
{
    igAnimationList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimation::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationList",
        sizeof(igAnimationList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
