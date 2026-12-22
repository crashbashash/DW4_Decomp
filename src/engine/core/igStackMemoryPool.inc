namespace Gap {
namespace Core {

igMetaObject *igStackMemoryPool::_Meta;
igMetaField *igStackMemoryPool::k_poolIndex;
igMetaField *igStackMemoryPool::k_alignment;
igMetaField *igStackMemoryPool::k_rawMemory;
igMetaField *igStackMemoryPool::k_totalSize;
igMetaField *igStackMemoryPool::k_elementSize;
igMetaField *igStackMemoryPool::k_stackPtr;
igMetaField *igStackMemoryPool::k_nextInt;
igMetaField *igStackMemoryPool::k_isActive;
igMetaField *igStackMemoryPool::k_isAlchemyMemory;
igMetaField *igStackMemoryPool::k_eventTracker;
igMetaEnum *igMallocMemoryPool::MessageLevel_Meta;

igStackMemoryPool *igStackMemoryPool::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igStackMemoryPool *)_Meta->createInstance(pool);
}

igMetaObject *igStackMemoryPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igStackMemoryPool::retrieveVTablePointer()
{
    igStackMemoryPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igStackMemoryPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igStackMemoryPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEventTracker::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igMemoryPool::arkRegisterInternal,
        igMemoryPool::getClassMeta,
        getClassMetaSafe,
        "igStackMemoryPool",
        sizeof(igStackMemoryPool),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igStackMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_poolIndex", "_alignment", "_rawMemory", "_totalSize", "_elementSize", "_stackPtr", "_nextInt", "_isActive", "_isAlchemyMemory", "_eventTracker" };
    static igMetaField **enumStorage[] = { &k_poolIndex, &k_alignment, &k_rawMemory, &k_totalSize, &k_elementSize, &k_stackPtr, &k_nextInt, &k_isActive, &k_isAlchemyMemory, &k_eventTracker };
    static int offsets[] = { 144, 112, 116, 120, 128, 132, 136, 140, 141, 148 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(4);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igEventTracker::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

