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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
void igStandardQueue::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igStandardQueue::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igSemaphore::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igQueue::arkRegisterInternal,
        Gap::Core::igQueue::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igStandardQueue",
        sizeof(igStandardQueue),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igStandardQueue::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_insertLock", "_removeLock", "_queueSema", "_capacity", "_insertElement", "_removeElement", "_data", "_maxCapacity" };
    static igMetaField **enumStorage[] = { &k_insertLock, &k_removeLock, &k_queueSema, &k_capacity, &k_insertElement, &k_removeElement, &k_data, &k_maxCapacity };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igSemaphore::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(4);
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->_memType = (int)Gap::Core::igRawRefMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->setDefault(8192);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Core::igQueue::getClassMetaSafe;
}
}
}

