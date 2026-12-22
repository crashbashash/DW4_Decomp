namespace Gap {
namespace Bec {

igMetaObject *beAsTargetModelDataList::_Meta;

igMetaObject *beAsTargetModelDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beAsTargetModelDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAsTargetModelDataList::retrieveVTablePointer()
{
    beAsTargetModelDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beAsTargetModelDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAsTargetModelDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beAsTargetModelData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beAsTargetModelDataList",
        sizeof(beAsTargetModelDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

