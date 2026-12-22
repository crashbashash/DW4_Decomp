namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemWeapon::_Meta;

beNDMWItemWeapon *beNDMWItemWeapon::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWItemWeapon *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWItemWeapon::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWItemWeapon::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWItemRevisionPocketBase::arkRegisterInternal,
        Gap::Bec::beNDMWItemRevisionPocketBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWItemWeapon",
        sizeof(beNDMWItemWeapon),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

