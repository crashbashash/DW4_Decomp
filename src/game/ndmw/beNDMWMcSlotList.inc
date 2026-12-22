namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcSlotList::_Meta;

igMetaObject *beNDMWMcSlotList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMcSlotList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMcSlotList::retrieveVTablePointer()
{
    beNDMWMcSlotList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMcSlotList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMcSlotList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWMcSlot::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNDMWMcSlotList",
        sizeof(beNDMWMcSlotList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

