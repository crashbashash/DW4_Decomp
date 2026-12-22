namespace Gap {
namespace Opt {

igMetaObject *igItemDataBaseList::_Meta;
igMetaField *igItemDataBaseList::k_data;

igMetaObject *igItemDataBaseList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igItemDataBaseList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igItemDataBaseList::retrieveVTablePointer()
{
    igItemDataBaseList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igItemDataBaseList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igItemDataBaseList::arkRegisterInternal()
{
    _libIGOpt_Init();
    return igArkRegister(
        false,
        &_Meta,
        igCompoundList::arkRegisterInternal,
        igCompoundList::getClassMeta,
        getClassMetaSafe,
        "igItemDataBaseList",
        sizeof(igItemDataBaseList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igItemDataBaseList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->createCopy(kDeepCopy);
        metaField->_memType = igItemDataBaseField::getMetaField();
        metaField->_memSize = 0;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
