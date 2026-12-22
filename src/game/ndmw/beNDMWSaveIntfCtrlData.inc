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
igMetaEnum *g_beNDMWSaveIntfCtrlData_messageMetaEnum;

namespace Gap {
namespace Bec {

beNDMWSaveIntfCtrlData *beNDMWSaveIntfCtrlData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWSaveIntfCtrlData *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWSaveIntfCtrlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWSaveIntfCtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWSaveIntfCtrlData",
        sizeof(beNDMWSaveIntfCtrlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWSaveIntfCtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isRun", "_isRdy", "_isEntry", "_isCtrl", "_isCansel", "_isMesWin", "_isSystem", "_isOneSave", "_newLoadSel", "_isCharMake", "_oldPadData", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_isRun, &k_isRdy, &k_isEntry, &k_isCtrl, &k_isCansel, &k_isMesWin, &k_isSystem, &k_isOneSave, &k_newLoadSel, &k_isCharMake, &k_oldPadData, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 17, 18, 19, 20, 21, 22, 23, 24, 28, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 15);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("CTRL");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

static const char *g_beNDMWSaveIntfCtrlData_messageNames[] = {
    "GENERATE",
    "LINKCOMMON",
    "ISENTRY",
    "ISRDY",
    "ONCTRL",
    "OFFCTRL",
    "SETSELECT_DATA",
};
static int g_beNDMWSaveIntfCtrlData_messageValues[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
};

igMetaEnum *beNDMWSaveIntf_GetMessageEnum(void) {
    if (g_beNDMWSaveIntfCtrlData_messageMetaEnum == 0) {
        g_beNDMWSaveIntfCtrlData_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beNDMWSaveIntfCtrlData_messageNames, g_beNDMWSaveIntfCtrlData_messageValues, 7);
    }
    return g_beNDMWSaveIntfCtrlData_messageMetaEnum;
}

