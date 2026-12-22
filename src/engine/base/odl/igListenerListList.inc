namespace Gap {
namespace Opt {

igMetaObject *igListenerListList::_Meta;

igMetaObject *igListenerListList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igListenerListList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igListenerListList::retrieveVTablePointer()
{
    igListenerListList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igListenerListList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igListenerListList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igListenerList::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igListenerListList",
        sizeof(igListenerListList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
