namespace Gap {
namespace Bec {

igMetaObject *beMatCtrlDataList::_Meta;

igMetaObject *beMatCtrlDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMatCtrlDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMatCtrlDataList::retrieveVTablePointer()
{
    beMatCtrlDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beMatCtrlDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMatCtrlDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMatCtrlData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beMatCtrlDataList",
        sizeof(beMatCtrlDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

