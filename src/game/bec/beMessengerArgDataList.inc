namespace Gap {
namespace Bec {

igMetaObject *beMessengerArgDataList::_Meta;

igMetaObject *beMessengerArgDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMessengerArgDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessengerArgDataList::retrieveVTablePointer()
{
    beMessengerArgDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMessengerArgDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMessengerArgDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessengerArgData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beMessengerArgDataList",
        sizeof(beMessengerArgDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

