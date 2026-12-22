namespace Gap {
namespace Core {

igMetaObject *__internalObjectList::_Meta;
igMetaField *__internalObjectList::k_data;

__internalObjectList *__internalObjectList::_instantiateFromPool(igMemoryPool *pool)
{
    __internalObjectList *list;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        list = (__internalObjectList *)_Meta->createInstance(pool);
    } else {
        list = new (0, pool) __internalObjectList(true);
        list->initDefaults();
        list->userInstantiate(0);
    }
    return list;
}

igObject *__internalObjectList::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) __internalObjectList(*this);
}

igMetaObject *__internalObjectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *__internalObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *__internalObjectList::retrieveVTablePointer()
{
    __internalObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void __internalObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *__internalObjectList::arkRegisterInternal()
{
    return igArkRegister(
        false,
        &_Meta,
        __internalNonRefCountedObjectList::arkRegisterInternal,
        __internalNonRefCountedObjectList::getClassMeta,
        getClassMetaSafe,
        "__internalObjectList",
        sizeof(__internalObjectList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

igMetaObject *__internalNonRefCountedObjectList::_Meta;
igMetaField *__internalNonRefCountedObjectList::k_data;
igMetaField *__internalNonRefCountedObjectList::k_count;

void __internalObjectList::arkRegisterInitialize()
{
    igMetaObject *metaObject = _Meta;	// cache in a local variable

    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getMetaField("_data");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igMemoryRefMetaField *)metaField->createCopy(kDeepCopy);
        metaField->_refCounted = 1;
        metaField->_externalEnumStorage = &k_data;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
}
}
}
