namespace Gap {
namespace Bec {

igMetaObject *beTimerDataList::_Meta;

igMetaObject *beTimerDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beTimerDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beTimerDataList::retrieveVTablePointer()
{
    beTimerDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beTimerDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beTimerDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beTimerData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beTimerDataList",
        sizeof(beTimerDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

