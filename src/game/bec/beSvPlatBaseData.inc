namespace Gap {
namespace Bec {

igMetaObject *beSvPlatBaseData::_Meta;
igMetaField *beSvPlatBaseData::k_connectMax;
igMetaField *beSvPlatBaseData::k_slotList;
igMetaField *beSvPlatBaseData::k_dataSize;
igMetaField *beSvPlatBaseData::k_memNeed;

igMetaObject *beSvPlatBaseData::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beSvPlatBaseData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beSvPlatBaseData::retrieveVTablePointer()
{
    beSvPlatBaseData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beSvPlatBaseData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beSvPlatBaseData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSvSlotDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "beSvPlatBaseData",
        sizeof(beSvPlatBaseData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beSvPlatBaseData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_connectMax", "_slotList", "_dataSize", "_memNeed" };
    static igMetaField **enumStorage[] = { &k_connectMax, &k_slotList, &k_dataSize, &k_memNeed };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beSvSlotDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

