namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusMainSlot::_Meta;

beNDMWStatusMainSlot *beNDMWStatusMainSlot::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusMainSlot *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusMainSlot::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusMainSlot::retrieveVTablePointer()
{
    beNDMWStatusMainSlot temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusMainSlot::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusMainSlot::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWStatusCtrlBaseEquip::arkRegisterInternal,
        Gap::Bec::beNDMWStatusCtrlBaseEquip::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusMainSlot",
        sizeof(beNDMWStatusMainSlot),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

