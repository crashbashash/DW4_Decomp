namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrl00::_Meta;

/* Factory used by the SUBWND lifecycle; registers on demand, then creates the instance from the
 * (possibly just published) metadata. */
beNDMWShopCtrl00 *beNDMWShopCtrl00::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopCtrl00 *)igMetaObject_CreateInstance(_Meta, pool);
}

/* Lazy accessor. A null handle, or one whose _validity word lacks bit 4, runs the registrar; the
 * handle is re-read afterwards because the callback may publish a different object. */
igMetaObject *beNDMWShopCtrl00::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrl00::retrieveVTablePointer()
{
    beNDMWShopCtrl00 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopCtrl00::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopCtrl00::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopCtrl00",
        sizeof(beNDMWShopCtrl00),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

