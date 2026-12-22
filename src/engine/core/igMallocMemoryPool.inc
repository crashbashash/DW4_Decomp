static const char *g_igMallocMemoryPool_messageLevelNames[] = {
    "kNoMessages", "kErrorMessages", "kWarningMessages", "kNotifications",
};
static int g_igMallocMemoryPool_messageLevelValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Core {

igMetaEnum *igMallocMemoryPool::getMessageLevelMetaEnum() {
    if (MessageLevel_Meta == 0) {
        MessageLevel_Meta = igMetaEnum::createMetaEnum("MessageLevel", g_igMallocMemoryPool_messageLevelNames, g_igMallocMemoryPool_messageLevelValues, 4);
    }
    return MessageLevel_Meta;
}

unsigned char igMallocMemoryPool::_instanceCount;

void igMallocMemoryPool::initDefaults()
{
    _instanceCount++;
    igMemoryPool::initDefaults();
}
}
}

namespace Gap {
namespace Core {

igObject *igMallocMemoryPool::cloneViaMetadata(int copyMode)
{
    if (g_objectSystem->active != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0, (igMemoryPool *)Memory_GetDefaultAllocator()) igMallocMemoryPool(*this);
}
}
}

namespace Gap {
namespace Core {

igMetaObject *igMallocMemoryPool::_Meta;
igMetaField *igMallocMemoryPool::k_poolIndex;
igMetaField *igMallocMemoryPool::k_elementSize;
igMetaField *igMallocMemoryPool::k_maxSize;
igMetaField *igMallocMemoryPool::k_size;
igMetaField *igMallocMemoryPool::k_alignment;
igMetaField *igMallocMemoryPool::k_eventTracker;
igMetaField *igMallocMemoryPool::k_isActive;
igMetaField *igMallocMemoryPool::k_allocationLock;
igMetaField *igMallocMemoryPool::k_messageLevel;
igMetaField *igMallocMemoryPool::k_poolOptionFlags;

igMetaObject *igMallocMemoryPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igMallocMemoryPool::retrieveVTablePointer()
{
    igMallocMemoryPool temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igMallocMemoryPool::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igMallocMemoryPool::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { igEventTracker_EnsureRegistered, Gap::Core::igSemaphore::arkRegister, 0 };

    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igMemoryPool::arkRegisterInternal,
        Gap::Core::igMemoryPool::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igMallocMemoryPool",
        sizeof(igMallocMemoryPool),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

int igMallocMemoryPool::_defaultPoolOptionFlags = 0xc;

int igMallocMemoryPool::_defaultMessageLevel = 1;

void igMallocMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_poolIndex", "_elementSize", "_maxSize", "_size", "_alignment", "_eventTracker", "_isActive", "_allocationLock", "_messageLevel", "_poolOptionFlags" };
    static igMetaField **enumStorage[] = { &k_poolIndex, &k_elementSize, &k_maxSize, &k_size, &k_alignment, &k_eventTracker, &k_isActive, &k_allocationLock, &k_messageLevel, &k_poolOptionFlags };
    static int offsets[] = { 120, 124, 128, 136, 144, 148, 112, 116, 152, 156 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 10);
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(-1);
    }
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->setDefault(0xFFFFFFFFFFFFFFFFULL);
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->setDefault(4);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_metaObject = (int)igEventTracker_GetOrCreateMetaObject();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 7);
        metaField->_metaObject = (int)Gap::Core::igSemaphore::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 8);
        metaField->setDefault((int)_defaultMessageLevel);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igMallocMemoryPool::getMessageLevelMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->setDefault((int)_defaultPoolOptionFlags);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
    *(void (**)())&_Meta->_writeProxy = (void (*)())Gap::Core::igMemoryPool::getClassMetaSafe;
}
}
}

