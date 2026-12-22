namespace Gap {
namespace Bec {

igMetaObject *beNumVerInsideDataList::_Meta;

igMetaObject *beNumVerInsideDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNumVerInsideDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNumVerInsideDataList::retrieveVTablePointer()
{
    beNumVerInsideDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNumVerInsideDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNumVerInsideDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beNumVerInsideData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beNumVerInsideDataList",
        sizeof(beNumVerInsideDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

