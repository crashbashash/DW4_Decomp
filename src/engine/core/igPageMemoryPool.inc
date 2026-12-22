namespace Gap {
namespace Core {

igObject *igPageMemoryPool::cloneViaMetadata(int copyMode)
{
    if (g_objectSystem->active != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0, (igMemoryPool *)Memory_GetDefaultAllocator()) igPageMemoryPool(*this);
}
}
}

namespace Gap {
namespace Core {

igMetaObject *igPageMemoryPool::_Meta;
igMetaField *igPageMemoryPool::k_maxSize;
igMetaField *igPageMemoryPool::k_eventTracker;
igMetaField *igPageMemoryPool::k_isActive;
igMetaField *igPageMemoryPool::k_allocationLock;
igMetaField *igPageMemoryPool::k_poolIndex;
igMetaField *igPageMemoryPool::k_messageLevel;
igMetaField *igPageMemoryPool::k_poolOptionFlags;
igMetaEnum *igArenaMemoryPool::ArenaMemoryPoolFlags_Meta;
igMetaEnum *igArenaMemoryPool::MessageLevel_Meta;
igMetaEnum *igArenaMemoryPool::HeapIntegrityCheckLevel_Meta;

igMetaObject *igPageMemoryPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPageMemoryPool::retrieveVTablePointer()
{
    igPageMemoryPool temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPageMemoryPool::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPageMemoryPool::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { igEventTracker_EnsureRegistered, Gap::Core::igSemaphore::arkRegister, 0 };

    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igMemoryPool::arkRegisterInternal,
        Gap::Core::igMemoryPool::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPageMemoryPool",
        sizeof(igPageMemoryPool),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

int igPageMemoryPool::_defaultPoolOptionFlags = 6;

int igPageMemoryPool::_defaultMessageLevel = 1;

void igPageMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_maxSize", "_eventTracker", "_isActive", "_allocationLock", "_poolIndex", "_messageLevel", "_poolOptionFlags" };
    static igMetaField **enumStorage[] = { &k_maxSize, &k_eventTracker, &k_isActive, &k_allocationLock, &k_poolIndex, &k_messageLevel, &k_poolOptionFlags };
    static int offsets[] = { 120, 128, 112, 116, 132, 136, 140 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 7);
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(0xFFFFFFFFFFFFFFFFULL);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)igEventTracker_GetOrCreateMetaObject();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Core::igSemaphore::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(-1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->setDefault((int)_defaultMessageLevel);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igPageMemoryPool::getMessageLevelMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault((int)_defaultPoolOptionFlags);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Core::igMemoryPool::getClassMetaSafe;
}
}
}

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
}
}

