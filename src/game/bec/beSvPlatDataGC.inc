namespace Gap {
namespace Bec {

igMetaObject *beSvPlatDataGC::_Meta;
igMetaField *beSvPlatDataGC::k_connectMax;
igMetaField *beSvPlatDataGC::k_fileName;
igMetaField *beSvPlatDataGC::k_imageSize;
igMetaField *beSvPlatDataGC::k_dataOffSet;
igMetaField *beSvPlatDataGC::k_bannerType;
igMetaField *beSvPlatDataGC::k_iconType;
igMetaField *beSvPlatDataGC::k_iconKaz;
igMetaField *beSvPlatDataGC::k_iconSpeed;
igMetaField *beSvPlatDataGC::k_iconLoopType;
igMetaField *beSvPlatDataGC::k_banTplSize;
igMetaField *beSvPlatDataGC::k_banTplData;
igMetaField *beSvPlatDataGC::k_iconTplSize;
igMetaField *beSvPlatDataGC::k_iconTplData;
igMetaField *beSvPlatDataGC::k_comment;

igMetaObject *beSvPlatDataGC::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvPlatDataGC::retrieveVTablePointer()
{
    beSvPlatDataGC temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvPlatDataGC::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvPlatDataGC::arkRegisterInternal()
{
    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beSvPlatBaseData::arkRegisterInternal,
        beSvPlatBaseData::getClassMeta,
        getClassMetaSafe,
        "beSvPlatDataGC",
        sizeof(beSvPlatDataGC),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void beSvPlatDataGC::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntArrayMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igCharArrayMetaField::_instantiateFromPool };
    static const char *names[] = { "_fileName", "_imageSize", "_dataOffSet", "_bannerType", "_iconType", "_iconKaz", "_iconSpeed", "_iconLoopType", "_banTplSize", "_banTplData", "_iconTplSize", "_iconTplData", "_comment" };
    static igMetaField **enumStorage[] = { &k_fileName, &k_imageSize, &k_dataOffSet, &k_bannerType, &k_iconType, &k_iconKaz, &k_iconSpeed, &k_iconLoopType, &k_banTplSize, &k_banTplData, &k_iconTplSize, &k_iconTplData, &k_comment };
    static int offsets[] = { 104, 108, 24, 112, 116, 120, 124, 128, 132, 32, 136, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 13);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getMetaField("_connectMax");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igIntMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault(2);
        metaField->_externalEnumStorage = &k_connectMax;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igIntArrayMetaField *metaField = (igIntArrayMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_num = 2;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_memType = igCharMetaField::getMetaField();
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_memType = igCharMetaField::getMetaField();
    }
    {
        igCharArrayMetaField *metaField = (igCharArrayMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_num = 64;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

