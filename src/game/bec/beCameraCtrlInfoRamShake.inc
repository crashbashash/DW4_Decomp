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

beCameraCtrlInfoRamShake *beCameraCtrlInfoRamShake::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beCameraCtrlInfoRamShake *)_Meta->createInstance(pool);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beCameraCtrlInfoRamShake::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beCameraCtrlInfoRamShake::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beCameraCtrlInfoRamShake",
        sizeof(beCameraCtrlInfoRamShake),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beCameraCtrlInfoRamShake::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isFirst", "_svEyePos", "_svIntPos", "_moveCode", "_value", "_oneTime", "_endTime", "_movePoint" };
    static igMetaField **enumStorage[] = { &k_isFirst, &k_svEyePos, &k_svIntPos, &k_moveCode, &k_value, &k_oneTime, &k_endTime, &k_movePoint };
    static int offsets[] = { 16, 20, 32, 44, 48, 52, 56, 60 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("SHK");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
