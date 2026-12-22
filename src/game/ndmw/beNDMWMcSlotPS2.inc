namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcSlotPS2::_Meta;

beNDMWMcSlotPS2 *beNDMWMcSlotPS2::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWMcSlotPS2 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWMcSlotPS2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMcSlotPS2::retrieveVTablePointer()
{
    beNDMWMcSlotPS2 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWMcSlotPS2::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWMcSlotPS2::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWMcSlot::arkRegisterInternal,
        Gap::Bec::beNDMWMcSlot::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWMcSlotPS2",
        sizeof(beNDMWMcSlotPS2),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

