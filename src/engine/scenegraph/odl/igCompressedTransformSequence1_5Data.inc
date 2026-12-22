namespace Gap {
namespace Sg {

igMetaObject *igCompressedTransformSequence1_5Data::_Meta;
igMetaField *igCompressedTransformSequence1_5Data::k_compressedTranslationList;
igMetaField *igCompressedTransformSequence1_5Data::k_compressedQuatList;
igMetaField *igCompressedTransformSequence1_5Data::k_compressedScaleList;
igMetaField *igCompressedTransformSequence1_5Data::k_compressedTimeList;
igMetaField *igCompressedTransformSequence1_5Data::k_translationBase;
igMetaField *igCompressedTransformSequence1_5Data::k_translationRange;
igMetaField *igCompressedTransformSequence1_5Data::k_quatBase;
igMetaField *igCompressedTransformSequence1_5Data::k_quatRange;
igMetaField *igCompressedTransformSequence1_5Data::k_scaleBase;
igMetaField *igCompressedTransformSequence1_5Data::k_scaleRange;

igMetaObject *igCompressedTransformSequence1_5Data::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCompressedTransformSequence1_5Data::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCompressedTransformSequence1_5Data::retrieveVTablePointer()
{
    igCompressedTransformSequence1_5Data temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCompressedTransformSequence1_5Data::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCompressedTransformSequence1_5Data::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igUnsignedShortList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igCompressedTransformSequence1_5Data",
        sizeof(igCompressedTransformSequence1_5Data),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igCompressedTransformSequence1_5Data::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool };
    static const char *names[] = { "_compressedTranslationList", "_compressedQuatList", "_compressedScaleList", "_compressedTimeList", "_translationBase", "_translationRange", "_quatBase", "_quatRange", "_scaleBase", "_scaleRange" };
    static igMetaField **enumStorage[] = { &k_compressedTranslationList, &k_compressedQuatList, &k_compressedScaleList, &k_compressedTimeList, &k_translationBase, &k_translationRange, &k_quatBase, &k_quatRange, &k_scaleBase, &k_scaleRange };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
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
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igUnsignedShortList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
