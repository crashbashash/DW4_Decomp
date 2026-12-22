namespace Gap {
namespace Bec {

igMetaObject *beFontInfoData::_Meta;
igMetaField *beFontInfoData::k_attrSet;
igMetaField *beFontInfoData::k_cbitNo;
igMetaField *beFontInfoData::k_tbitNo;
igMetaField *beFontInfoData::k_width;
igMetaField *beFontInfoData::k_height;
igMetaField *beFontInfoData::k_align;
igMetaField *beFontInfoData::k_kind;

igMetaObject *beFontInfoData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFontInfoData::retrieveVTablePointer()
{
    beFontInfoData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beFontInfoData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFontInfoData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrSet::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beFontInfoData",
        sizeof(beFontInfoData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beFontInfoData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool };
    static const char *names[] = { "_attrSet", "_cbitNo", "_tbitNo", "_width", "_height", "_align", "_kind" };
    static igMetaField **enumStorage[] = { &k_attrSet, &k_cbitNo, &k_tbitNo, &k_width, &k_height, &k_align, &k_kind };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igAttrSet::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

