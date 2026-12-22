namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopSelect52::_Meta;

beNDMWShopSelect52 *beNDMWShopSelect52::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopSelect52 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopSelect52::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopSelect52::retrieveVTablePointer()
{
    beNDMWShopSelect52 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopSelect52::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopSelect52::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowSelect::arkRegisterInternal,
        Gap::Bec::beNDMWWindowSelect::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopSelect52",
        sizeof(beNDMWShopSelect52),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

