namespace Gap {
namespace Bec {

igMetaObject *beBaseInfoRam::_Meta;
igMetaField *beBaseInfoRam::k_ramNo;
igMetaField *beBaseInfoRam::k_parentInfo;
igMetaField *beBaseInfoRam::k_parentManager;
igMetaField *beBaseInfoRam::k_isRun;
igMetaField *beBaseInfoRam::k_st0;
igMetaField *beBaseInfoRam::k_st1;
igMetaField *beBaseInfoRam::k_st2;
igMetaField *beBaseInfoRam::k_st3;
igMetaField *beBaseInfoRam::k_dataList;

igMetaObject *beBaseInfoRam::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beBaseInfoRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beBaseInfoRam::retrieveVTablePointer()
{
    beBaseInfoRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beBaseInfoRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beBaseInfoRam::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beBaseInfo::arkRegister, beBaseInfoManager::arkRegister, beBaseInfoDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beBaseInfoRam",
        sizeof(beBaseInfoRam),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beBaseInfoRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_ramNo", "_parentInfo", "_parentManager", "_isRun", "_st0", "_st1", "_st2", "_st3", "_dataList" };
    static igMetaField **enumStorage[] = { &k_ramNo, &k_parentInfo, &k_parentManager, &k_isRun, &k_st0, &k_st1, &k_st2, &k_st3, &k_dataList };
    static int offsets[] = { 8, 12, 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beBaseInfo::getClassTypeLazy();
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beBaseInfoManager::getClassTypeLazy();
        metaField->_refCounted = 0;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = beBaseInfoDataList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

