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
igMetaEnum *g_beNDMWLoadIntf2CtrlData_messageMetaEnum;

namespace Gap {
namespace Bec {

beNDMWLoadIntf2CtrlData *beNDMWLoadIntf2CtrlData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2CtrlData *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLoadIntf2CtrlData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLoadIntf2CtrlData::arkRegisterInternal()
{
    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLoadIntf2CtrlData",
        sizeof(beNDMWLoadIntf2CtrlData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beNDMWLoadIntf2CtrlData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isRun", "_isRdy", "_isEntry", "_isCtrl", "_isCansel", "_isMesWin", "_isSystem", "_isNoSelMdl", "_newLoadSel", "_isNewMake", "_isRdyCancel", "_oldPadData", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_isRun, &k_isRdy, &k_isEntry, &k_isCtrl, &k_isCansel, &k_isMesWin, &k_isSystem, &k_isNoSelMdl, &k_newLoadSel, &k_isNewMake, &k_isRdyCancel, &k_oldPadData, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 17, 18, 19, 20, 21, 22, 23, 24, 28, 29, 32, 36, 40, 44, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 16);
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

static const char *g_beNDMWLoadIntf2CtrlData_messageNames[] = {
    "GENERATE",
    "LINKCOMMON",
    "ISENTRY",
    "ISRDY",
    "ONCTRL",
    "OFFCTRL",
    "SETSELECT_DATA",
    "SETDIFFICULTMAX",
};
static int g_beNDMWLoadIntf2CtrlData_messageValues[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
};

igMetaEnum *LoadIntf2Message_GetMetaEnum(void) {
    if (g_beNDMWLoadIntf2CtrlData_messageMetaEnum == 0) {
        g_beNDMWLoadIntf2CtrlData_messageMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("Message", g_beNDMWLoadIntf2CtrlData_messageNames, g_beNDMWLoadIntf2CtrlData_messageValues, 8);
    }
    return g_beNDMWLoadIntf2CtrlData_messageMetaEnum;
}

