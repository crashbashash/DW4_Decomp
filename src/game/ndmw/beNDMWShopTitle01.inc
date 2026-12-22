namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopTitle01::_Meta;

beNDMWShopTitle01 *beNDMWShopTitle01::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopTitle01 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopTitle01::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopTitle01::retrieveVTablePointer()
{
    beNDMWShopTitle01 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopTitle01::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopTitle01::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowTitle::arkRegisterInternal,
        Gap::Bec::beNDMWWindowTitle::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopTitle01",
        sizeof(beNDMWShopTitle01),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

