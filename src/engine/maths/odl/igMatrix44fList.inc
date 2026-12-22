namespace Gap {
namespace Math {

igMetaObject *igMatrix44fList::_Meta;
igMetaField *igMatrix44fList::k_data;

igMetaObject *igMatrix44fList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMatrix44fList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMatrix44fList::retrieveVTablePointer()
{
    igMatrix44fList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMatrix44fList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMatrix44fList::arkRegisterInternal()
{
    MathsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igDataList::arkRegisterInternal,
        igDataList::getClassMeta,
        getClassMetaSafe,
        "igMatrix44fList",
        sizeof(igMatrix44fList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMatrix44fList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->cloneViaMetadata(1);
        metaField->_memType = igMatrix44fMetaField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
