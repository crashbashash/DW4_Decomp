namespace Gap {
namespace Core {

igMetaObject *igStandardQueue::_Meta;
igMetaField *igStandardQueue::k_insertLock;
igMetaField *igStandardQueue::k_removeLock;
igMetaField *igStandardQueue::k_queueSema;
igMetaField *igStandardQueue::k_capacity;
igMetaField *igStandardQueue::k_insertElement;
igMetaField *igStandardQueue::k_removeElement;
igMetaField *igStandardQueue::k_data;
igMetaField *igStandardQueue::k_maxCapacity;

igMetaObject *igStandardQueue::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStandardQueue::retrieveVTablePointer()
{
    igStandardQueue temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
void igStandardQueue::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStandardQueue::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igSemaphore::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igQueue::arkRegisterInternal,
        igQueue::getClassMeta,
        getClassMetaSafe,
        "igStandardQueue",
        sizeof(igStandardQueue),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igStandardQueue::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_insertLock", "_removeLock", "_queueSema", "_capacity", "_insertElement", "_removeElement", "_data", "_maxCapacity" };
    static igMetaField **enumStorage[] = { &k_insertLock, &k_removeLock, &k_queueSema, &k_capacity, &k_insertElement, &k_removeElement, &k_data, &k_maxCapacity };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(4);
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_memType = igRawRefMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(8192);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igQueue::getClassMetaSafe;
}
}
}

