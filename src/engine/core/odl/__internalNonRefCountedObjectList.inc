namespace Gap {
namespace Core {

__internalNonRefCountedObjectList *__internalNonRefCountedObjectList::_instantiateFromPool(igMemoryPool *pool)
{
    __internalNonRefCountedObjectList *list;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        list = (__internalNonRefCountedObjectList *)_Meta->createInstance(pool);
    } else {
        list = new (0, pool) __internalNonRefCountedObjectList(true);
        list->initDefaults();
        list->userInstantiate(0);
    }
    return list;
}

igObject *__internalNonRefCountedObjectList::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0) __internalNonRefCountedObjectList(*this);
}

igMetaObject *__internalNonRefCountedObjectList::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *__internalNonRefCountedObjectList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *__internalNonRefCountedObjectList::retrieveVTablePointer()
{
    __internalNonRefCountedObjectList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void __internalNonRefCountedObjectList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *__internalNonRefCountedObjectList::arkRegisterInternal()
{
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "__internalNonRefCountedObjectList",
        sizeof(__internalNonRefCountedObjectList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void __internalNonRefCountedObjectList::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_data", "_count" };
    static igMetaField **enumStorage[] = { &k_data, &k_count };
    static int offsets[] = { 8, 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_memType = igObjectRefMetaField::getMetaField();
        metaField->_memSize = 64;
        metaField->_construct = 1;
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
