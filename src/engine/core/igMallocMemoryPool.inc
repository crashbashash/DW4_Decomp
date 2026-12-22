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
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0, igMemoryPool::getCurrentMemoryPool()) igMallocMemoryPool(*this);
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igMallocMemoryPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igMallocMemoryPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEventTracker::arkRegister, igSemaphore::arkRegister, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMemoryPool::arkRegisterInternal,
        igMemoryPool::getClassMeta,
        getClassMetaSafe,
        "igMallocMemoryPool",
        sizeof(igMallocMemoryPool),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

int igMallocMemoryPool::_defaultPoolOptionFlags = 0xc;

int igMallocMemoryPool::_defaultMessageLevel = 1;

void igMallocMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_poolIndex", "_elementSize", "_maxSize", "_size", "_alignment", "_eventTracker", "_isActive", "_allocationLock", "_messageLevel", "_poolOptionFlags" };
    static igMetaField **enumStorage[] = { &k_poolIndex, &k_elementSize, &k_maxSize, &k_size, &k_alignment, &k_eventTracker, &k_isActive, &k_allocationLock, &k_messageLevel, &k_poolOptionFlags };
    static int offsets[] = { 120, 124, 128, 136, 144, 148, 112, 116, 152, 156 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 10);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0xFFFFFFFFFFFFFFFFULL);
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(4);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igEventTracker::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault((int)_defaultMessageLevel);
        metaField->_getMetaEnumFunction = igMallocMemoryPool::getMessageLevelMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault((int)_defaultPoolOptionFlags);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igMemoryPool::getClassMetaSafe;
}
}
}

