namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect03::_Meta;

beNDMWShopSelect03 *beNDMWShopSelect03::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopSelect03 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopSelect03::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect03::retrieveVTablePointer()
{
    beNDMWShopSelect03 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopSelect03::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopSelect03::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowSelect::arkRegisterInternal,
        Gap::Bec::beNDMWWindowSelect::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopSelect03",
        sizeof(beNDMWShopSelect03),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

