namespace Gap {
namespace Core {

igMetaObject *igShortList::_Meta;
igMetaField *igShortList::k_data;

igShortList *igShortList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igShortList *)_Meta->createInstance(pool);
}

igMetaObject *igShortList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igShortList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igShortList::retrieveVTablePointer()
{
    igShortList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igShortList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igShortList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igShortList",
        sizeof(igShortList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igShortList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igShortMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

