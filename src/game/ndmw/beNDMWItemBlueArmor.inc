namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemBlueArmor::_Meta;

beNDMWItemBlueArmor *beNDMWItemBlueArmor::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWItemBlueArmor *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWItemBlueArmor::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemBlueArmor::retrieveVTablePointer()
{
    beNDMWItemBlueArmor temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWItemBlueArmor::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemBlueArmor::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWItemRevisionPocketBase::arkRegisterInternal,
        beNDMWItemRevisionPocketBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemBlueArmor",
        sizeof(beNDMWItemBlueArmor),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

