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

beNDMWShopCtrlDigilabo *beNDMWShopCtrlDigilabo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWShopCtrlDigilabo *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWShopCtrlDigilabo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWShopCtrlDigilabo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igIntList::arkRegister, igIntListList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWShopCtrlDigilabo",
        sizeof(beNDMWShopCtrlDigilabo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWShopCtrlDigilabo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_playerNoList", "_digimonNoList", "_wpuNoListList", "_isDigimonChange", "_isWeaponChange", "_topMenu", "_isDemoRun" };
    static igMetaField **enumStorage[] = { &k_playerNoList, &k_digimonNoList, &k_wpuNoListList, &k_isDigimonChange, &k_isWeaponChange, &k_topMenu, &k_isDemoRun };
    static int offsets[] = { 84, 88, 92, 96, 97, 100, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igIntListList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

