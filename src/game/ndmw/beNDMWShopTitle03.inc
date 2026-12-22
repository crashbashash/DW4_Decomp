namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopTitle03::_Meta;

beNDMWShopTitle03 *beNDMWShopTitle03::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopTitle03 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopTitle03::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopTitle03::retrieveVTablePointer()
{
    beNDMWShopTitle03 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beNDMWShopTitle03::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopTitle03::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowTitle::arkRegisterInternal,
        Gap::Bec::beNDMWWindowTitle::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopTitle03",
        sizeof(beNDMWShopTitle03),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        0,
        0,
        0
    );
}
}
}

