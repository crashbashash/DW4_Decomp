namespace Gap {
namespace Core {

igMetaObject *igUnsignedShortList::_Meta;
igMetaField *igUnsignedShortList::k_data;

igUnsignedShortList *igUnsignedShortList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igUnsignedShortList *)_Meta->createInstance(pool);
}

igMetaObject *igUnsignedShortList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igUnsignedShortList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igUnsignedShortList::retrieveVTablePointer()
{
    igUnsignedShortList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igUnsignedShortList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igUnsignedShortList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igUnsignedShortList",
        sizeof(igUnsignedShortList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igUnsignedShortList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igUnsignedShortMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

