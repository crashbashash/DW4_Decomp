namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemWeapon::_Meta;

beNDMWItemWeapon *beNDMWItemWeapon::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWItemWeapon *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWItemWeapon::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWItemWeapon::retrieveVTablePointer()
{
    beNDMWItemWeapon temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWItemWeapon::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWItemWeapon::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWItemRevisionPocketBase::arkRegisterInternal,
        beNDMWItemRevisionPocketBase::getClassMeta,
        getClassMetaSafe,
        "beNDMWItemWeapon",
        sizeof(beNDMWItemWeapon),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

