namespace Gap {
namespace Bec {

igMetaObject *beAction2InfoWork::_Meta;
igMetaField *beAction2InfoWork::k_comData;
igMetaField *beAction2InfoWork::k_comIndex;
igMetaField *beAction2InfoWork::k_isNoHokan;
igMetaField *beAction2InfoWork::k_isMotion;
igMetaField *beAction2InfoWork::k_motionSt0;
igMetaField *beAction2InfoWork::k_motionIsEnd;
igMetaField *beAction2InfoWork::k_jointSt0;
igMetaField *beAction2InfoWork::k_jointStartTimeL;
igMetaField *beAction2InfoWork::k_jointEndTimeL;
igMetaField *beAction2InfoWork::k_jointIsEnd;
igMetaField *beAction2InfoWork::k_fadeSt0;
igMetaField *beAction2InfoWork::k_fadeLimitValue;
igMetaField *beAction2InfoWork::k_fadeAddValue;
igMetaField *beAction2InfoWork::k_fadeValue;
igMetaField *beAction2InfoWork::k_waitSt0;
igMetaField *beAction2InfoWork::k_flashSt0;
igMetaField *beAction2InfoWork::k_isFreeze;
igMetaField *beAction2InfoWork::k_colorAttr;
igMetaField *beAction2InfoWork::k_blendStateAttr;
igMetaField *beAction2InfoWork::k_textureStateAttr;
igMetaField *beAction2InfoWork::k_lightingStateAttr;

beAction2InfoWork *beAction2InfoWork::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beAction2InfoWork *)_Meta->createInstance(pool);
}

igMetaObject *beAction2InfoWork::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beAction2InfoWork::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beAction2InfoWork::retrieveVTablePointer()
{
    beAction2InfoWork temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beAction2InfoWork::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beAction2InfoWork::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beAction2Data::arkRegister, igColorAttr::arkRegister, igBlendStateAttr::arkRegister, igTextureStateAttr::arkRegister, igLightingStateAttr::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beAction2InfoWork",
        sizeof(beAction2InfoWork),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beAction2InfoWork::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_comData", "_comIndex", "_isNoHokan", "_isMotion", "_motionSt0", "_motionIsEnd", "_jointSt0", "_jointStartTimeL", "_jointEndTimeL", "_jointIsEnd", "_fadeSt0", "_fadeLimitValue", "_fadeAddValue", "_fadeValue", "_waitSt0", "_flashSt0", "_isFreeze", "_colorAttr", "_blendStateAttr", "_textureStateAttr", "_lightingStateAttr" };
    static igMetaField **enumStorage[] = { &k_comData, &k_comIndex, &k_isNoHokan, &k_isMotion, &k_motionSt0, &k_motionIsEnd, &k_jointSt0, &k_jointStartTimeL, &k_jointEndTimeL, &k_jointIsEnd, &k_fadeSt0, &k_fadeLimitValue, &k_fadeAddValue, &k_fadeValue, &k_waitSt0, &k_flashSt0, &k_isFreeze, &k_colorAttr, &k_blendStateAttr, &k_textureStateAttr, &k_lightingStateAttr };
    static int offsets[] = { 8, 12, 16, 17, 20, 24, 28, 32, 40, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 21);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beAction2Data::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igColorAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = igBlendStateAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_metaObject = igTextureStateAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_metaObject = igLightingStateAttr::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

