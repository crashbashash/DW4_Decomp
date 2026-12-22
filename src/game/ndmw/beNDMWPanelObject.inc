namespace Gap {
namespace Bec {

igMetaObject *beNDMWPanelObject::_Meta;
igMetaField *beNDMWPanelObject::k_manager;
igMetaField *beNDMWPanelObject::k_messenger;
igMetaField *beNDMWPanelObject::k_page;
igMetaField *beNDMWPanelObject::k_playerNo;
igMetaField *beNDMWPanelObject::k_cursor;
igMetaField *beNDMWPanelObject::k_offset;
igMetaField *beNDMWPanelObject::k_lineMode;
igMetaField *beNDMWPanelObject::k_playerDataList;
igMetaField *beNDMWPanelObject::k_isNoGateDisk;
igMetaField *beNDMWPanelObject::k_isNoHealing;
igMetaField *beNDMWPanelObject::k_isNoParaUp;
igMetaField *beNDMWPanelObject::k_isNoCureling;
igMetaField *beNDMWPanelObject::k_textSetList;
igMetaField *beNDMWPanelObject::k_textColorList;
igMetaField *beNDMWPanelObject::k_listKazu;
igMetaField *beNDMWPanelObject::k_isEmg;
}
}

namespace Gap {
namespace Bec {

igMetaObject *beNDMWPanelObject::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beNDMWPanelObject::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWPanelObject::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beBaseInfoManager::arkRegister, beMessenger::arkRegister, beDataObjList::arkRegister, igStringRefList::arkRegister, igIntList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWPanelObject",
        sizeof(beNDMWPanelObject),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWPanelObject::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_manager", "_messenger", "_page", "_playerNo", "_cursor", "_offset", "_lineMode", "_playerDataList", "_isNoGateDisk", "_isNoHealing", "_isNoParaUp", "_isNoCureling", "_textSetList", "_textColorList", "_listKazu", "_isEmg" };
    static igMetaField **enumStorage[] = { &k_manager, &k_messenger, &k_page, &k_playerNo, &k_cursor, &k_offset, &k_lineMode, &k_playerDataList, &k_isNoGateDisk, &k_isNoHealing, &k_isNoParaUp, &k_isNoCureling, &k_textSetList, &k_textColorList, &k_listKazu, &k_isEmg };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 41, 42, 43, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 16);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beBaseInfoManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(2);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = beDataObjList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igIntList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWPanelWaza::Message_Meta;

igMetaEnum *beNDMWPanelWaza::getMessageMetaEnum()
{
    static const char *names[] = { "GENERATEITEM", "GENERATEWAZA", "GENERATESTAT", "GENEEMGHEAL", "ISCHECK", "REMOVE", "NOGATEDISK", "NOHEALING", "NOPARAUP", "NOCURELING", "ISRUN" };
    static int values[] = { GENERATEITEM, GENERATEWAZA, GENERATESTAT, GENEEMGHEAL, ISCHECK, REMOVE, NOGATEDISK, NOHEALING, NOPARAUP, NOCURELING, ISRUN };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 11);
    return Message_Meta;
}
}
}

