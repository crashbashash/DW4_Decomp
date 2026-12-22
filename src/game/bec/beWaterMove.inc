namespace Gap {
namespace Bec {

igMetaObject *beWaterMove::_Meta;
igMetaField *beWaterMove::k_baseTime;
igMetaField *beWaterMove::k_elapseTime;
igMetaField *beWaterMove::k_maxTime;
igMetaField *beWaterMove::k_targetData;
igMetaField *beWaterMove::k_dataList;

igMetaObject *beWaterMove::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beWaterMove::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beWaterMove::retrieveVTablePointer()
{
    beWaterMove temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beWaterMove::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beWaterMove::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beWaterMoveDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beWaterMove",
        sizeof(beWaterMove),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beWaterMove::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_baseTime", "_elapseTime", "_maxTime", "_targetData", "_dataList" };
    static igMetaField **enumStorage[] = { &k_baseTime, &k_elapseTime, &k_maxTime, &k_targetData, &k_dataList };
    static int offsets[] = { 8, 16, 24, 32, 36 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beWaterMoveDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

