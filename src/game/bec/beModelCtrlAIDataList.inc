namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlAIDataList::_Meta;

igMetaObject *beModelCtrlAIDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beModelCtrlAIDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlAIDataList::retrieveVTablePointer()
{
    beModelCtrlAIDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlAIDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlAIDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beModelCtrlAIData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlAIDataList",
        sizeof(beModelCtrlAIDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

