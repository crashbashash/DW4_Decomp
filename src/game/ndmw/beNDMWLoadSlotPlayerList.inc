namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadSlotPlayerList::_Meta;

igMetaObject *beNDMWLoadSlotPlayerList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadSlotPlayerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadSlotPlayerList::retrieveVTablePointer()
{
    beNDMWLoadSlotPlayerList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadSlotPlayerList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadSlotPlayerList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWLoadSlotPlayer::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadSlotPlayerList",
        sizeof(beNDMWLoadSlotPlayerList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

