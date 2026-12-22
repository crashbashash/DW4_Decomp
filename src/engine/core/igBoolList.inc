namespace Gap {
namespace Core {

igMetaObject *igBoolList::_Meta;
igMetaField *igBoolList::k_data;

igBoolList *igBoolList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igBoolList *)_Meta->createInstance(pool);
}

igMetaObject *igBoolList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igBoolList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igBoolList::retrieveVTablePointer()
{
    igBoolList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igBoolList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igBoolList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igBoolList",
        sizeof(igBoolList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igBoolList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igBoolMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

