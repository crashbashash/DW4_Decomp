namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemAbilityChip::_Meta;

beNDMWItemAbilityChip *beNDMWItemAbilityChip::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWItemAbilityChip *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWItemAbilityChip::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemAbilityChip::retrieveVTablePointer()
{
    beNDMWItemAbilityChip temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWItemAbilityChip::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemAbilityChip::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWItemBase::arkRegisterInternal,
        beNDMWItemBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemAbilityChip",
        sizeof(beNDMWItemAbilityChip),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

