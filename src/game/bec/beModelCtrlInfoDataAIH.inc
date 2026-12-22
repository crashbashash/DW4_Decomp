namespace Gap {
namespace Bec {

igMetaObject *beModelCtrlInfoDataAIH::_Meta;
igMetaField *beModelCtrlInfoDataAIH::k_name;
igMetaField *beModelCtrlInfoDataAIH::k_isXHoming;
igMetaField *beModelCtrlInfoDataAIH::k_isYHoming;
igMetaField *beModelCtrlInfoDataAIH::k_firstFrame;
igMetaField *beModelCtrlInfoDataAIH::k_secondFrame;
igMetaField *beModelCtrlInfoDataAIH::k_areaSquare;
igMetaField *beModelCtrlInfoDataAIH::k_limitRotX;
igMetaField *beModelCtrlInfoDataAIH::k_limitRotY;
igMetaField *beModelCtrlInfoDataAIH::k_limitCount;

igMetaObject *beModelCtrlInfoDataAIH::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beModelCtrlInfoDataAIH::retrieveVTablePointer()
{
    beModelCtrlInfoDataAIH temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beModelCtrlInfoDataAIH::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beModelCtrlInfoDataAIH::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beModelCtrlInfoDataAIH",
        sizeof(beModelCtrlInfoDataAIH),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beModelCtrlInfoDataAIH::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_isXHoming", "_isYHoming", "_firstFrame", "_secondFrame", "_areaSquare", "_limitRotX", "_limitRotY", "_limitCount" };
    static igMetaField **enumStorage[] = { &k_isXHoming, &k_isYHoming, &k_firstFrame, &k_secondFrame, &k_areaSquare, &k_limitRotX, &k_limitRotY, &k_limitCount };
    static int offsets[] = { 16, 17, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("AIH");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

