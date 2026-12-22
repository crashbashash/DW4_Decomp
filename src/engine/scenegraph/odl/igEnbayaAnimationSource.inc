static const char *g_igEnbayaAnimationSource_playModeNames[] = {
    "REPEAT", "CLAMP", "BOUNCE", "LOOP",
    "OFFSET_CLAMP",
};

static int g_igEnbayaAnimationSource_playModeValues[] = {
    0, 1, 2, 3, 4,
};

namespace Gap {
namespace Sg {

igMetaEnum *igEnbayaAnimationSource::PLAY_MODE_Meta;

igMetaEnum *igEnbayaAnimationSource::getPLAY_MODEMetaEnum()
{
    if (PLAY_MODE_Meta == 0) {
        PLAY_MODE_Meta = igMetaEnum::createMetaEnum("PLAY_MODE", g_igEnbayaAnimationSource_playModeNames, g_igEnbayaAnimationSource_playModeValues, 5);
    }
    return PLAY_MODE_Meta;
}

igMetaObject *igEnbayaAnimationSource::_Meta;
igMetaField *igEnbayaAnimationSource::k_enbayaAnimationStream;
igMetaField *igEnbayaAnimationSource::k_interpolationMethod;
igMetaField *igEnbayaAnimationSource::k_drivenChannels;
igMetaField *igEnbayaAnimationSource::k_playMode;
igMetaField *igEnbayaAnimationSource::k_lastUpdateTimef;
igMetaField *igEnbayaAnimationSource::k_lastUpdateTime;

igMetaObject *igEnbayaAnimationSource::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igEnbayaAnimationSource::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igEnbayaAnimationSource::retrieveVTablePointer()
{
    igEnbayaAnimationSource temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igEnbayaAnimationSource::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEnbayaAnimationSource::arkRegisterInternal()
{
    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igEnbayaAnimationSource",
        sizeof(igEnbayaAnimationSource),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        0
    );
}

void igEnbayaAnimationSource::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedCharArrayMetaField::_instantiateFromPool, (FieldFactory)igUnsignedCharMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_enbayaAnimationStream", "_interpolationMethod", "_drivenChannels", "_playMode", "_lastUpdateTimef", "_lastUpdateTime" };
    static igMetaField **enumStorage[] = { &k_enbayaAnimationStream, &k_interpolationMethod, &k_drivenChannels, &k_playMode, &k_lastUpdateTimef, &k_lastUpdateTime };
    static int offsets[] = { 32, 8, 11, 12, 16, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igCharMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igUnsignedCharArrayMetaField *metaField = (igUnsignedCharArrayMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_num = 3;
    }
    {
        igUnsignedCharMetaField *metaField = (igUnsignedCharMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(3);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_getMetaEnumFunction = getPLAY_MODEMetaEnum;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1.0f);
        metaField->_persistent = 0;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(_classDestructor);
}

void igEnbayaAnimationSource::arkRegisterUser()
{
    userRegister();
}

void igEnbayaAnimationSource::_classDestructor()
{
    userUnregister();
}
}
}
