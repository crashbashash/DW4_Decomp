namespace Gap {
namespace Bec {

igMetaObject *beCameraCtrlInfoRamShake::_Meta;
igMetaField *beCameraCtrlInfoRamShake::k_name;
igMetaField *beCameraCtrlInfoRamShake::k_isFirst;
igMetaField *beCameraCtrlInfoRamShake::k_svEyePos;
igMetaField *beCameraCtrlInfoRamShake::k_svIntPos;
igMetaField *beCameraCtrlInfoRamShake::k_moveCode;
igMetaField *beCameraCtrlInfoRamShake::k_value;
igMetaField *beCameraCtrlInfoRamShake::k_oneTime;
igMetaField *beCameraCtrlInfoRamShake::k_endTime;
igMetaField *beCameraCtrlInfoRamShake::k_movePoint;

beCameraCtrlInfoRamShake *beCameraCtrlInfoRamShake::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beCameraCtrlInfoRamShake *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beCameraCtrlInfoRamShake::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beCameraCtrlInfoRamShake::retrieveVTablePointer()
{
    beCameraCtrlInfoRamShake temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beCameraCtrlInfoRamShake::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beCameraCtrlInfoRamShake::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoData::arkRegisterInternal,
        Gap::Bec::beBaseInfoData::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beCameraCtrlInfoRamShake",
        sizeof(beCameraCtrlInfoRamShake),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beCameraCtrlInfoRamShake::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { igBoolMetaField_Create, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, igStringMetaField_Create, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isFirst", "_svEyePos", "_svIntPos", "_moveCode", "_value", "_oneTime", "_endTime", "_movePoint" };
    static igMetaField **enumStorage[] = { &k_isFirst, &k_svEyePos, &k_svIntPos, &k_moveCode, &k_value, &k_oneTime, &k_endTime, &k_movePoint };
    static int offsets[] = { 16, 20, 32, 44, 48, 52, 56, 60 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_FindFieldByName(metaObject, "_name");
        int metaIndex = ((__internalNonRefCountedObjectList *)metaObject->_metaFields)->find(metaField);
        metaField = (igStringMetaField *)((igObjectDispatchView *)metaField)->CloneViaMetadata(1);
        metaField->setDefault("SHK");
        metaField->_externalEnumStorage = (int)&k_name;
        igMetaObject_FinalizeAndReplaceField(metaObject, metaIndex, (::igMetaField *)metaField);
        metaField->release();
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

igMetaEnum *g_beCameraCtrlInfoRamShake_msgActionMetaEnum;
static const char *g_beCameraCtrlInfoRamShake_msgActionNames[] = {
    "SHOWPOLYGON", "HIDEPOLYGON", "GETPOSITION", "ENABLE",
    "DISABLE", "SETBOXCAMERA", "SETDEMOCAMERA", "GETDEMONAME",
    "ISDEMOCAMERA", "SHAKE", "ONFREEZE", "OFFREEZE",
    "DBGZOOMCLEAR", "DBGZOOMIN", "DBGZOOMOUT",
};
static int g_beCameraCtrlInfoRamShake_msgActionValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0xa, 0xb, 0xc, 0xd, 0xe,
};

igMetaEnum *beCameraCtrl_GetMessageEnum(void) {
    if (g_beCameraCtrlInfoRamShake_msgActionMetaEnum == 0) {
        g_beCameraCtrlInfoRamShake_msgActionMetaEnum = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum("MsgAction", g_beCameraCtrlInfoRamShake_msgActionNames, g_beCameraCtrlInfoRamShake_msgActionValues, 0xF);
    }
    return g_beCameraCtrlInfoRamShake_msgActionMetaEnum;
}

