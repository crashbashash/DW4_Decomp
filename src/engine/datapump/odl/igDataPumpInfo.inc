namespace Gap {
namespace Utils {

igMetaObject *igDataPumpInfo::_Meta;
igMetaField *igDataPumpInfo::k_dataPumpList;

igDataPumpInfo *igDataPumpInfo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igDataPumpInfo *)_Meta->createInstance(pool);
}

igMetaObject *igDataPumpInfo::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDataPumpInfo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDataPumpInfo::retrieveVTablePointer()
{
    igDataPumpInfo temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDataPumpInfo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDataPumpInfo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDataPumpList::arkRegister, 0 };

    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfo::arkRegisterInternal,
        igInfo::getClassMeta,
        getClassMetaSafe,
        "igDataPumpInfo",
        sizeof(igDataPumpInfo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDataPumpInfo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataPumpList" };
    static igMetaField **enumStorage[] = { &k_dataPumpList };
    static int offsets[] = { 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igDataPumpList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
