namespace Gap {
namespace Opt {

igMetaObject *igMessageList::_Meta;

igMetaObject *igMessageList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMessageList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessageList::retrieveVTablePointer()
{
    igMessageList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMessageList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessageList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMessageBase::arkRegister, 0 };

    BaseLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMessageList",
        sizeof(igMessageList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
