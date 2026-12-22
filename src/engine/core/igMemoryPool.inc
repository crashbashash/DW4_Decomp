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
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMemoryPool::arkRegisterInternal()
{
    return igMetaObject_RegisterClass(
        true,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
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
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_localAllocated", "_localFreed", "_localNetAllocated", "_localNetAllocatedHigh", "_localAllocatedWithOverhead", "_localFreedWithOverhead", "_localNetAllocatedWithOverhead", "_localNetAllocatedWithOverheadHigh", "_localAllocationCount", "_localFreeCount", "_localNetAllocationCount", "_localNetAllocationCountHigh", "_updateStatistics", "_updateGlobalStatistics" };
    static igMetaField **enumStorage[] = { &k_localAllocated, &k_localFreed, &k_localNetAllocated, &k_localNetAllocatedHigh, &k_localAllocatedWithOverhead, &k_localFreedWithOverhead, &k_localNetAllocatedWithOverhead, &k_localNetAllocatedWithOverheadHigh, &k_localAllocationCount, &k_localFreeCount, &k_localNetAllocationCount, &k_localNetAllocationCountHigh, &k_updateStatistics, &k_updateGlobalStatistics };
    static int offsets[] = { 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 105 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 14);
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_abstractProxy = (void (*)())Gap::Core::igArenaMemoryPool::getClassMetaSafe;
}
}
}

