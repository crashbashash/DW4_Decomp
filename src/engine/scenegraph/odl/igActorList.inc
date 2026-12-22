namespace Gap {
namespace Sg {

igMetaObject *igActorList::_Meta;

igMetaObject *igActorList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igActorList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igActorList::retrieveVTablePointer()
{
    igActorList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igActorList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igActorList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igActor::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igActorList",
        sizeof(igActorList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
