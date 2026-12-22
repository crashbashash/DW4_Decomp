namespace Gap {
namespace Bec {

igMetaObject *beHitLandDelivInfoRam::_Meta;
igMetaField *beHitLandDelivInfoRam::k_transform;
igMetaField *beHitLandDelivInfoRam::k_checkFlag;
igMetaField *beHitLandDelivInfoRam::k_halfWidth;
igMetaField *beHitLandDelivInfoRam::k_upRange;
igMetaField *beHitLandDelivInfoRam::k_downRange;
igMetaField *beHitLandDelivInfoRam::k_pos;
igMetaField *beHitLandDelivInfoRam::k_oldPos;
igMetaField *beHitLandDelivInfoRam::k_landPos;
igMetaField *beHitLandDelivInfoRam::k_landPosOK;

igMetaObject *beHitLandDelivInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beHitLandDelivInfoRam::retrieveVTablePointer()
{
    beHitLandDelivInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beHitLandDelivInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beHitLandDelivInfoRam::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTransform::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoRam::arkRegisterInternal,
        beBaseInfoRam::getClassMeta,
        getClassMetaSafe,
        "beHitLandDelivInfoRam",
        sizeof(beHitLandDelivInfoRam),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beHitLandDelivInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_transform", "_checkFlag", "_halfWidth", "_upRange", "_downRange", "_pos", "_oldPos", "_landPos", "_landPosOK" };
    static igMetaField **enumStorage[] = { &k_transform, &k_checkFlag, &k_halfWidth, &k_upRange, &k_downRange, &k_pos, &k_oldPos, &k_landPos, &k_landPosOK };
    static int offsets[] = { 44, 48, 52, 56, 60, 64, 76, 88, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igTransform::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(3.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(4.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(4.0f);
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

