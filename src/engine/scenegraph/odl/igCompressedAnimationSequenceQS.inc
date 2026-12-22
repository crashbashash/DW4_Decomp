namespace Gap {
namespace Sg {

igMetaObject *igCompressedAnimationSequenceQS::_Meta;
igMetaField *igCompressedAnimationSequenceQS::k_compressedTranslationList;
igMetaField *igCompressedAnimationSequenceQS::k_compressedQuaternionList;
igMetaField *igCompressedAnimationSequenceQS::k_compressedTimeList;
igMetaField *igCompressedAnimationSequenceQS::k_translationBase;
igMetaField *igCompressedAnimationSequenceQS::k_translationRangeOverMaxUShort;
igMetaField *igCompressedAnimationSequenceQS::k_quaternionBase;
igMetaField *igCompressedAnimationSequenceQS::k_quaternionRangeOverMaxUShort;
igMetaField *igCompressedAnimationSequenceQS::k_animationDuration;
igMetaField *igCompressedAnimationSequenceQS::k_playMode;
igMetaField *igCompressedAnimationSequenceQS::k_lastTime;
igMetaField *igCompressedAnimationSequenceQS::k_channels;
igMetaField *igCompressedAnimationSequenceQS::k_interpolationMethod;

igMetaObject *igCompressedAnimationSequenceQS::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCompressedAnimationSequenceQS::retrieveVTablePointer()
{
    igCompressedAnimationSequenceQS temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCompressedAnimationSequenceQS::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCompressedAnimationSequenceQS::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igUnsignedShortList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAnimationSequence::arkRegisterInternal,
        igAnimationSequence::getClassMeta,
        getClassMetaSafe,
        "igCompressedAnimationSequenceQS",
        sizeof(igCompressedAnimationSequenceQS),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCompressedAnimationSequenceQS::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedCharMetaField::_instantiateFromPool, (FieldFactory)igUnsignedCharArrayMetaField::_instantiateFromPool };
    static const char *names[] = { "_compressedTranslationList", "_compressedQuaternionList", "_compressedTimeList", "_translationBase", "_translationRangeOverMaxUShort", "_quaternionBase", "_quaternionRangeOverMaxUShort", "_animationDuration", "_playMode", "_lastTime", "_channels", "_interpolationMethod" };
    static igMetaField **enumStorage[] = { &k_compressedTranslationList, &k_compressedQuaternionList, &k_compressedTimeList, &k_translationBase, &k_translationRangeOverMaxUShort, &k_quaternionBase, &k_quaternionRangeOverMaxUShort, &k_animationDuration, &k_playMode, &k_lastTime, &k_channels, &k_interpolationMethod };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 40, 48, 52, 56, 57 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
    igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
    metaField->_metaObject = igUnsignedShortList::getClassTypeLazy();
    }
    {
    igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
    metaField->_metaObject = igUnsignedShortList::getClassTypeLazy();
    }
    {
    igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
    metaField->_metaObject = igUnsignedShortList::getClassTypeLazy();
    }
    {
    igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)metaObject->getIndexedMetaField(start + 7);
    metaField->setDefault(0xFFFFFFFFFFFFFFFFULL);
    }
    {
    igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 8);
    metaField->setDefault(0);
    metaField->_getMetaEnumFunction = igMetaEnum_GetEmpty;
    }
    {
    igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 9);
    metaField->setDefault(1);
    metaField->_persistent = 0;
    }
    {
    igUnsignedCharMetaField *metaField = (igUnsignedCharMetaField *)metaObject->getIndexedMetaField(start + 10);
    metaField->setDefault(0);
    }
    {
    igUnsignedCharArrayMetaField *metaField = (igUnsignedCharArrayMetaField *)metaObject->getIndexedMetaField(start + 11);
    metaField->_num = 3;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
