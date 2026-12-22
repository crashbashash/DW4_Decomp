namespace Gap {
namespace Bec {

igMetaObject *beWeaponAttachDataList::_Meta;

beWeaponAttachDataList *beWeaponAttachDataList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beWeaponAttachDataList *)_Meta->createInstance(pool);
}

igMetaObject *beWeaponAttachDataList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beWeaponAttachDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWeaponAttachDataList::retrieveVTablePointer()
{
    beWeaponAttachDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beWeaponAttachDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWeaponAttachDataList::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beWeaponAttachData::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "beWeaponAttachDataList",
        sizeof(beWeaponAttachDataList),
        retrieveVTablePointer,
        0,
        0,
        regFunctions
    );
}
}
}

