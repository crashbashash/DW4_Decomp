namespace Gap {
namespace Sg {

/* The original's linker left this one out, for nothing calls it. Its texts are in the game in this place, because
 * igEnbayaAnimationSource's shares them. */
igMetaEnum *igTransformSequence::getPLAY_MODEMetaEnum()
{
    static const char *names[] = { "REPEAT", "CLAMP", "BOUNCE", "LOOP" };
    static int values[] = { REPEAT, CLAMP, BOUNCE, LOOP };
    if (PLAY_MODE_Meta == 0) {
        PLAY_MODE_Meta = igMetaEnum::createMetaEnum("PLAY_MODE", names, values, 4);
    }
    return PLAY_MODE_Meta;
}

igMetaObject *igTransformSequence::_Meta;
igMetaField *igTransformSequence::k_xlateList;
igMetaField *igTransformSequence::k_quatList;
igMetaField *igTransformSequence::k_scaleList;
igMetaField *igTransformSequence::k_timeList;
igMetaField *igTransformSequence::k_startTime;
igMetaField *igTransformSequence::k_uniformTimeEnabled;
igMetaField *igTransformSequence::k_playMode;
igMetaField *igTransformSequence::k_lastTime;
igMetaField *igTransformSequence::k_centerOfRotation;

igMetaObject *igTransformSequence::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igTransformSequence::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTransformSequence::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVec3fList::arkRegister, igQuaternionfList::arkRegister, igDoubleList::arkRegister, 0 };

    _libIGSg_Init();
    return igArkRegister(
        true,
        &_Meta,
        igTransformSource::arkRegisterInternal,
        igTransformSource::getClassMeta,
        getClassMetaSafe,
        "igTransformSequence",
        sizeof(igTransformSequence),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igTransformSequence::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igDoubleMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool };
    static const char *names[] = { "_xlateList", "_quatList", "_scaleList", "_timeList", "_startTime", "_uniformTimeEnabled", "_playMode", "_lastTime", "_centerOfRotation" };
    static igMetaField **enumStorage[] = { &k_xlateList, &k_quatList, &k_scaleList, &k_timeList, &k_startTime, &k_uniformTimeEnabled, &k_playMode, &k_lastTime, &k_centerOfRotation };
    static int offsets[] = { 8, 12, 16, 20, 24, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igQuaternionfList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igDoubleList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igDoubleMetaField *metaField = (igDoubleMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1.0);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igMetaEnum_GetEmpty;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(igVec3f(0.0f, 0.0f, 0.0f));
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igTransformSequence1_5::getClassMetaSafe;
}
}
}
