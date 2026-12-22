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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWStatusCtrlBaseEquip::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beDataObjList::arkRegister, Gap::Bec::beNDMWItemBaseList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Bec::beNDMWWindowCtrl::arkRegisterInternal,
        Gap::Bec::beNDMWWindowCtrl::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_kindListPos", "_kindListMax", "_pocketPos", "_playerList", "_powerSocket", "_mainSlot", "_subSlot", "_wpuPocket", "_apuPocket", "_deviceFolder" };
    static igMetaField **enumStorage[] = { &k_kindListPos, &k_kindListMax, &k_pocketPos, &k_playerList, &k_powerSocket, &k_mainSlot, &k_subSlot, &k_wpuPocket, &k_apuPocket, &k_deviceFolder };
    static int offsets[] = { 84, 88, 92, 96, 100, 104, 108, 112, 116, 120 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Bec::beDataObjList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Bec::beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)Gap::Bec::beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_metaObject = (int)Gap::Bec::beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Bec::beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->_metaObject = (int)Gap::Bec::beNDMWItemBaseList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)Gap::Bec::beNDMWItemBaseList::getClassTypeLazy();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

