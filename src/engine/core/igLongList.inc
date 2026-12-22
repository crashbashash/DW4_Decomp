namespace Gap {
namespace Core {

igMetaObject *igLongList::_Meta;
igMetaField *igLongList::k_data;

igMetaObject *igLongList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igLongList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLongList::retrieveVTablePointer()
{
    igLongList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLongList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLongList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igLongList",
        sizeof(igLongList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igLongList::arkRegisterInitialize()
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

