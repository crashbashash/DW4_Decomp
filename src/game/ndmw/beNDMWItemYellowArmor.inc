namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemYellowArmor::_Meta;

beNDMWItemYellowArmor *beNDMWItemYellowArmor::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWItemYellowArmor *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWItemYellowArmor::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWItemYellowArmor::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWItemRevisionBase::arkRegisterInternal,
        Gap::Bec::beNDMWItemRevisionBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWItemYellowArmor",
        sizeof(beNDMWItemYellowArmor),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

