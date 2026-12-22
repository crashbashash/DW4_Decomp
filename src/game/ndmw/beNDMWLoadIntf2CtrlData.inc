namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2CtrlData::_Meta;
igMetaField *beNDMWLoadIntf2CtrlData::k_name;
igMetaField *beNDMWLoadIntf2CtrlData::k_isRun;
igMetaField *beNDMWLoadIntf2CtrlData::k_isRdy;
igMetaField *beNDMWLoadIntf2CtrlData::k_isEntry;
igMetaField *beNDMWLoadIntf2CtrlData::k_isCtrl;
igMetaField *beNDMWLoadIntf2CtrlData::k_isCansel;
igMetaField *beNDMWLoadIntf2CtrlData::k_isMesWin;
igMetaField *beNDMWLoadIntf2CtrlData::k_isSystem;
igMetaField *beNDMWLoadIntf2CtrlData::k_isNoSelMdl;
igMetaField *beNDMWLoadIntf2CtrlData::k_newLoadSel;
igMetaField *beNDMWLoadIntf2CtrlData::k_isNewMake;
igMetaField *beNDMWLoadIntf2CtrlData::k_isRdyCancel;
igMetaField *beNDMWLoadIntf2CtrlData::k_oldPadData;
igMetaField *beNDMWLoadIntf2CtrlData::k_st0;
igMetaField *beNDMWLoadIntf2CtrlData::k_st1;
igMetaField *beNDMWLoadIntf2CtrlData::k_st2;
igMetaField *beNDMWLoadIntf2CtrlData::k_st3;
}
}

namespace Gap {
namespace Bec {

beNDMWLoadIntf2CtrlData *beNDMWLoadIntf2CtrlData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2CtrlData *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadIntf2CtrlData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2CtrlData::retrieveVTablePointer()
{
    beNDMWLoadIntf2CtrlData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2CtrlData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2CtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2CtrlData",
        sizeof(beNDMWLoadIntf2CtrlData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWLoadIntf2CtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isRun", "_isRdy", "_isEntry", "_isCtrl", "_isCansel", "_isMesWin", "_isSystem", "_isNoSelMdl", "_newLoadSel", "_isNewMake", "_isRdyCancel", "_oldPadData", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_isRun, &k_isRdy, &k_isEntry, &k_isCtrl, &k_isCansel, &k_isMesWin, &k_isSystem, &k_isNoSelMdl, &k_newLoadSel, &k_isNewMake, &k_isRdyCancel, &k_oldPadData, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 17, 18, 19, 20, 21, 22, 23, 24, 28, 29, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 16);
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

igMetaEnum *beNDMWLoadIntf2::Message_Meta;

igMetaEnum *beNDMWLoadIntf2::getMessageMetaEnum()
{
    static const char *names[] = { "GENERATE", "LINKCOMMON", "ISENTRY", "ISRDY", "ONCTRL", "OFFCTRL", "SETSELECT_DATA", "SETDIFFICULTMAX" };
    static int values[] = { GENERATE, LINKCOMMON, ISENTRY, ISRDY, ONCTRL, OFFCTRL, SETSELECT_DATA, SETDIFFICULTMAX };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 8);
    return Message_Meta;
}
}
}

