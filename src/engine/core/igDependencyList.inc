namespace Gap {
namespace Core {

igMetaObject *igDependencyList::_Meta;
igMetaField *igDependencyList::k_data;

igMetaObject *igDependencyList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDependencyList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDependencyList::retrieveVTablePointer()
{
    igDependencyList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDependencyList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDependencyList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igDependencyList",
        sizeof(igDependencyList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igDependencyList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igDependencyMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}

