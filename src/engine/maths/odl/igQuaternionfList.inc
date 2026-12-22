namespace Gap {
namespace Math {

igMetaObject *igQuaternionfList::_Meta;
igMetaField *igQuaternionfList::k_data;

igQuaternionfList *igQuaternionfList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igQuaternionfList *)_Meta->createInstance(pool);
}

igMetaObject *igQuaternionfList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igQuaternionfList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igQuaternionfList::retrieveVTablePointer()
{
    igQuaternionfList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igQuaternionfList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igQuaternionfList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igQuaternionfList",
        sizeof(igQuaternionfList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igQuaternionfList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igVec4fMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
