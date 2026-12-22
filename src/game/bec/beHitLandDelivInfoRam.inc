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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beHitLandDelivInfoRam::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beHitLandDelivInfoRam::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Sg::igTransform::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoRam::arkRegisterInternal,
        Gap::Bec::beBaseInfoRam::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beHitLandDelivInfoRam",
        sizeof(beHitLandDelivInfoRam),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beHitLandDelivInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igFloatMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igVec3fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_transform", "_checkFlag", "_halfWidth", "_upRange", "_downRange", "_pos", "_oldPos", "_landPos", "_landPosOK" };
    static igMetaField **enumStorage[] = { &k_transform, &k_checkFlag, &k_halfWidth, &k_upRange, &k_downRange, &k_pos, &k_oldPos, &k_landPos, &k_landPosOK };
    static int offsets[] = { 44, 48, 52, 56, 60, 64, 76, 88, 100 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Sg::igTransform::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(3.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(4.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(4.0f);
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

