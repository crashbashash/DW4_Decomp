namespace Gap {
namespace Core {

igMetaObject *igDataList::_Meta;
igMetaField *igDataList::k_count;
igMetaField *igDataList::k_capacity;
igMetaField *igDataList::k_data;

igDataList *igDataList::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igDataList *)_Meta->createInstance(pool);
}

/* Created with allocation only when missing. */
igMetaObject *igDataList::getClassTypeLazy() {
    if (igDataList::getClassMeta() == 0) {
        g_igDataList_metaObject = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    }
    return igDataList::getClassMeta();
}

igMetaObject *igDataList::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDataList::retrieveVTablePointer()
{
    igDataList temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igDataList::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDataList::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igDataList",
        sizeof(igDataList),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igDataList::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_count", "_capacity", "_data" };
    static igMetaField **enumStorage[] = { &k_count, &k_capacity, &k_data };
    static int offsets[] = { 8, 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_memType = igUnsignedCharMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

