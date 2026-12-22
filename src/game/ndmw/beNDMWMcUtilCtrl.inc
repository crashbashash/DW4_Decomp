namespace Gap {
namespace Bec {

igMetaObject *beNDMWMcUtilCtrl::_Meta;
igMetaField *beNDMWMcUtilCtrl::k_messenger;
igMetaField *beNDMWMcUtilCtrl::k_isUseUtil;
igMetaField *beNDMWMcUtilCtrl::k_isRdy;
igMetaField *beNDMWMcUtilCtrl::k_isRun;
igMetaField *beNDMWMcUtilCtrl::k_isMtap;
igMetaField *beNDMWMcUtilCtrl::k_isFormatRun;
igMetaField *beNDMWMcUtilCtrl::k_tgCon;
igMetaField *beNDMWMcUtilCtrl::k_usePlNo;
igMetaField *beNDMWMcUtilCtrl::k_kind;
igMetaField *beNDMWMcUtilCtrl::k_result;
igMetaField *beNDMWMcUtilCtrl::k_isResult;
igMetaField *beNDMWMcUtilCtrl::k_svData;
igMetaField *beNDMWMcUtilCtrl::k_slot;
igMetaField *beNDMWMcUtilCtrl::k_st0;
igMetaField *beNDMWMcUtilCtrl::k_st1;
igMetaField *beNDMWMcUtilCtrl::k_st2;
igMetaField *beNDMWMcUtilCtrl::k_st3;

beNDMWMcUtilCtrl *beNDMWMcUtilCtrl::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWMcUtilCtrl *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWMcUtilCtrl::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWMcUtilCtrl::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWMcUtilCtrl::retrieveVTablePointer()
{
    beNDMWMcUtilCtrl temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWMcUtilCtrl::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWMcUtilCtrl::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessenger::arkRegister, beSaveDataDeliver::arkRegister, beNDMWMcSlotList::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beNDMWMcUtilCtrl",
        sizeof(beNDMWMcUtilCtrl),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWMcUtilCtrl::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_isUseUtil", "_isRdy", "_isRun", "_isMtap", "_isFormatRun", "_tgCon", "_usePlNo", "_kind", "_result", "_isResult", "_svData", "_slot", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_isUseUtil, &k_isRdy, &k_isRun, &k_isMtap, &k_isFormatRun, &k_tgCon, &k_usePlNo, &k_kind, &k_result, &k_isResult, &k_svData, &k_slot, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 8, 12, 13, 14, 15, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 17);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = beSaveDataDeliver::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = beNDMWMcSlotList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

