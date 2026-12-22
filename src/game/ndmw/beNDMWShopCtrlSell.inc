namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlSell::_Meta;

beNDMWShopCtrlSell *beNDMWShopCtrlSell::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopCtrlSell *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopCtrlSell::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlSell::retrieveVTablePointer()
{
    beNDMWShopCtrlSell temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopCtrlSell::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopCtrlSell::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopCtrlSell",
        sizeof(beNDMWShopCtrlSell),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

