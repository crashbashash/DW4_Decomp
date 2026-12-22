namespace Gap {
namespace Core {

igMetaObject *igAliasMemoryPool::_Meta;
igMetaField *igAliasMemoryPool::k_poolIndex;
igMetaField *igAliasMemoryPool::k_allocedBytes;
igMetaField *igAliasMemoryPool::k_nAllocs;
igMetaField *igAliasMemoryPool::k_nFrees;
igMetaField *igAliasMemoryPool::k_maxSize;
igMetaField *igAliasMemoryPool::k_eventTracker;
igMetaField *igAliasMemoryPool::k_allocedBytesHigh;
igMetaField *igAliasMemoryPool::k_netAllocsHigh;
igMetaField *igAliasMemoryPool::k_isActive;
igMetaField *igAliasMemoryPool::k_isReassignable;
igMetaField *igAliasMemoryPool::k_allocationLock;
igMetaField *igAliasMemoryPool::k_elementSize;
igMetaField *igAliasMemoryPool::k_alignment;
igMetaField *igAliasMemoryPool::k_aliasedMemoryPool;
igMetaEnum *igPageMemoryPool::MessageLevel_Meta;

igAliasMemoryPool *igAliasMemoryPool::_instantiateFromPool(igMemoryPool *pool)
{
    igAliasMemoryPool *object;

    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        object = (igAliasMemoryPool *)_Meta->createInstance(pool);
    } else {
        object = new (0, pool) igAliasMemoryPool(true);
        object->initDefaults();
        object->userConstruct(0);
    }
    return object;
}

igObject *igAliasMemoryPool::cloneViaMetadata(int copyMode)
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::cloneViaMetadata(copyMode);
    }
    return new (0, igMemoryPool::getCurrentMemoryPool()) igAliasMemoryPool(*this);
}

igMetaObject *igAliasMemoryPool::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAliasMemoryPool::retrieveVTablePointer()
{
    igAliasMemoryPool temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAliasMemoryPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAliasMemoryPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEventTracker::arkRegister, igSemaphore::arkRegister, igMemoryPool::arkRegister, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMemoryPool::arkRegisterInternal,
        igMemoryPool::getClassMeta,
        getClassMetaSafe,
        "igAliasMemoryPool",
        sizeof(igAliasMemoryPool),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igAliasMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedShortMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_poolIndex", "_allocedBytes", "_nAllocs", "_nFrees", "_maxSize", "_eventTracker", "_allocedBytesHigh", "_netAllocsHigh", "_isActive", "_isReassignable", "_allocationLock", "_elementSize", "_alignment", "_aliasedMemoryPool" };
    static igMetaField **enumStorage[] = { &k_poolIndex, &k_allocedBytes, &k_nAllocs, &k_nFrees, &k_maxSize, &k_eventTracker, &k_allocedBytesHigh, &k_netAllocsHigh, &k_isActive, &k_isReassignable, &k_allocationLock, &k_elementSize, &k_alignment, &k_aliasedMemoryPool };
    static int offsets[] = { 120, 128, 136, 140, 144, 152, 160, 168, 112, 113, 116, 172, 176, 180 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 14);
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(-1);
    }
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(0xFFFFFFFFFFFFFFFFULL);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igEventTracker::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->setDefault(8);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_construct = 0;
        metaField->_destruct = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igMemoryPool::getClassMetaSafe;
}
}
}

static const char *g_igPageMemoryPool_messageLevelNames[] = {
    "kNoMessages", "kErrorMessages", "kWarningMessages", "kNotifications",
};
static int g_igPageMemoryPool_messageLevelValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Core {

igMetaEnum *igPageMemoryPool::getMessageLevelMetaEnum() {
    if (MessageLevel_Meta == 0) {
        MessageLevel_Meta = igMetaEnum::createMetaEnum("MessageLevel", g_igPageMemoryPool_messageLevelNames, g_igPageMemoryPool_messageLevelValues, 4);
    }
    return MessageLevel_Meta;
}
}
}

