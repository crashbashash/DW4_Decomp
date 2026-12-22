namespace Gap {
namespace Bec {

igMetaObject *beNDMWItemAbilityChip::_Meta;

beNDMWItemAbilityChip *beNDMWItemAbilityChip::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWItemAbilityChip *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWItemAbilityChip::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWItemAbilityChip::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWItemBase::arkRegisterInternal,
        Gap::Bec::beNDMWItemBase::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWItemAbilityChip",
        sizeof(beNDMWItemAbilityChip),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

