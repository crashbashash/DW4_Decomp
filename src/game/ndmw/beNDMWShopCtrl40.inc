namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrl40::_Meta;
igMetaField *beNDMWShopCtrl40::k_selectCursor;

beNDMWShopCtrl40 *beNDMWShopCtrl40::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopCtrl40 *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopCtrl40::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrl40::retrieveVTablePointer()
{
    beNDMWShopCtrl40 temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopCtrl40::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopCtrl40::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopCtrl40",
        sizeof(beNDMWShopCtrl40),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWShopCtrl40::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_selectCursor" };
    static igMetaField **enumStorage[] = { &k_selectCursor };
    static int offsets[] = { 84 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

