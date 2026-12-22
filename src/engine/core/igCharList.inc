namespace Gap {
namespace Core {

igMetaObject *igCharList::_Meta;
igMetaField *igCharList::k_data;

igCharList *igCharList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igCharList *)_Meta->createInstance(pool);
}

igMetaObject *igCharList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igCharList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igCharList::retrieveVTablePointer()
{
    igCharList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igCharList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igCharList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igCharList",
        sizeof(igCharList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igCharList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igCharMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

