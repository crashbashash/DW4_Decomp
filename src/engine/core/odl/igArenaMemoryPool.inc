static const char *g_arenaMemoryPoolFlagsNames[] = {
    "kSentinels", "kFillMemory", "kZeroMemory", "kAutoLock",
    "kContiguous", "kAssertOnMaxSizeReached", "kAssertOnPreSizeReached", "kAssertOnSystemMemoryExhausted",
    "kAssertOnMemoryOperation", "kInhibitArenaCountMessage",
};
static int g_arenaMemoryPoolFlagsValues[] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200,
};

namespace Gap {
namespace Core {

igMetaEnum *igArenaMemoryPool::ArenaMemoryPoolFlags_Meta;
igMetaEnum *igArenaMemoryPool::MessageLevel_Meta;
igMetaEnum *igArenaMemoryPool::HeapIntegrityCheckLevel_Meta;

igMetaEnum *igArenaMemoryPool::getArenaMemoryPoolFlagsMetaEnum() {
    if (ArenaMemoryPoolFlags_Meta == 0) {
        ArenaMemoryPoolFlags_Meta = igMetaEnum::createMetaEnum("ArenaMemoryPoolFlags", g_arenaMemoryPoolFlagsNames, g_arenaMemoryPoolFlagsValues, 0xA);
    }
    return ArenaMemoryPoolFlags_Meta;
}
}
}

static const char *g_messageLevelNames[] = {
    "kNoMessages", "kErrorMessages", "kWarningMessages", "kNotifications",
};
static int g_messageLevelValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Core {

igMetaEnum *igArenaMemoryPool::getMessageLevelMetaEnum() {
    if (MessageLevel_Meta == 0) {
        MessageLevel_Meta = igMetaEnum::createMetaEnum("MessageLevel", g_messageLevelNames, g_messageLevelValues, 4);
    }
    return MessageLevel_Meta;
}
}
}

static const char *g_heapIntegrityCheckLevelNames[] = {
    "kNoChecking", "kLightChecking", "kModerateChecking", "kHeavyChecking",
};
static int g_heapIntegrityCheckLevelValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Core {

igMetaEnum *igArenaMemoryPool::getHeapIntegrityCheckLevelMetaEnum() {
    if (HeapIntegrityCheckLevel_Meta == 0) {
        HeapIntegrityCheckLevel_Meta = igMetaEnum::createMetaEnum("HeapIntegrityCheckLevel", g_heapIntegrityCheckLevelNames, g_heapIntegrityCheckLevelValues, 4);
    }
    return HeapIntegrityCheckLevel_Meta;
}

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

igArenaMemoryPool *igArenaMemoryPool::_instantiateFromPool(igMemoryPool *pool)
{
    igArenaMemoryPool *object;

    if (ArkCore->_isBootstrapped) {
        arkRegister();
        object = (igArenaMemoryPool *)_Meta->createInstance(pool);
    } else {
        object = new (0, pool) igArenaMemoryPool(true);
        object->initDefaults();
        object->userInstantiate(0);
    }
    return object;
}

igObject *igArenaMemoryPool::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0, igMemoryPool::getCurrentMemoryPool()) igArenaMemoryPool(*this);
}

igMetaObject *igArenaMemoryPool::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igArenaMemoryPool::retrieveVTablePointer()
{
    igArenaMemoryPool temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igArenaMemoryPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igArenaMemoryPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEventTracker::arkRegister, igSemaphore::arkRegister, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMemoryPool::arkRegisterInternal,
        igMemoryPool::getClassMeta,
        getClassMetaSafe,
        "igArenaMemoryPool",
        sizeof(igArenaMemoryPool),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igArenaMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_arenaState", "_rawMemory", "_isAlchemyMemory", "_systemAllocated", "_elementSize", "_maxSize", "_size", "_preSize", "_alignment", "_eventTracker", "_isActive", "_allocationLock", "_poolIndex", "_heapIntegrityCheckLevel", "_messageLevel", "_poolOptionFlags", "_poolPreSized", "_smallestChunkSize" };
    static igMetaField **enumStorage[] = { &k_arenaState, &k_rawMemory, &k_isAlchemyMemory, &k_systemAllocated, &k_elementSize, &k_maxSize, &k_size, &k_preSize, &k_alignment, &k_eventTracker, &k_isActive, &k_allocationLock, &k_poolIndex, &k_heapIntegrityCheckLevel, &k_messageLevel, &k_poolOptionFlags, &k_poolPreSized, &k_smallestChunkSize };
    static int offsets[] = { 112, 124, 128, 136, 144, 152, 160, 168, 172, 176, 116, 120, 180, 184, 188, 192, 196, 200 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 18);
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_resetMethod = igMetaField::kResetByNoReset;
        metaField->_persistent = 0;
    }
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(0xFFFFFFFFFFFFFFFFULL);
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(8);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igEventTracker::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->setDefault(-1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->setDefault((int)_defaultHeapIntegrityCheckLevel);
        metaField->_getMetaEnumFunction = igArenaMemoryPool::getHeapIntegrityCheckLevelMetaEnum;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->setDefault((int)_defaultMessageLevel);
        metaField->_getMetaEnumFunction = igArenaMemoryPool::getMessageLevelMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->setDefault(_defaultPoolOptionFlags);
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->setDefault(16);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igMemoryPool::getClassMetaSafe;
}
}
}
