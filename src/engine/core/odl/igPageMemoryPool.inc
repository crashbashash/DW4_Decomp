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

igObject *igPageMemoryPool::createCopy(CopyMethod copyMethod) const
{
    if (ArkCore->_isBootstrapped != 0) {
        arkRegister();
        return igObject::createCopy(copyMethod);
    }
    return new (0, igMemoryPool::getCurrentMemoryPool()) igPageMemoryPool(*this);
}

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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPageMemoryPool::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPageMemoryPool::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igEventTracker::arkRegister, igSemaphore::arkRegister, 0 };

    return igArkRegister(
        false,
        &_Meta,
        igMemoryPool::arkRegisterInternal,
        igMemoryPool::getClassMeta,
        getClassMetaSafe,
        "igPageMemoryPool",
        sizeof(igPageMemoryPool),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

int igPageMemoryPool::_defaultPoolOptionFlags = 6;

int igPageMemoryPool::_defaultMessageLevel = 1;

void igPageMemoryPool::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igUnsignedLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_maxSize", "_eventTracker", "_isActive", "_allocationLock", "_poolIndex", "_messageLevel", "_poolOptionFlags" };
    static igMetaField **enumStorage[] = { &k_maxSize, &k_eventTracker, &k_isActive, &k_allocationLock, &k_poolIndex, &k_messageLevel, &k_poolOptionFlags };
    static int offsets[] = { 120, 128, 112, 116, 132, 136, 140 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igUnsignedLongMetaField *metaField = (igUnsignedLongMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0xFFFFFFFFFFFFFFFFULL);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igEventTracker::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1);
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault((int)_defaultMessageLevel);
        metaField->_getMetaEnumFunction = igPageMemoryPool::getMessageLevelMetaEnum;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault((int)_defaultPoolOptionFlags);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_writeProxy = igMemoryPool::getClassMetaSafe;
}
}
}
