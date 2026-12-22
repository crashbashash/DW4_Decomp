namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadSavePlWorkList::_Meta;

igMetaObject *beNDMWLoadSavePlWorkList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadSavePlWorkList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadSavePlWorkList::retrieveVTablePointer()
{
    beNDMWLoadSavePlWorkList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadSavePlWorkList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadSavePlWorkList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNDMWLoadSavePlWork::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadSavePlWorkList",
        sizeof(beNDMWLoadSavePlWorkList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

