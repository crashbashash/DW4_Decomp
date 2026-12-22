namespace Gap {
namespace Bec {

igMetaObject *beWeaponSeqDataList::_Meta;

igMetaObject *beWeaponSeqDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beWeaponSeqDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWeaponSeqDataList::retrieveVTablePointer()
{
    beWeaponSeqDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beWeaponSeqDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWeaponSeqDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beWeaponSeqData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beWeaponSeqDataList",
        sizeof(beWeaponSeqDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

