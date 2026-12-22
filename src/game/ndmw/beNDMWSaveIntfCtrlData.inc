namespace Gap {
namespace Bec {

igMetaObject *beNDMWSaveIntfCtrlData::_Meta;
igMetaField *beNDMWSaveIntfCtrlData::k_name;
igMetaField *beNDMWSaveIntfCtrlData::k_isRun;
igMetaField *beNDMWSaveIntfCtrlData::k_isRdy;
igMetaField *beNDMWSaveIntfCtrlData::k_isEntry;
igMetaField *beNDMWSaveIntfCtrlData::k_isCtrl;
igMetaField *beNDMWSaveIntfCtrlData::k_isCansel;
igMetaField *beNDMWSaveIntfCtrlData::k_isMesWin;
igMetaField *beNDMWSaveIntfCtrlData::k_isSystem;
igMetaField *beNDMWSaveIntfCtrlData::k_isOneSave;
igMetaField *beNDMWSaveIntfCtrlData::k_newLoadSel;
igMetaField *beNDMWSaveIntfCtrlData::k_isCharMake;
igMetaField *beNDMWSaveIntfCtrlData::k_oldPadData;
igMetaField *beNDMWSaveIntfCtrlData::k_st0;
igMetaField *beNDMWSaveIntfCtrlData::k_st1;
igMetaField *beNDMWSaveIntfCtrlData::k_st2;
igMetaField *beNDMWSaveIntfCtrlData::k_st3;
}
}

namespace Gap {
namespace Bec {

beNDMWSaveIntfCtrlData *beNDMWSaveIntfCtrlData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWSaveIntfCtrlData *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWSaveIntfCtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWSaveIntfCtrlData::retrieveVTablePointer()
{
    beNDMWSaveIntfCtrlData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWSaveIntfCtrlData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWSaveIntfCtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWSaveIntfCtrlData",
        sizeof(beNDMWSaveIntfCtrlData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWSaveIntfCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isRun", "_isRdy", "_isEntry", "_isCtrl", "_isCansel", "_isMesWin", "_isSystem", "_isOneSave", "_newLoadSel", "_isCharMake", "_oldPadData", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_isRun, &k_isRdy, &k_isEntry, &k_isCtrl, &k_isCansel, &k_isMesWin, &k_isSystem, &k_isOneSave, &k_newLoadSel, &k_isCharMake, &k_oldPadData, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 17, 18, 19, 20, 21, 22, 23, 24, 28, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 15);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("CTRL");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

namespace Gap {
namespace Bec {

igMetaEnum *beNDMWSaveIntf::Message_Meta;

igMetaEnum *beNDMWSaveIntf::getMessageMetaEnum()
{
    static const char *names[] = { "GENERATE", "LINKCOMMON", "ISENTRY", "ISRDY", "ONCTRL", "OFFCTRL", "SETSELECT_DATA" };
    static int values[] = { GENERATE, LINKCOMMON, ISENTRY, ISRDY, ONCTRL, OFFCTRL, SETSELECT_DATA };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 7);
    return Message_Meta;
}
}
}

