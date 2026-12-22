namespace Gap {
namespace Bec {

igMetaObject *beSaveApi::_Meta;
igMetaField *beSaveApi::k_orderType;
igMetaField *beSaveApi::k_isConAllChk;
igMetaField *beSaveApi::k_connect;
igMetaField *beSaveApi::k_result;
igMetaField *beSaveApi::k_isEnd;
igMetaField *beSaveApi::k_dummyCount;
igMetaField *beSaveApi::k_st0;
igMetaField *beSaveApi::k_st1;
igMetaField *beSaveApi::k_st2;
igMetaField *beSaveApi::k_st3;
igMetaField *beSaveApi::k_imageWork;
igMetaField *beSaveApi::k_mountWork;
igMetaField *beSaveApi::k_iconWork;

igMetaObject *beSaveApi::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSaveApi::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void beSaveApi::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSaveApi::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSaveMemoryObj::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beSaveApi",
        sizeof(beSaveApi),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSaveApi::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_orderType", "_isConAllChk", "_connect", "_result", "_isEnd", "_dummyCount", "_st0", "_st1", "_st2", "_st3", "_imageWork", "_mountWork", "_iconWork" };
    static igMetaField **enumStorage[] = { &k_orderType, &k_isConAllChk, &k_connect, &k_result, &k_isEnd, &k_dummyCount, &k_st0, &k_st1, &k_st2, &k_st3, &k_imageWork, &k_mountWork, &k_iconWork };
    static int offsets[] = { 12, 16, 20, 24, 28, 8, 32, 36, 40, 44, 48, 52, 56 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 13);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = beSaveMemoryObj::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = beSaveMemoryObj::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = beSaveMemoryObj::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

