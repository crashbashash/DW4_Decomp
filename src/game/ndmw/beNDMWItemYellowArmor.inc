namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemYellowArmor::_Meta;

beNDMWItemYellowArmor *beNDMWItemYellowArmor::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWItemYellowArmor *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWItemYellowArmor::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemYellowArmor::retrieveVTablePointer()
{
    beNDMWItemYellowArmor temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWItemYellowArmor::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemYellowArmor::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWItemRevisionBase::arkRegisterInternal,
        beNDMWItemRevisionBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemYellowArmor",
        sizeof(beNDMWItemYellowArmor),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

