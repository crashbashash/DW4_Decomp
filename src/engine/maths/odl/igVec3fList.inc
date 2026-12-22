namespace Gap {
namespace Math {

igMetaObject *igVec3fList::_Meta;
igMetaField *igVec3fList::k_data;

igVec3fList *igVec3fList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVec3fList *)_Meta->createInstance(pool);
}

igMetaObject *igVec3fList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igVec3fList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVec3fList::retrieveVTablePointer()
{
    igVec3fList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVec3fList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVec3fList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igVec3fList",
        sizeof(igVec3fList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igVec3fList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igVec3fMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
