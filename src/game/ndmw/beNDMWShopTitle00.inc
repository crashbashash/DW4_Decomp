namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopTitle00::_Meta;

beNDMWShopTitle00 *beNDMWShopTitle00::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopTitle00 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopTitle00::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopTitle00::retrieveVTablePointer()
{
    beNDMWShopTitle00 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopTitle00::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopTitle00::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowTitle::arkRegisterInternal,
        Gap::Bec::beNDMWWindowTitle::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopTitle00",
        sizeof(beNDMWShopTitle00),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

