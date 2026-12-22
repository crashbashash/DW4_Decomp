namespace Gap {
namespace Sg {

igMetaObject *igTransformSequence1_5::_Meta;
igMetaField *igTransformSequence1_5::k_timeListLong;
igMetaField *igTransformSequence1_5::k_timeList;
igMetaField *igTransformSequence1_5::k_interpolationDataTranslation;
igMetaField *igTransformSequence1_5::k_interpolationDataRotation;
igMetaField *igTransformSequence1_5::k_interpolationDataScale;
igMetaField *igTransformSequence1_5::k_drivenChannels;
igMetaField *igTransformSequence1_5::k_interpolationMethod;
igMetaField *igTransformSequence1_5::k_keyframeTimeOffset;
igMetaField *igTransformSequence1_5::k_animationDuration;
igMetaField *igTransformSequence1_5::k_compressedDataObject;

igMetaObject *igTransformSequence1_5::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igTransformSequence1_5::retrieveVTablePointer()
{
    igTransformSequence1_5 temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igTransformSequence1_5::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igTransformSequence1_5::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLongList::arkRegister, igVec3fList::arkRegister, igCompressedTransformSequence1_5Data::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igTransformSequence::arkRegisterInternal,
        igTransformSequence::getClassMeta,
        getClassMetaSafe,
        "igTransformSequence1_5",
        sizeof(igTransformSequence1_5),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        arkRegisterUser,
        regFunctions
    );
}

void igTransformSequence1_5::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedCharMetaField::_instantiateFromPool, (FieldFactory)igUnsignedCharArrayMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_timeListLong", "_interpolationDataTranslation", "_interpolationDataRotation", "_interpolationDataScale", "_drivenChannels", "_interpolationMethod", "_keyframeTimeOffset", "_animationDuration", "_compressedDataObject" };
    static igMetaField **enumStorage[] = { &k_timeListLong, &k_interpolationDataTranslation, &k_interpolationDataRotation, &k_interpolationDataScale, &k_drivenChannels, &k_interpolationMethod, &k_keyframeTimeOffset, &k_animationDuration, &k_compressedDataObject };
    static int offsets[] = { 56, 60, 64, 68, 72, 73, 80, 88, 96 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igLongList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getMetaField("_timeList");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igObjectRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(0);
        metaField->_construct = 0;
        metaField->_externalEnumStorage = &k_timeList;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
    }
    {
        igUnsignedCharMetaField *metaField = (igUnsignedCharMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(11);
    }
    {
        igUnsignedCharArrayMetaField *metaField = (igUnsignedCharArrayMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_num = 3;
    }
    {
        igLongMetaField *metaField = (igLongMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igCompressedTransformSequence1_5Data::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igTransformSequence1_5::arkRegisterUser()
{
    userRegister();
}
}
}
