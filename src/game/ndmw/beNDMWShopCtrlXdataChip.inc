namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlXdataChip::_Meta;
igMetaField *beNDMWShopCtrlXdataChip::k_itemBaseList;

beNDMWShopCtrlXdataChip *beNDMWShopCtrlXdataChip::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopCtrlXdataChip *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopCtrlXdataChip::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlXdataChip::retrieveVTablePointer()
{
    beNDMWShopCtrlXdataChip temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopCtrlXdataChip::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopCtrlXdataChip::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beNDMWItemBaseList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWListCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWListCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopCtrlXdataChip",
        sizeof(beNDMWShopCtrlXdataChip),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopCtrlXdataChip::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_itemBaseList" };
    static igMetaField **enumStorage[] = { &k_itemBaseList };
    static int offsets[] = { 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beNDMWItemBaseList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

