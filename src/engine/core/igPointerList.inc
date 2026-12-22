namespace Gap {
namespace Core {

igMetaObject *igPointerList::_Meta;
igMetaField *igPointerList::k_data;

igPointerList *igPointerList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPointerList *)_Meta->createInstance(pool);
}

igMetaObject *igPointerList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igPointerList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPointerList::retrieveVTablePointer()
{
    igPointerList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPointerList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPointerList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igPointerList",
        sizeof(igPointerList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPointerList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igRawRefMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

