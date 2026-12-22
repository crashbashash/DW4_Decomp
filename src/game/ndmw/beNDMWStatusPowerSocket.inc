namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusPowerSocket::_Meta;

beNDMWStatusPowerSocket *beNDMWStatusPowerSocket::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWStatusPowerSocket *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWStatusPowerSocket::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWStatusPowerSocket::retrieveVTablePointer()
{
    beNDMWStatusPowerSocket temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWStatusPowerSocket::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusPowerSocket::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWStatusCtrlBaseEquip::arkRegisterInternal,
        Gap::Bec::beNDMWStatusCtrlBaseEquip::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWStatusPowerSocket",
        sizeof(beNDMWStatusPowerSocket),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

