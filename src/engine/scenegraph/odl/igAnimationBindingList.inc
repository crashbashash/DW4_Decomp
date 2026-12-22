namespace Gap {
namespace Sg {

igMetaObject *igAnimationBindingList::_Meta;

igMetaObject *igAnimationBindingList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAnimationBindingList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAnimationBindingList::retrieveVTablePointer()
{
    igAnimationBindingList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAnimationBindingList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAnimationBindingList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAnimationBinding::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igAnimationBindingList",
        sizeof(igAnimationBindingList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
