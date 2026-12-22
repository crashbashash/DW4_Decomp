namespace Gap {
namespace Core {

igMetaObject *igFloatList::_Meta;
igMetaField *igFloatList::k_data;

igFloatList *igFloatList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igFloatList *)_Meta->createInstance(pool);
}

igMetaObject *igFloatList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igFloatList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igFloatList::retrieveVTablePointer()
{
    igFloatList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igFloatList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igFloatList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igFloatList",
        sizeof(igFloatList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igFloatList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igFloatMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

