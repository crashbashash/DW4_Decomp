namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2DegiStateList::_Meta;

igMetaObject *beNDMWLoadIntf2DegiStateList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadIntf2DegiStateList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2DegiStateList::retrieveVTablePointer()
{
    beNDMWLoadIntf2DegiStateList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2DegiStateList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2DegiStateList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWLoadIntf2DegiState::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2DegiStateList",
        sizeof(beNDMWLoadIntf2DegiStateList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

