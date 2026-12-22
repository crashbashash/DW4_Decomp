namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrl00::_Meta;

/* Factory used by the SUBWND lifecycle; registers on demand, then creates the instance from the
 * (possibly just published) metadata. */
beNDMWShopCtrl00 *beNDMWShopCtrl00::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrl00 *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrl00::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrl00::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrl00",
        sizeof(beNDMWShopCtrl00),
        retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

