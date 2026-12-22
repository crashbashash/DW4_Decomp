namespace Gap {
namespace Bec {

igMetaObject *beSvPlatDataXbox::_Meta;
igMetaField *beSvPlatDataXbox::k_connectMax;
igMetaField *beSvPlatDataXbox::k_imageSize;
igMetaField *beSvPlatDataXbox::k_image;
igMetaField *beSvPlatDataXbox::k_saveDataSize;
igMetaField *beSvPlatDataXbox::k_dataOffSet;

igMetaObject *beSvPlatDataXbox::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvPlatDataXbox::retrieveVTablePointer()
{
    beSvPlatDataXbox temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvPlatDataXbox::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvPlatDataXbox::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beXboxImage24k::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSvPlatBaseData::arkRegisterInternal,
        beSvPlatBaseData::getClassMeta,
        getClassMetaSafe,
        "beSvPlatDataXbox",
        sizeof(beSvPlatDataXbox),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSvPlatDataXbox::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igIntArrayMetaField::_instantiateFromPool };
    static const char *names[] = { "_imageSize", "_image", "_saveDataSize", "_dataOffSet" };
    static igMetaField **enumStorage[] = { &k_imageSize, &k_image, &k_saveDataSize, &k_dataOffSet };
    static int offsets[] = { 32, 36, 40, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getMetaField("_connectMax");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igIntMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(9);
        metaField->_externalEnumStorage = &k_connectMax;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beXboxImage24k::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_num = 2;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

