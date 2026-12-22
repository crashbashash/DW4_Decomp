namespace Gap {
namespace Utils {

igMetaObject *igDataPumpManager::_Meta;
igMetaField *igDataPumpManager::k_dataPumpList;

igMetaObject *igDataPumpManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDataPumpManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDataPumpManager::retrieveVTablePointer()
{
    igDataPumpManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDataPumpManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDataPumpManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDataPumpList::arkRegister, 0 };

    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igDataPumpManager",
        sizeof(igDataPumpManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igDataPumpManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataPumpList" };
    static igMetaField **enumStorage[] = { &k_dataPumpList };
    static int offsets[] = { 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igDataPumpList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
