namespace Gap {
namespace Core {

igMetaObject *igMemoryPool::_Meta;
igMetaField *igMemoryPool::k_localAllocated;
igMetaField *igMemoryPool::k_localFreed;
igMetaField *igMemoryPool::k_localNetAllocated;
igMetaField *igMemoryPool::k_localNetAllocatedHigh;
igMetaField *igMemoryPool::k_localAllocatedWithOverhead;
igMetaField *igMemoryPool::k_localFreedWithOverhead;
igMetaField *igMemoryPool::k_localNetAllocatedWithOverhead;
igMetaField *igMemoryPool::k_localNetAllocatedWithOverheadHigh;
igMetaField *igMemoryPool::k_localAllocationCount;
igMetaField *igMemoryPool::k_localFreeCount;
igMetaField *igMemoryPool::k_localNetAllocationCount;
igMetaField *igMemoryPool::k_localNetAllocationCountHigh;
igMetaField *igMemoryPool::k_updateStatistics;
igMetaField *igMemoryPool::k_updateGlobalStatistics;

igMetaObject *igMemoryPool::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igMemoryPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igMemoryPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMemoryPool::arkRegisterInternal()
{
    return igArkRegister(
        true,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igMemoryPool",
        sizeof(igMemoryPool),
        0,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_localAllocated", "_localFreed", "_localNetAllocated", "_localNetAllocatedHigh", "_localAllocatedWithOverhead", "_localFreedWithOverhead", "_localNetAllocatedWithOverhead", "_localNetAllocatedWithOverheadHigh", "_localAllocationCount", "_localFreeCount", "_localNetAllocationCount", "_localNetAllocationCountHigh", "_updateStatistics", "_updateGlobalStatistics" };
    static igMetaField **enumStorage[] = { &k_localAllocated, &k_localFreed, &k_localNetAllocated, &k_localNetAllocatedHigh, &k_localAllocatedWithOverhead, &k_localFreedWithOverhead, &k_localNetAllocatedWithOverhead, &k_localNetAllocatedWithOverheadHigh, &k_localAllocationCount, &k_localFreeCount, &k_localNetAllocationCount, &k_localNetAllocationCountHigh, &k_updateStatistics, &k_updateGlobalStatistics };
    static int offsets[] = { 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 105 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 14);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igArenaMemoryPool::getClassMetaSafe;
}
}
}

