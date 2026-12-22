namespace Gap {
namespace Bec {

igMetaObject *beMessengerDelayList::_Meta;

igMetaObject *beMessengerDelayList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMessengerDelayList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessengerDelayList::retrieveVTablePointer()
{
    beMessengerDelayList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMessengerDelayList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMessengerDelayList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessengerDelay::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beMessengerDelayList",
        sizeof(beMessengerDelayList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

