namespace Gap {
namespace Core {

igMetaObject *igObjectList::_Meta;
igMetaField *igObjectList::k_data;

igObjectList *igObjectList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igObjectList *)_Meta->createInstance(pool);
}

/* Created with allocation only, no field registration, when missing. */
igMetaObject *igObjectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igObjectList::retrieveVTablePointer()
{
    igObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igObjectList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igObjectList",
        sizeof(igObjectList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igObjectList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igObjectRefMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

