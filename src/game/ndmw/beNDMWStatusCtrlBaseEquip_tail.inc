namespace Gap {
namespace Bec {

igMetaObject *beNDMWStatusCtrlBaseEquip::_Meta;
igMetaField *beNDMWStatusCtrlBaseEquip::k_kindListPos;
igMetaField *beNDMWStatusCtrlBaseEquip::k_kindListMax;
igMetaField *beNDMWStatusCtrlBaseEquip::k_pocketPos;
igMetaField *beNDMWStatusCtrlBaseEquip::k_playerList;
igMetaField *beNDMWStatusCtrlBaseEquip::k_powerSocket;
igMetaField *beNDMWStatusCtrlBaseEquip::k_mainSlot;
igMetaField *beNDMWStatusCtrlBaseEquip::k_subSlot;
igMetaField *beNDMWStatusCtrlBaseEquip::k_wpuPocket;
igMetaField *beNDMWStatusCtrlBaseEquip::k_apuPocket;
igMetaField *beNDMWStatusCtrlBaseEquip::k_deviceFolder;

igMetaObject *beNDMWStatusCtrlBaseEquip::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWStatusCtrlBaseEquip::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWStatusCtrlBaseEquip::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beDataObjList::arkRegister, beNDMWItemBaseList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        beNDMWWindowCtrl::arkRegisterInternal,
        beNDMWWindowCtrl::getClassMeta,
        getClassMetaSafe,
        "beNDMWStatusCtrlBaseEquip",
        sizeof(beNDMWStatusCtrlBaseEquip),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWStatusCtrlBaseEquip::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_kindListPos", "_kindListMax", "_pocketPos", "_playerList", "_powerSocket", "_mainSlot", "_subSlot", "_wpuPocket", "_apuPocket", "_deviceFolder" };
    static igMetaField **enumStorage[] = { &k_kindListPos, &k_kindListMax, &k_pocketPos, &k_playerList, &k_powerSocket, &k_mainSlot, &k_subSlot, &k_wpuPocket, &k_apuPocket, &k_deviceFolder };
    static int offsets[] = { 84, 88, 92, 96, 100, 104, 108, 112, 116, 120 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beDataObjList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = beNDMWItemBaseList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

