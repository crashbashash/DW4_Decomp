namespace Gap {
namespace Core {

igMetaObject *igStringRefListList::_Meta;

igMetaObject *igStringRefListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igStringRefListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStringRefListList::retrieveVTablePointer()
{
    igStringRefListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStringRefListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStringRefListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igStringRefList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igStringRefListList",
        sizeof(igStringRefListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

