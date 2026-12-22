namespace Gap {
namespace Bec {

igMetaObject *beMessengerGroupList::_Meta;

igMetaObject *beMessengerGroupList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMessengerGroupList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessengerGroupList::retrieveVTablePointer()
{
    beMessengerGroupList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMessengerGroupList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMessengerGroupList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessengerGroup::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beMessengerGroupList",
        sizeof(beMessengerGroupList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

