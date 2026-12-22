namespace Gap {
namespace Bec {

igMetaObject *beMessengerWorkList::_Meta;

igMetaObject *beMessengerWorkList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMessengerWorkList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessengerWorkList::retrieveVTablePointer()
{
    beMessengerWorkList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMessengerWorkList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMessengerWorkList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessengerWork::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beMessengerWorkList",
        sizeof(beMessengerWorkList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

