namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect34::_Meta;

beNDMWShopSelect34 *beNDMWShopSelect34::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopSelect34 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopSelect34::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect34::retrieveVTablePointer()
{
    beNDMWShopSelect34 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopSelect34::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopSelect34::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowSelect::arkRegisterInternal,
        Gap::Bec::beNDMWWindowSelect::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopSelect34",
        sizeof(beNDMWShopSelect34),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

