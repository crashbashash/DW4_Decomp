namespace Gap {
namespace Utils {

igMetaObject *igLongStack::_Meta;
igMetaField *igLongStack::k_data;

igMetaObject *igLongStack::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLongStack::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLongStack::retrieveVTablePointer()
{
    igLongStack temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLongStack::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLongStack::arkRegisterInternal()
{
    DataPumpLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igLongStack",
        sizeof(igLongStack),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igLongStack::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igLongMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
