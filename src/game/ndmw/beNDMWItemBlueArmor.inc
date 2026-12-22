namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemBlueArmor::_Meta;

beNDMWItemBlueArmor *beNDMWItemBlueArmor::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWItemBlueArmor *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWItemBlueArmor::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWItemBlueArmor::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWItemRevisionPocketBase::arkRegisterInternal,
        Gap::Bec::beNDMWItemRevisionPocketBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWItemBlueArmor",
        sizeof(beNDMWItemBlueArmor),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

