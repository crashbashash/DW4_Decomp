namespace Gap {
namespace Core {

igMetaObject *igStringRefList::_Meta;
igMetaField *igStringRefList::k_data;

igStringRefList *igStringRefList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igStringRefList *)_Meta->createInstance(pool);
}

igMetaObject *igStringRefList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igStringRefList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStringRefList::retrieveVTablePointer()
{
    igStringRefList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStringRefList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStringRefList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igStringRefList",
        sizeof(igStringRefList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igStringRefList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igStringMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

