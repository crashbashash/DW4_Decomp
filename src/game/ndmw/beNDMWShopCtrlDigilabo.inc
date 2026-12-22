namespace Gap {
namespace Bec {

igMetaObject *beNDMWShopCtrlDigilabo::_Meta;
igMetaField *beNDMWShopCtrlDigilabo::k_playerNoList;
igMetaField *beNDMWShopCtrlDigilabo::k_digimonNoList;
igMetaField *beNDMWShopCtrlDigilabo::k_wpuNoListList;
igMetaField *beNDMWShopCtrlDigilabo::k_isDigimonChange;
igMetaField *beNDMWShopCtrlDigilabo::k_isWeaponChange;
igMetaField *beNDMWShopCtrlDigilabo::k_topMenu;
igMetaField *beNDMWShopCtrlDigilabo::k_isDemoRun;

beNDMWShopCtrlDigilabo *beNDMWShopCtrlDigilabo::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWShopCtrlDigilabo *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWShopCtrlDigilabo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWShopCtrlDigilabo::retrieveVTablePointer()
{
    beNDMWShopCtrlDigilabo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWShopCtrlDigilabo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWShopCtrlDigilabo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igIntList::arkRegister, Gap::Core::igIntListList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWShopCtrlDigilabo",
        sizeof(beNDMWShopCtrlDigilabo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopCtrlDigilabo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_playerNoList", "_digimonNoList", "_wpuNoListList", "_isDigimonChange", "_isWeaponChange", "_topMenu", "_isDemoRun" };
    static igMetaField **enumStorage[] = { &k_playerNoList, &k_digimonNoList, &k_wpuNoListList, &k_isDigimonChange, &k_isWeaponChange, &k_topMenu, &k_isDemoRun };
    static int offsets[] = { 84, 88, 92, 96, 97, 100, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igIntListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

