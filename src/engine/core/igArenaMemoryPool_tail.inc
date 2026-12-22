namespace Gap {
namespace Core {

igMetaObject *igArenaMemoryPool::_Meta;
igMetaField *igArenaMemoryPool::k_arenaState;
igMetaField *igArenaMemoryPool::k_rawMemory;
igMetaField *igArenaMemoryPool::k_isAlchemyMemory;
igMetaField *igArenaMemoryPool::k_systemAllocated;
igMetaField *igArenaMemoryPool::k_elementSize;
igMetaField *igArenaMemoryPool::k_maxSize;
igMetaField *igArenaMemoryPool::k_size;
igMetaField *igArenaMemoryPool::k_preSize;
igMetaField *igArenaMemoryPool::k_alignment;
igMetaField *igArenaMemoryPool::k_eventTracker;
igMetaField *igArenaMemoryPool::k_isActive;
igMetaField *igArenaMemoryPool::k_allocationLock;
igMetaField *igArenaMemoryPool::k_poolIndex;
igMetaField *igArenaMemoryPool::k_heapIntegrityCheckLevel;
igMetaField *igArenaMemoryPool::k_messageLevel;
igMetaField *igArenaMemoryPool::k_poolOptionFlags;
igMetaField *igArenaMemoryPool::k_poolPreSized;
igMetaField *igArenaMemoryPool::k_smallestChunkSize;

igArenaMemoryPool *igArenaMemoryPool::_instantiateFromPool(igMemoryPoolView *pool)
{
    igArenaMemoryPool *object;

    if (g_objectSystem->active != 0) {
        arkRegister();
        object = (igArenaMemoryPool *)igMetaObject_CreateInstance(_Meta, pool);
    } else {
        object = new (0, pool) igArenaMemoryPool(true);
        object->initDefaults();
        object->userConstruct(0);
    }
    return object;
}

igObject *igArenaMemoryPool::cloneViaMetadata(int copyMode)
{
    if (g_objectSystem->active != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0, (igMemoryPool *)Memory_GetDefaultAllocator()) igArenaMemoryPool(*this);
}

igMetaObject *igArenaMemoryPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igArenaMemoryPool::retrieveVTablePointer()
{
    igArenaMemoryPool temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igArenaMemoryPool::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igArenaMemoryPool::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { igEventTracker_EnsureRegistered, Gap::Core::igSemaphore::arkRegister, 0 };

    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igMemoryPool::arkRegisterInternal,
        Gap::Core::igMemoryPool::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igArenaMemoryPool",
        sizeof(igArenaMemoryPool),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

int igArenaMemoryPool::_defaultMessageLevel = 1;
int igArenaMemoryPool::_defaultPoolOptionFlags = 0xc;
int igArenaMemoryPool::_defaultHeapIntegrityCheckLevel;

void igArenaMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_arenaState", "_rawMemory", "_isAlchemyMemory", "_systemAllocated", "_elementSize", "_maxSize", "_size", "_preSize", "_alignment", "_eventTracker", "_isActive", "_allocationLock", "_poolIndex", "_heapIntegrityCheckLevel", "_messageLevel", "_poolOptionFlags", "_poolPreSized", "_smallestChunkSize" };
    static igMetaField **enumStorage[] = { &k_arenaState, &k_rawMemory, &k_isAlchemyMemory, &k_systemAllocated, &k_elementSize, &k_maxSize, &k_size, &k_preSize, &k_alignment, &k_eventTracker, &k_isActive, &k_allocationLock, &k_poolIndex, &k_heapIntegrityCheckLevel, &k_messageLevel, &k_poolOptionFlags, &k_poolPreSized, &k_smallestChunkSize };
    static int offsets[] = { 112, 124, 128, 136, 144, 152, 160, 168, 172, 176, 116, 120, 180, 184, 188, 192, 196, 200 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 18);
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_resetMethod = 3;
        metaField->_persistent = 0;
    }
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault(0xFFFFFFFFFFFFFFFFULL);
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->setDefault(8);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->_metaObject = (int)igEventTracker_GetOrCreateMetaObject();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 11);
        metaField->_metaObject = (int)Gap::Core::igSemaphore::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 12);
        metaField->setDefault(-1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 13);
        metaField->setDefault((int)_defaultHeapIntegrityCheckLevel);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igArenaMemoryPool::getHeapIntegrityCheckLevelMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 14);
        metaField->setDefault((int)_defaultMessageLevel);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igArenaMemoryPool::getMessageLevelMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 15);
        metaField->setDefault((int)_defaultPoolOptionFlags);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 17);
        metaField->setDefault(16);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Core::igMemoryPool::getClassMetaSafe;
}
}
}

