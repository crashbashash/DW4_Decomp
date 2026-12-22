namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrl10::_Meta;
igMetaField *beNDMWShopCtrl10::k_xdataMenu;
igMetaField *beNDMWShopCtrl10::k_parameter;

beNDMWShopCtrl10 *beNDMWShopCtrl10::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopCtrl10 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopCtrl10::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrl10::retrieveVTablePointer()
{
    beNDMWShopCtrl10 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopCtrl10::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopCtrl10::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopCtrl10",
        sizeof(beNDMWShopCtrl10),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShopCtrl10::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_xdataMenu", "_parameter" };
    static igMetaField **enumStorage[] = { &k_xdataMenu, &k_parameter };
    static int offsets[] = { 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

