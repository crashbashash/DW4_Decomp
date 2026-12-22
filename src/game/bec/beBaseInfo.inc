namespace Gap {
namespace Bec {

igMetaObject *beBaseInfo::_Meta;
igMetaField *beBaseInfo::k_dataList;
igMetaField *beBaseInfo::k_ramList;

igMetaObject *beBaseInfo::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beBaseInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beBaseInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBaseInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beBaseInfoDataList::arkRegister, beBaseInfoRamList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "beBaseInfo",
        sizeof(beBaseInfo),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beBaseInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataList", "_ramList" };
    static igMetaField **enumStorage[] = { &k_dataList, &k_ramList };
    static int offsets[] = { 20, 24 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beBaseInfoDataList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beBaseInfoRamList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

