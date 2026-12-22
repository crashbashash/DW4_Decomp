namespace Gap {
namespace Insight {

igMetaObject *igMessageReceiverList::_Meta;

igMetaObject *igMessageReceiverList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMessageReceiverList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMessageReceiverList::retrieveVTablePointer()
{
    igMessageReceiverList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMessageReceiverList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMessageReceiverList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMessageReceiver::arkRegister, 0 };

    InsightLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igMessageReceiverList",
        sizeof(igMessageReceiverList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}
