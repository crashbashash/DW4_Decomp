bool g_useOwnerAllocator;

namespace Gap {
namespace Core {
igMemoryPoolContext *igAlchemyMemoryPoolContext;

/* The object system is not there yet: the reference count is set here instead of by construct(). */
igMemoryPoolContext::igMemoryPoolContext()
    : _nextUserHandle(kIGMemoryPoolHandleUser0ID), _memoryPoolContextFlags(0), _memoryPoolContextInfo((igMemoryPoolContextInfo *)0)
{
    _refAndMemPool._both = 0;
    _refAndMemPool._either._refCount = 1;
    memset(_memoryPools, 0, sizeof(_memoryPools));
    setDefaults();
}

igMemoryPoolContext::~igMemoryPoolContext()
{
    _refAndMemPool._both = 0;
    memset(_memoryPools, 0, sizeof(_memoryPools));
    setDefaults();
}

/* A pool that is made on demand is made now; one this context lacks is the context's below it on the stack. */
igMemoryPool *igMemoryPoolContext::getMemoryPool(int handle)
{
    igMemoryPool *pool = 0;
    if (handle >= 0 && handle < kIGMemoryPoolHandleMaxID) {
        pool = _memoryPools[handle]._memoryPool;
        if (pool == 0) {
            if (_memoryPools[handle]._memoryPoolScopeOptions & kIGMemoryPoolContextScopeOnDemand) {
                initializeOnDemandPool(handle);
                return _memoryPools[handle]._memoryPool;
            }
            if (_memoryPoolContextStackIndex > 1) {
                int i;
                for (i = _memoryPoolContextStackIndex - 1; i >= 0; i--) {
                    if (_memoryPoolContextStack[i] == this) break;
                }
                int j = i - 1;
                if (j >= 0) {
                    igMemoryPoolContext *previous = _memoryPoolContextStack[j];
                    if (previous != this) pool = previous->getMemoryPool(handle);
                }
            }
        }
    }
    return pool;
}

igMemoryPool *igMemoryPoolContext::getMemoryPool(const char *name)
{
    if (name != 0 && *name != 0) {
        for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (strcmp(_memoryPools[i]._memoryPoolName, name) == 0) return getMemoryPool(i);
        }
    }
    return 0;
}

void igMemoryPoolContext::setMemoryPool(int handle, igMemoryPool *pool)
{
    if (handle >= 0 && handle < kIGMemoryPoolHandleMaxID) {
        igMemoryPool *previous = _memoryPools[handle]._memoryPool;
        if (previous == 0 || previous != pool) {
            if (previous != 0) destroyPool(handle);
            _memoryPools[handle]._memoryPool = pool;
            if (pool != 0) {
                pool->ref();
                if (handle >= _nextUserHandle) _nextUserHandle = handle + 1;
            }
        }
    }
}

const char *igMemoryPoolContext::getMemoryPoolName(int handle)
{
    if (handle >= 0 && handle < kIGMemoryPoolHandleMaxID) {
        return _memoryPools[handle]._memoryPoolName;
    }
    return "";
}

const char *igMemoryPoolContext::getMemoryPoolName(igMemoryPool *pool)
{
    int i;
    if (pool != 0) {
        for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (_memoryPools[i]._memoryPool == pool) return _memoryPools[i]._memoryPoolName;
        }
    }
    if (_memoryPoolContextStackIndex > 1) {
        for (i = _memoryPoolContextStackIndex - 1; i >= 0; i--) {
            if (_memoryPoolContextStack[i] == this) break;
        }
        int j = i - 1;
        if (j >= 0) {
            igMemoryPoolContext *previous = _memoryPoolContextStack[j];
            if (previous != this) return previous->getMemoryPoolName(pool);
        }
    }
    return "";
}

void igMemoryPoolContext::setMemoryPoolName(int handle, const char *name)
{
    if (handle >= 0 && handle < kIGMemoryPoolHandleMaxID) {
        MemoryPoolDescriptor *descriptor = &_memoryPools[handle];
        strncpy(descriptor->_memoryPoolName, name, sizeof(descriptor->_memoryPoolName) - 1);
        descriptor->_memoryPoolName[sizeof(descriptor->_memoryPoolName) - 1] = 0;
        igMemoryPoolInfo *info = descriptor->_memoryPoolInfo;
        if (info != 0) {
            info->setName(name);
        }
    }
}

int igMemoryPoolContext::getMemoryPoolHandle(const char *name)
{
    if (name != 0 && *name != 0) {
        for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (strcmp(_memoryPools[i]._memoryPoolName, name) == 0) return i;
        }
    }
    return -1;
}
}
}

/* The name of each handle, without its "kIGMemoryPoolHandle". */
extern "C" {
char *g_memoryContextNames[46] = {
    "Bootstrap", "Default", "Current", "NonTracked", "System", "MetaData", "String", "Fast", "List", "Temporary",
    "Vertex", "RenderList", "Texture", "Application", "World", "Actor", "Level", "Frame", "Physics", "AI", "DriverData",
    "Clut", "DMA", "Audio", "Video", "Handles", "Image", "ImageObject", "Attribute", "Node", "User0", "User1", "User2",
    "User3", "User4", "User5", "User6", "User7", "User8", "User9", "User10", "User11", "User12", "User13", "User14",
    "User15"
};
}

namespace Gap {
namespace Core {
/* A handle's name may be given as "kIGMemoryPoolHandleSystem", "kIGMemoryPoolSystem" or "System", and the pool's own
 * name does too. */
int igMemoryPoolContext::getMemoryPoolHandleFromHandleName(const char *name)
{
    if (name != 0 && *name != 0) {
        if (strncmp(name, "kIGMemoryPoolHandle", 19) == 0) {
            name += 19;
        } else if (strncmp(name, "kIGMemoryPool", 13) == 0) {
            name += 13;
        }
        for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (strcmp(_memoryPools[i]._memoryPoolName, name) == 0) return i;
        }
        for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (strcmp(g_memoryContextNames[i], name) == 0) return i;
        }
    }
    return -1;
}

int igMemoryPoolContext::getMemoryPoolHandle(igMemoryPool *pool)
{
    if (pool != 0) {
        for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (pool == _memoryPools[i]._memoryPool) return i;
        }
    }
    return -1;
}

/* Reads the infos from a section of the registry (the object system's own by default) and builds the pools. */
igResult igMemoryPoolContext::loadFromRegistry(igRegistry *registry, const char *sectionName)
{
    if (_memoryPoolContextInfo == 0) {
        _memoryPoolContextInfo = igMemoryPoolContextInfo::_instantiateRefFromPool(getMemoryPool());
    }
    if (registry == 0) {
        registry = ArkCore->getRegistry();
    }
    igResult result = _memoryPoolContextInfo->loadFromRegistry(registry, sectionName);
    if (result == g_resultSuccess) {
        result = writeMemoryPoolContextInfo(_memoryPoolContextInfo, true);
    }
    return result;
}

igResult igMemoryPoolContext::loadFromRegistry(igRegistry *registry, int sectionHandle)
{
    if (_memoryPoolContextInfo == 0) {
        _memoryPoolContextInfo = igMemoryPoolContextInfo::_instantiateRefFromPool(getMemoryPool());
    }
    if (registry == 0) {
        registry = ArkCore->getRegistry();
    }
    igResult result = _memoryPoolContextInfo->loadFromRegistry(registry, sectionHandle);
    if (result == g_resultSuccess) {
        result = writeMemoryPoolContextInfo(_memoryPoolContextInfo, true);
    }
    return result;
}

igResult igMemoryPoolContext::readMemoryPoolContextInfo(igMemoryPoolContextInfo *memoryPoolContextInfo)
{
    igResult result = g_resultSuccess;
    memoryPoolContextInfo->removeAllMemoryPoolInfos();
    for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        if (_memoryPools[i]._memoryPoolInfo != 0) {
            igMemoryPoolInfo *info = igMemoryPoolInfo::_instantiateFromPool(memoryPoolContextInfo->getMemoryPool());
            if (readMemoryPoolInfo(i, info) == g_resultFailure) {
                result = g_resultFailure;
                info->release();
            } else {
                memoryPoolContextInfo->adoptMemoryPoolInfo(info);
            }
        }
    }
    return result;
}

igResult igMemoryPoolContext::writeMemoryPoolContextInfo(igMemoryPoolContextInfo *memoryPoolContextInfo, bool initialize)
{
    int count = memoryPoolContextInfo->getMemoryPoolInfoCount();
    igResult result = g_resultSuccess;
    if (_memoryPoolContextInfo == 0) {
        _memoryPoolContextInfo = igMemoryPoolContextInfo::_instantiateRefFromPool(getMemoryPool());
    }
    for (int i = 0; i < count; i++) {
        igMemoryPoolInfo *info;
        if ((info = memoryPoolContextInfo->getMemoryPoolInfo(i)) != 0) {
            if (writeMemoryPoolInfo(getMemoryPoolHandleFromHandleName(info->getHandleName()), info, initialize) == g_resultFailure) {
                result = g_resultFailure;
            }
        }
    }
    return result;
}

/* Fills the info from the handle's own, whose size is first brought up to what the pool has come to use. */
igResult igMemoryPoolContext::readMemoryPoolInfo(int handle, igMemoryPoolInfo *memoryPoolInfo)
{
    char handleName[128];
    igResult result = g_resultSuccess;
    if (handle >= 0 && handle < kIGMemoryPoolHandleMaxID) {
        MemoryPoolDescriptor *descriptor = &_memoryPools[handle];
        memoryPoolInfo->setName(descriptor->_memoryPoolName);
        if (descriptor->_memoryPoolInfo != 0) {
            memoryPoolInfo->setAliasedTo(descriptor->_memoryPoolInfo->getAliasedTo());
            igMemoryPool *pool = _memoryPools[handle]._memoryPool;
            if (pool != 0) {
                if (pool->isOfType(igArenaMemoryPool::getClassMeta())) {
                    if (pool->getPreSize() != 0) {
                        if (((igArenaMemoryPool *)pool)->getTotalAllocatedSizeHighWithOverhead() > (unsigned long long)pool->getPreSize()) {
                            descriptor->_memoryPoolInfo->_size = (int)((igArenaMemoryPool *)pool)->getTotalAllocatedSizeHighWithOverhead();
                        }
                    } else if (pool->usesRawMemory()) {
                        descriptor->_memoryPoolInfo->_size = (int)pool->getPoolSize();
                    }
                } else if (pool->getPoolSize() != 0) {
                    descriptor->_memoryPoolInfo->_size = (int)pool->getPoolSize();
                }
            }
            memoryPoolInfo->_size = descriptor->_memoryPoolInfo->_size;
            memoryPoolInfo->_maxSize = descriptor->_memoryPoolInfo->_maxSize;
            memoryPoolInfo->_address = descriptor->_memoryPoolInfo->_address;
            memoryPoolInfo->setClass(descriptor->_memoryPoolInfo->getClass());
            memoryPoolInfo->setArenaType(descriptor->_memoryPoolInfo->getArenaType());
            memoryPoolInfo->setSource(descriptor->_memoryPoolInfo->getSource());
            memoryPoolInfo->setScope(descriptor->_memoryPoolInfo->getScope());
            memoryPoolInfo->setDebugOptions(descriptor->_memoryPoolInfo->getDebugOptions());
            memoryPoolInfo->setReleaseOptions(descriptor->_memoryPoolInfo->getReleaseOptions());
            memoryPoolInfo->setDebugChecking(descriptor->_memoryPoolInfo->getDebugChecking());
            memoryPoolInfo->setReleaseChecking(descriptor->_memoryPoolInfo->getReleaseChecking());
            memoryPoolInfo->setDebugMessages(descriptor->_memoryPoolInfo->getDebugMessages());
            memoryPoolInfo->setReleaseMessages(descriptor->_memoryPoolInfo->getReleaseMessages());
            memoryPoolInfo->_eventTrackerCapacity = descriptor->_memoryPoolInfo->_eventTrackerCapacity;
        }
        sprintf(handleName, "kIGMemoryPoolHandle%s", g_memoryContextNames[handle]);
        memoryPoolInfo->setHandleName(handleName);
    } else {
        result = g_resultFailure;
    }
    return result;
}
}
}

static inline const char *memoryPoolInfoName(igMemoryPoolInfo *info)
{
    return info->_name != 0 ? (const char *)info->_name : (const char *)emptyString;
}

namespace Gap {
namespace Core {
/* Takes the info over as the handle's, the next user handle's for -1, and makes the pool when asked to. */
igResult igMemoryPoolContext::writeMemoryPoolInfo(int handle, igMemoryPoolInfo *memoryPoolInfo, bool initialize)
{
    igResult result = g_resultSuccess;
    if (handle == -1) {
        handle = _nextUserHandle;
        if (handle < kIGMemoryPoolHandleMaxID) {
            memoryPoolInfo->setHandleName(g_memoryContextNames[handle]);
            _nextUserHandle++;
        }
    } else if (handle >= _nextUserHandle) {
        _nextUserHandle = handle + 1;
    }
    if (handle >= 0 && handle < kIGMemoryPoolHandleMaxID) {
        MemoryPoolDescriptor *descriptor = &_memoryPools[handle];
        strncpy(descriptor->_memoryPoolName, memoryPoolInfoName(memoryPoolInfo), sizeof(descriptor->_memoryPoolName) - 1);
        descriptor->_memoryPoolName[sizeof(descriptor->_memoryPoolName) - 1] = 0;
        descriptor->_memoryPoolInfo = _memoryPoolContextInfo->findMemoryPoolInfo(memoryPoolInfoName(memoryPoolInfo));
        if (descriptor->_memoryPoolInfo == 0) {
            descriptor->_memoryPoolInfo = _memoryPoolContextInfo->findMemoryPoolInfoByHandleName(memoryPoolInfo->_handleName);
        }
        if (descriptor->_memoryPoolInfo == 0) {
            descriptor->_memoryPoolInfo = igMemoryPoolInfo::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
            _memoryPoolContextInfo->adoptMemoryPoolInfo(descriptor->_memoryPoolInfo);
        }
        if (descriptor->_memoryPoolInfo != memoryPoolInfo) {
            descriptor->_memoryPoolInfo->setAliasedTo(memoryPoolInfo->getAliasedTo());
            descriptor->_memoryPoolInfo->_size = memoryPoolInfo->_size;
            descriptor->_memoryPoolInfo->_maxSize = memoryPoolInfo->_maxSize;
            descriptor->_memoryPoolInfo->_address = memoryPoolInfo->_address;
            descriptor->_memoryPoolInfo->setClass(memoryPoolInfo->getClass());
            descriptor->_memoryPoolInfo->setArenaType(memoryPoolInfo->getArenaType());
            descriptor->_memoryPoolInfo->setSource(memoryPoolInfo->getSource());
            descriptor->_memoryPoolInfo->setScope(memoryPoolInfo->getScope());
            descriptor->_memoryPoolInfo->setDebugOptions(memoryPoolInfo->getDebugOptions());
            descriptor->_memoryPoolInfo->setReleaseOptions(memoryPoolInfo->getReleaseOptions());
            descriptor->_memoryPoolInfo->setDebugChecking(memoryPoolInfo->getDebugChecking());
            descriptor->_memoryPoolInfo->setReleaseChecking(memoryPoolInfo->getReleaseChecking());
            descriptor->_memoryPoolInfo->setDebugMessages(memoryPoolInfo->getDebugMessages());
            descriptor->_memoryPoolInfo->setReleaseMessages(memoryPoolInfo->getReleaseMessages());
            descriptor->_memoryPoolInfo->_eventTrackerCapacity = memoryPoolInfo->_eventTrackerCapacity;
        }
        if (initialize && initializePool(handle, false) == g_resultFailure) {
            result = g_resultFailure;
        }
    } else {
        result = g_resultFailure;
    }
    return result;
}

void igMemoryPoolContext::setMemoryContextPoolFlags(int flags)
{
    _memoryPoolContextFlags = flags;
}

void igMemoryPoolContext::activate()
{
    MemoryPoolDescriptor *descriptor = _memoryPools;
    for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        if (descriptor->_memoryPool != 0 && !descriptor->_memoryPool->isActive()) {
            descriptor->_memoryPool->activate();
        }
        descriptor++;
    }
    setActive(true);
}

/* Only the pools nothing else holds. */
void igMemoryPoolContext::deactivate()
{
    MemoryPoolDescriptor *descriptor = _memoryPools;
    for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = descriptor->_memoryPool;
        if (pool != 0 && pool->getRefCount() == 1) {
            if (pool->getTotalAllocatedSize() != 0) {
                descriptor->_memoryPool->displayPoolStatistics(0);
            }
            descriptor->_memoryPool->deactivate();
        }
        descriptor++;
    }
    setActive(false);
}

void igMemoryPoolContext::reset()
{
    MemoryPoolDescriptor *descriptor = _memoryPools;
    for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = descriptor->_memoryPool;
        if (pool != 0) {
            if (pool->getRefCount() == 1) {
                pool->reset();
            }
        }
        descriptor++;
    }
}

void igMemoryPoolContext::clean()
{
    resetMemoryPoolInfos();
    globalEventTrackingReset();
    for (int i = kIGMemoryPoolHandleMaxID - 1; i >= 0; i--) {
        destroyPool(i);
    }
    memset(_memoryPools, 0, sizeof(_memoryPools));
    setDefaults();
}

void igMemoryPoolContext::userResetFields(bool resetPersistent)
{
    memset(_memoryPools, 0, sizeof(_memoryPools));
    setDefaults();
    igObject::userResetFields(resetPersistent);
}

void igMemoryPoolContext::userDeallocateFields()
{
    igObject::userDeallocateFields();
    for (int i = kIGMemoryPoolHandleMaxID - 1; i >= 0; i--) {
        destroyPool(i);
    }
    memset(_memoryPools, 0, sizeof(_memoryPools));
}
}
}

static inline igMemoryPool *newArenaPool()
{
    return new (0, igMemoryPool::getCurrentMemoryPool()) igArenaMemoryPool;
}

static inline igMemoryPool *newMallocPool()
{
    return new (0, igMemoryPool::getCurrentMemoryPool()) igMallocMemoryPool;
}

extern char *g_presetPoolClassName;

/* A pool of the class the program asked for, an arena by default. */
static inline void newBootstrapPool(igMemoryPool *&pool)
{
    if (g_presetPoolClassName != 0) {
        if (strcmp(g_presetPoolClassName, "igArenaMemoryPool") == 0) {
            pool = newArenaPool();
        } else if (strcmp(g_presetPoolClassName, "igMallocMemoryPool") == 0) {
            pool = newMallocPool();
        } else {
            pool = newArenaPool();
        }
    } else {
        pool = newArenaPool();
    }
}

namespace Gap {
namespace Core {
int igMemoryPoolContext::_bootstrapPoolPreSize;
int igMemoryPoolContext::_systemPoolPreSize;
int igMemoryPoolContext::_metaPoolPreSize;
int igMemoryPoolContext::_stringPoolPreSize;
igMemoryPoolContext *igMemoryPoolContext::_memoryPoolContextStack[kIGMemoryPoolContextMaxStackSize];
int igMemoryPoolContext::_memoryPoolContextStackIndex;

/* Every handle starts out with the bootstrap pool; the system, metadata and string pools are their own unless objects
 * follow their owner's pool. */
void igMemoryPoolContext::bootstrapMemoryPoolInitialization()
{
    igMemoryPool *pool;
    pushMemoryPoolContext(this);
    for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        switch (i) {
        case kIGMemoryPoolHandleBootstrapID:
            newBootstrapPool(pool);
            break;
        case kIGMemoryPoolHandleSystemID:
        case kIGMemoryPoolHandleMetaDataID:
        case kIGMemoryPoolHandleStringID:
            if (g_useOwnerAllocator) { pool = _memoryPools[kIGMemoryPoolHandleBootstrapID]._memoryPool; } else { newBootstrapPool(pool); }
            break;
        default:
            pool = _memoryPools[kIGMemoryPoolHandleBootstrapID]._memoryPool;
            break;
        }
        _memoryPools[i]._memoryPool = pool;
        if (g_useOwnerAllocator) {
            switch (i) {
            case kIGMemoryPoolHandleBootstrapID:
                pool->bootstrapInit();
                if (_bootstrapPoolPreSize != 0) { pool->setPreSize(_bootstrapPoolPreSize); }
                pool->activate();
                ArkCore->setInitialMemoryPool(pool);
                igMemoryPool::initBootstrap(pool);
                break;
            case kIGMemoryPoolHandleSystemID:
                ArkCore->setSystemMemoryPool(pool);
                break;
            }
        } else {
            switch (i) {
            case kIGMemoryPoolHandleBootstrapID:
                pool->bootstrapInit();
                if (_bootstrapPoolPreSize != 0) { pool->setPreSize(_bootstrapPoolPreSize); }
                pool->activate();
                ArkCore->setInitialMemoryPool(pool);
                igMemoryPool::initBootstrap(pool);
                break;
            case kIGMemoryPoolHandleSystemID:
                ArkCore->setSystemMemoryPool(pool);
                pool->bootstrapInit();
                if (_systemPoolPreSize != 0) { pool->setPreSize(_systemPoolPreSize); }
                igMemoryPool::addMemoryPool(pool);
                pool->activate();
                break;
            case kIGMemoryPoolHandleMetaDataID:
                pool->bootstrapInit();
                if (_metaPoolPreSize != 0) { pool->setPreSize(_metaPoolPreSize); }
                igMemoryPool::addMemoryPool(pool);
                pool->activate();
                break;
            case kIGMemoryPoolHandleStringID:
                pool->bootstrapInit();
                if (_stringPoolPreSize != 0) { pool->setPreSize(_stringPoolPreSize); }
                igMemoryPool::addMemoryPool(pool);
                pool->activate();
                break;
            }
        }
        pool->ref();
    }
}

void igMemoryPoolContext::bootstrapPostInitialization()
{
}

void igMemoryPoolContext::bootstrapMemoryPoolReset()
{
    while (_memoryPoolContextStackIndex > 1) {
        popMemoryPoolContext();
    }
    ArkCore->setSystemMemoryPool(0);
    if (!g_useOwnerAllocator) {
        for (int i = kIGMemoryPoolHandleStringID; i > 0; i--) {
            igMemoryPool *pool;
            MemoryPoolDescriptor *descriptor = &_memoryPools[i];
            pool = descriptor->_memoryPool;
            if (pool != 0) {
                igMemoryPool::removeMemoryPool(pool);
                pool->bootstrapReset();
                igMemoryPool::operator delete(pool);
                descriptor->_memoryPool = 0;
            }
        }
    }
    igMemoryPool *bootstrapPool = _memoryPools[kIGMemoryPoolHandleBootstrapID]._memoryPool;
    igMemoryPool::exitBootstrap(bootstrapPool);
    while (_memoryPoolContextStackIndex > 0) {
        popMemoryPoolContext();
    }
    ArkCore->setInitialMemoryPool(0);
    igMemoryPool::operator delete(bootstrapPool);
}

/* A pool is named after its handle until an info names it. */
void igMemoryPoolContext::setDefaults()
{
    for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        strncpy(_memoryPools[i]._memoryPoolName, g_memoryContextNames[i], sizeof(_memoryPools[i]._memoryPoolName) - 1);
        _memoryPools[i]._memoryPoolName[sizeof(_memoryPools[i]._memoryPoolName) - 1] = 0;
    }
}
}
}

extern "C" char *g_memoryPoolsSectionName;

namespace Gap {
namespace Core {
/* The registry is there: reads the pools' settings from it, makes the pools and starts the event tracking. */
igResult igMemoryPoolContext::globalMemoryPoolInitialize()
{
    bool useAliasMemoryPool;
    bool updateStatistics;
    bool inhibitCountMessage;
    int poolOptionFlags;
    int messageLevel;
    int checkLevel;
    int bootstrapPreSize;
    igMemoryPool *bootstrapPool;
    int i;
    igMemoryPool *pool;
    igRegistry *registry = ArkCore->getRegistry();
    bootstrapPool = ArkCore->getInitialMemoryPool();
    igMemoryPool *systemPool = ArkCore->getSystemMemoryPool();
    poolOptionFlags = igArenaMemoryPool::_defaultPoolOptionFlags;
    bootstrapPreSize = 0;
    int nonTrackedPreSize = 0;
    messageLevel = igArenaMemoryPool::_defaultMessageLevel;
    checkLevel = igArenaMemoryPool::_defaultHeapIntegrityCheckLevel;
    igResult result = g_resultSuccess;
    /* The defaults for all pools, and the arena pools there are already. */
    useAliasMemoryPool = isUseAliasMemoryPool();
    updateStatistics = igMemoryPool::_defaultUpdateStatistics;
    registry->getValue(igRegistry::SECTION_CORE, "bootstrapPoolPreSize", bootstrapPreSize, 0, 0);
    if (bootstrapPreSize > 0) { bootstrapPool->setPreSize(bootstrapPreSize); }
    registry->getValue(igRegistry::SECTION_CORE, "updatePoolStatistics", updateStatistics, updateStatistics, 0);
    igMemoryPool::_defaultUpdateStatistics = updateStatistics;
    registry->getValue(igRegistry::SECTION_CORE, "useAliasMemoryPoolRelease", useAliasMemoryPool, useAliasMemoryPool, 0);
    setUseAliasMemoryPool(useAliasMemoryPool);
    registry->getFlagsValue(igRegistry::SECTION_CORE, "arenaMemoryPoolOptionFlagsRelease", igArenaMemoryPool::getArenaMemoryPoolFlagsMetaEnum(), *(unsigned *)&poolOptionFlags, igArenaMemoryPool::_defaultPoolOptionFlags, 0);
    registry->getEnumValue(igRegistry::SECTION_CORE, "arenaMemoryPoolMessageLevelRelease", igArenaMemoryPool::getMessageLevelMetaEnum(), messageLevel, igArenaMemoryPool::_defaultMessageLevel, 0);
    registry->getEnumValue(igRegistry::SECTION_CORE, "arenaMemoryPoolHeapIntegrityCheckLevelRelease", igArenaMemoryPool::getHeapIntegrityCheckLevelMetaEnum(), checkLevel, igArenaMemoryPool::_defaultHeapIntegrityCheckLevel, 0);
    {
        bool inhibited = (poolOptionFlags & igArenaMemoryPool::kInhibitArenaCountMessage) != 0;
        inhibitCountMessage = inhibited;
        registry->getValue(igRegistry::SECTION_CORE, "inhibitArenaCountMessage", inhibitCountMessage, inhibited, 0);
    }
    if (inhibitCountMessage) { poolOptionFlags |= igArenaMemoryPool::kInhibitArenaCountMessage; }
    igArenaMemoryPool::_defaultPoolOptionFlags = poolOptionFlags;
    igArenaMemoryPool::_defaultMessageLevel = messageLevel;
    igArenaMemoryPool::_defaultHeapIntegrityCheckLevel = checkLevel;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        pool = _memoryPools[i]._memoryPool;
        if (pool != 0 && pool->isOfType(igArenaMemoryPool::getClassMeta())) {
            /* every flag but the one for sentinels, which cannot change once the pool holds blocks */
            igArenaMemoryPool *arena = (igArenaMemoryPool *)pool;
            arena->setPoolOptionFlags((poolOptionFlags & ~igArenaMemoryPool::kSentinels) | (arena->_poolOptionFlags & igArenaMemoryPool::kSentinels));
        }
    }
    registry->getValue(igRegistry::SECTION_CORE, "nonTrackedPoolPreSize", nonTrackedPreSize, 0, 0);
    igMemoryPoolContext *context = igAlchemyMemoryPoolContext;
    igMemoryPool *nonTrackedPool = _memoryPools[kIGMemoryPoolHandleNonTrackedID]._memoryPool;
    if (this == context && nonTrackedPool == bootstrapPool) {
        pool = igArenaMemoryPool::_instantiateFromPool(bootstrapPool);
        if (nonTrackedPreSize > 0) { pool->setPreSize(nonTrackedPreSize); }
        pool->activate();
        setMemoryPool(kIGMemoryPoolHandleNonTrackedID, pool);
        pool->release();
    }
    if (initializeMemoryPoolInfos(registry, g_memoryPoolsSectionName) == g_resultFailure) {
        result = g_resultFailure;
    }
    if (writeMemoryPoolContextInfo(_memoryPoolContextInfo, false) == g_resultFailure) {
        result = g_resultFailure;
    }
    if (initializeCustomPools() == g_resultFailure) {
        result = g_resultFailure;
    }
    /* The places that still borrow the bootstrap pool let go of it and get pools of their own. */
    if (!g_useOwnerAllocator) {
        for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (i != kIGMemoryPoolHandleBootstrapID) {
                MemoryPoolDescriptor *descriptor = &_memoryPools[i];
                pool = descriptor->_memoryPool;
                if (pool == bootstrapPool) {
                    pool->release();
                    descriptor->_memoryPool = 0;
                }
            }
        }
        for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (i == kIGMemoryPoolHandleCurrentID) {
                setMemoryPool(i, _memoryPools[kIGMemoryPoolHandleDefaultID]._memoryPool);
            } else {
                if (initializePool(i, false) == g_resultFailure) { result = g_resultFailure; }
            }
        }
    } else {
        setMemoryPool(kIGMemoryPoolHandleCurrentID, _memoryPools[kIGMemoryPoolHandleDefaultID]._memoryPool);
    }
    globalEventTrackingInitialize();
    pool = getMemoryPool(kIGMemoryPoolHandleDriverDataID);
    if (pool != bootstrapPool && pool != systemPool) { ArkCore->setDriverMemoryPool(pool); }
    pool = getMemoryPool(kIGMemoryPoolHandleFastID);
    if (pool != bootstrapPool && pool != systemPool) { ArkCore->setScratchPadMemoryPool(pool); }
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        pool = _memoryPools[i]._memoryPool;
        if (pool != 0 && !pool->isActive()) { pool->activate(); }
    }
    if (igArenaMemoryPool::_defaultPoolOptionFlags & igArenaMemoryPool::kAutoLock) {
        bootstrapPool->setAutoLockAllocationState(1);
        if (systemPool != bootstrapPool) { systemPool->setAutoLockAllocationState(1); }
    }
    if (result == g_resultSuccess) { setActive(true); }
    return result;
}

/* Destroys the pools except the four the object system goes on using. */
void igMemoryPoolContext::globalMemoryPoolReset()
{
    int i;
    resetMemoryPoolInfos();
    if (this == igAlchemyMemoryPoolContext) {
        igMemoryPool::setMemoryDictionary(0);
    }
    globalEventTrackingReset();
    if (ArkCore->getShowMemoryStatisticsOnExit()) {
        displayPoolStatistics(0);
    }
    for (i = kIGMemoryPoolHandleMaxID - 1; i >= 0; i--) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        switch (i) {
        case kIGMemoryPoolHandleBootstrapID:
        case kIGMemoryPoolHandleSystemID:
        case kIGMemoryPoolHandleMetaDataID:
        case kIGMemoryPoolHandleStringID:
            break;
        default:
            if (pool != 0) {
                destroyPool(i);
            }
        }
    }
    /* never entered: the index is not set again */
    while (i >= 0) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            pool->getMeta()->_instanceCount--;
        }
        i--;
    }
}
}
}

namespace Gap {
namespace Core {
/* The EE's fast memory, which the Fast pool lies in. */
#define SCRATCHPAD_ADDRESS 0x70000000
#define SCRATCHPAD_SIZE 0x4000

/* A pool whose info names no scope is made when it is first asked for. */
static inline void onDemandByDefault(igMemoryPoolInfo *info) {
    if (info->_scope == 0 || *info->_scope == 0) { info->setScope("OnDemand"); }
}

/* Makes the info of every handle but the user ones as it is without a registry, then reads the section over them. Without
 * a registry: the bootstrap pool has no event tracker; default and system pool take their pre-sizes from the core settings;
 * the fast pool lies in the scratchpad and the driver data get a pool of their own when a size is set for them. Current,
 * meta data and string stay as they are. Every other place shares the default pool, on demand. */
igResult igMemoryPoolContext::initializeMemoryPoolInfos(igRegistry *registry, const char *registrySectionName)
{
    int defaultSize;
    char options[256];
    int i;
    igMemoryPoolInfo *info;
    MemoryPoolDescriptor *descriptor;
    igRegistry *configRegistry = ArkCore->getRegistry();
    descriptor = _memoryPools;
    if (_memoryPoolContextInfo != 0) {
        _memoryPoolContextInfo->removeAllMemoryPoolInfos();
        _memoryPoolContextInfo = 0;
    }
    _memoryPoolContextInfo = igMemoryPoolContextInfo::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
    i = 0;
    do {
        info = igMemoryPoolInfo::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleBootstrap));
        info->setName(getMemoryPoolName(i));
        info->setHandleName(g_memoryContextNames[i]);
        switch (i) {
        case kIGMemoryPoolHandleBootstrapID:
            if (info->_releaseOptions != 0 && *info->_releaseOptions != 0) {
                strncpy(options, info->_releaseOptions, sizeof(options) - 1);
                options[sizeof(options) - 1] = 0;
            } else {
                options[0] = 0;
            }
            if (strstr(options, "InhibitEventTracker") == 0 && strstr(options, "UseEventTracker") == 0) {
                if (options[0] != 0) {
                    /* A bug of the original: it overwrites the options that were there instead of adding to them. */
                    __memcpy(options, (void *)" | InhibitEventTracker", sizeof(" | InhibitEventTracker"));
                } else {
                    strncpy(options, "InhibitEventTracker", sizeof(options) - 1);
                }
                info->setReleaseOptions(options);
            }
            break;
        case kIGMemoryPoolHandleDefaultID:
            if (this == igAlchemyMemoryPoolContext) {
                defaultSize = 0;
                registry->getValue(igRegistry::SECTION_CORE, "defaultPoolPreSize", defaultSize, 0, 0);
                if (defaultSize > 0) {
                    info->_size = defaultSize;
                    if (g_presetPoolClassName != 0) { info->setClass(g_presetPoolClassName); }
                }
            }
            break;
        case kIGMemoryPoolHandleCurrentID:
            break;
        case kIGMemoryPoolHandleSystemID:
            if (this == igAlchemyMemoryPoolContext) {
                int systemSize = 0;
                registry->getValue(igRegistry::SECTION_CORE, "systemPoolPreSize", systemSize, 0, 0);
                if (systemSize > 0) {
                    info->_size = systemSize;
                    if (g_presetPoolClassName != 0) { info->setClass(g_presetPoolClassName); }
                }
            }
            break;
        case kIGMemoryPoolHandleMetaDataID:
        case kIGMemoryPoolHandleStringID:
            break;
        case kIGMemoryPoolHandleFastID:
            int scratchSize;
            configRegistry->getValue(igRegistry::SECTION_CORE, "scratchPoolSize", scratchSize, 0, 0);
            configRegistry->getValue(igRegistry::SECTION_CORE, "scratchPadPoolSize", scratchSize, scratchSize, 0);
            if (scratchSize != 0) {
                if (scratchSize > SCRATCHPAD_SIZE) { scratchSize = SCRATCHPAD_SIZE; }
                info->_address = SCRATCHPAD_ADDRESS;
                info->_size = SCRATCHPAD_SIZE;
                info->setArenaType("Fixed");
                info->setSource("HighSpeed");
                info->_size = scratchSize;
            } else {
                info->setAliasedTo(g_memoryContextNames[kIGMemoryPoolHandleDefaultID]);
            }
            onDemandByDefault(info);
            break;
        case kIGMemoryPoolHandleDriverDataID:
            if (this == igAlchemyMemoryPoolContext) {
                int driverSize = 0;
                registry->getValue(igRegistry::SECTION_CORE, "driverPoolSize", driverSize, 0, 0);
                if (driverSize != 0) {
                    info = _memoryPools[kIGMemoryPoolHandleDriverDataID]._memoryPoolInfo;
                    info->_size = driverSize;
                } else {
                    info->setAliasedTo(g_memoryContextNames[kIGMemoryPoolHandleDefaultID]);
                }
            } else {
                info->setAliasedTo(g_memoryContextNames[kIGMemoryPoolHandleDefaultID]);
            }
            onDemandByDefault(info);
            break;
        default:
            onDemandByDefault(info);
            info->setAliasedTo(g_memoryContextNames[kIGMemoryPoolHandleDefaultID]);
            break;
        }
        _memoryPoolContextInfo->adoptMemoryPoolInfo(info);
        i++;
        descriptor->_memoryPoolInfo = info;
        descriptor++;
    } while (i < kIGMemoryPoolHandleUser0ID);
    if (registry != 0 && registrySectionName != 0 && *registrySectionName != 0) {
        _memoryPoolContextInfo->loadFromRegistry(registry, registrySectionName);
    }
    return g_resultSuccess;
}

void igMemoryPoolContext::resetMemoryPoolInfos()
{
    MemoryPoolDescriptor *descriptor = _memoryPools;
    /* A bug of the original: one descriptor only; the kit clears them all */
    for (int i = 0; i < 1; i++) {
        descriptor->_memoryPoolInfo = 0;
    }
    if (_memoryPoolContextInfo != 0) {
        _memoryPoolContextInfo->removeAllMemoryPoolInfos();
        _memoryPoolContextInfo = 0;
    }
}

igResult igMemoryPoolContext::initializeCustomPools()
{
    return g_resultSuccess;
}

/* Makes the pool of `handle` as its info says and activates it. A pool whose scope makes it at a transition or on demand
 * waits for that, unless `force` is set. In this order:
 *   - the scope's words become flags;
 *   - a pool that is there already only gets its size;
 *   - an info with an alias shares the other place's pool, which is made first when it is missing;
 *   - else a pool of the info's class is made, and a "Fixed" one gets its memory from the info's source.
 * The results of setting sizes and memory are kept in variables that nothing reads. */
igResult igMemoryPoolContext::initializePool(int handle, bool force)
{
    igResult presized, givenBySystem, givenScratchpad, givenByPool, configured;
    igMemoryPool *pool;
    igMetaObject *meta;
    MemoryPoolDescriptor *descriptor;
    igMemoryPoolInfo *info;
    int alignedSize;
    igMemoryPool *sourcePool;
    descriptor = &_memoryPools[handle];
    meta = igArenaMemoryPool::getClassMeta();
    igMemoryPool *bootstrapPool = _memoryPools[kIGMemoryPoolHandleBootstrapID]._memoryPool;
    igMemoryPool *defaultPool = _memoryPools[kIGMemoryPoolHandleDefaultID]._memoryPool;
    igMemoryPool *nonTrackedPool = _memoryPools[kIGMemoryPoolHandleNonTrackedID]._memoryPool;
    info = descriptor->_memoryPoolInfo;
    bool owned = true;
    pool = descriptor->_memoryPool;
    if (bootstrapPool == 0) bootstrapPool = igGetMemoryPool(kIGMemoryPoolHandleBootstrap);
    if (defaultPool == 0) {
        defaultPool = igGetMemoryPool(kIGMemoryPoolHandleDefault);
        if (defaultPool == 0) defaultPool = bootstrapPool;
    }
    if (nonTrackedPool == 0) igGetMemoryPool(kIGMemoryPoolHandleNonTracked);
    if (handle == kIGMemoryPoolHandleCurrentID) {
        descriptor->_memoryPool = defaultPool;
        defaultPool->ref();
    }
    if (info == 0) {
        if (handle >= kIGMemoryPoolHandleUser0ID) return g_resultSuccess;
        return g_resultFailure;
    }
    /* The scope. */
    if (info->_scope != 0) {
        descriptor->_memoryPoolScopeOptions = kIGMemoryPoolContextScopeLongTerm;
        if (strstr(info->_scope, "LongTerm") == 0) {
            if (strstr(info->_scope, "Level") != 0) descriptor->_memoryPoolScopeOptions |= kIGMemoryPoolContextScopeLevel;
            else if (strstr(info->_scope, "Frame") != 0) descriptor->_memoryPoolScopeOptions |= kIGMemoryPoolContextScopeFrame;
        }
        if (strstr(info->_scope, "Create") != 0) descriptor->_memoryPoolScopeOptions |= kIGMemoryPoolContextScopeCreate;
        if (strstr(info->_scope, "Reset") != 0) descriptor->_memoryPoolScopeOptions |= kIGMemoryPoolContextScopeReset;
        if (strstr(info->_scope, "OnDemand") != 0) descriptor->_memoryPoolScopeOptions |= kIGMemoryPoolContextScopeOnDemand;
        if (!force) {
            int scopeOptions = descriptor->_memoryPoolScopeOptions;
            if ((scopeOptions & ~kIGMemoryPoolContextScopeMask) != 0 && (scopeOptions & (kIGMemoryPoolContextScopeCreate | kIGMemoryPoolContextScopeOnDemand)) != 0) {
                return g_resultSuccess;
            }
        }
    }
    if (pool != 0) {
        int size = info->_size;
        if (size != 0 && (info->_arenaType == 0 || strcmp(info->_arenaType, "Dynamic") == 0)) {
            igResult sized = pool->setPreSize(size);
        }
    } else {
        /* Another place's pool. */
        const char *aliasedTo = info->_aliasedTo;
        if (aliasedTo != 0 && *aliasedTo != 0) {
            int aliasHandle = getMemoryPoolHandle(aliasedTo);
            pool = 0;
            if (aliasHandle != -1) {
                pool = _memoryPools[aliasHandle]._memoryPool;
                if (pool == 0) {
                    if (initializePool(aliasHandle, force) != g_resultSuccess) return g_resultFailure;
                    pool = _memoryPools[aliasHandle]._memoryPool;
                }
            }
            if (pool != 0) {
                if (isUseAliasMemoryPool()) {
                    if (info->_scope != 0) {
                        if ((strstr(info->_scope, "OnDemand") != 0 || strstr(info->_scope, "ONDEMAND") != 0 || strstr(info->_scope, "ondemand") != 0) && !force) {
                            return g_resultSuccess;
                        }
                    }
                    /* Making the alias pool needs metadata, so the metadata's own place borrows the bootstrap pool meanwhile. */
                    if (handle == kIGMemoryPoolHandleMetaDataID) {
                        if (igGetMemoryPool(kIGMemoryPoolHandleMetaData) == 0) _memoryPools[kIGMemoryPoolHandleMetaDataID]._memoryPool = bootstrapPool;
                    }
                    {
                        igMemoryPool *aliasedPool = pool;
                        pool = igAliasMemoryPool::_instantiateFromPool(bootstrapPool);
                        ((igAliasMemoryPool *)pool)->setAliasedMemoryPool(aliasedPool);
                    }
                    if (handle == kIGMemoryPoolHandleMetaDataID && _memoryPools[kIGMemoryPoolHandleMetaDataID]._memoryPool == bootstrapPool) _memoryPools[kIGMemoryPoolHandleMetaDataID]._memoryPool = 0;
                } else {
                    owned = false;
                }
                setMemoryPool(handle, pool);
                if (owned) {
                    pool->release();
                }
                if (!pool->isActive()) pool->activate();
                return g_resultSuccess;
            }
        }
        /* A pool of its own: its class, its size, and for a fixed one its memory. */
        {
            const char *className = info->_class;
            if (className != 0 && *className != 0) {
                igMetaObject *classMeta = igMetaObject::findType(className);
                meta = classMeta;
                if (classMeta == 0) meta = igArenaMemoryPool::getClassMeta();
            }
        }
        {
            pool = (igMemoryPool *)meta->createInstance(bootstrapPool);
            igMemoryPool *newPool = pool;
            int size = info->_size;
            int roundedSize = size + (igSystemMemoryManager->getPageSize() - 1);
            alignedSize = roundedSize & ~(igSystemMemoryManager->getPageSize() - 1);
            if (size != 0) {
                const char *arenaType = info->_arenaType;
                if (arenaType == 0 || strcmp(arenaType, "Dynamic") == 0) {
                    presized = newPool->setPreSize(size);
                } else if (strcmp(info->_arenaType, "Fixed") == 0) {
                    const char *source = info->_source;
                    /* The two shared blocks are entered by jumps, as in retail: one condition for the four system sources moves
                     * three of the tests before the block, and a second copy of a block stays in the code. */
                    if (source == 0 || *source == 0) { sourcePool = defaultPool; goto fromPool; }
                    if (strcmp(source, "SystemMemory") == 0) {
fromSystem:
                        void *memory = igSystemMemoryManager->systemAllocate(0, alignedSize);
                        givenBySystem = newPool->setRawMemoryForPool(memory, alignedSize, 0);
                        descriptor->_memoryPoolFlags |= kOwnsSystemMemory;
                    } else if (strcmp(source, "Low") == 0 || strcmp(source, "High") == 0 || strcmp(source, "Virtual") == 0) {
                        goto fromSystem;
                    } else if (strcmp(source, "HighSpeed") == 0) {
                        int given = info->_address;
                        int address;
                        if (given != 0) address = given;
                        else address = SCRATCHPAD_ADDRESS;
                        givenScratchpad = newPool->setRawMemoryForPool((void *)address, (long long)size, 0);
                    } else if (strcmp(source, "Raw") != 0 && strcmp(source, "Custom") != 0) {
                        sourcePool = getMemoryPool(source);
                        if (sourcePool == 0) sourcePool = defaultPool;
fromPool:
                        if (!sourcePool->isActive()) sourcePool->activate();
                        givenByPool = newPool->setRawMemoryForPool(sourcePool->malloc(size), (long long)size, 1);
                        sourcePool->ref();
                        descriptor->_memoryPoolFlags |= kOwnsAlchemyMemory;
                    }
                }
            }
            configured = newPool->configureFromInfo(info);
            setMemoryPool(handle, newPool);
            newPool->release();
        }
    }
    if (!pool->isActive()) pool->activate();
    return g_resultSuccess;
}

/* How many events a pool's own tracker has room for: what the pool's info says, or else `fallback`. */
static inline int trackerSizeFor(igMemoryPoolInfo *info, int fallback) {
    int size = fallback;
    int own = info->_eventTrackerCapacity;
    if (own != 0) { size = own; }
    return size;
}

/* Makes the pool and gives it the event tracker globalEventTrackingInitialize would have. */
igResult igMemoryPoolContext::initializeOnDemandPool(int handle)
{
    const char *options;
    igMemoryPool *pool;
    igEventTracker *ownTracker;
    igMemoryPoolInfo **ownSlot;
    int result;
    result = initializePool(handle, true).v;
    pool = _memoryPools[handle]._memoryPool;
    if (isEnableEventTracking()) {
        options = 0;
        igMemoryPoolInfo **slot = &_memoryPools[handle]._memoryPoolInfo;
        igMemoryPoolInfo *info = *slot;
        if (info != 0) options = info->_releaseOptions;
        if (options == 0 || strstr(options, "InhibitEventTracker") == 0) {
            igEventTracker *tracker;
            if ((isSeparateEventTrackers() && handle != kIGMemoryPoolHandleDefaultID) || (options != 0 && strstr(options, "UseEventTracker") != 0)) {
                tracker = igEventTracker::_instantiateFromPool(getMemoryPool(kIGMemoryPoolHandleNonTrackedID));
                tracker->setCapacity(trackerSizeFor(*slot, ArkCore->getEventTrackerInitialCapacity()));
                tracker->activate();
                pool->setEventTracker(tracker);
                tracker->release();
            } else {
                igEventTracker *tracker = getMemoryPool(kIGMemoryPoolHandleDefaultID)->getEventTracker();
                if (tracker != 0) pool->setEventTracker(tracker);
            }
        }
    } else {
        options = 0;
        ownSlot = &_memoryPools[handle]._memoryPoolInfo;
        igMemoryPoolInfo *info = *ownSlot;
        if (info != 0) options = info->_releaseOptions;
        if (options != 0 && strstr(options, "UseEventTracker") != 0) {
            ownTracker = igEventTracker::_instantiateFromPool(getMemoryPool(kIGMemoryPoolHandleNonTrackedID));
            ownTracker->setCapacity(trackerSizeFor(*ownSlot, ArkCore->getEventTrackerInitialCapacity()));
            ownTracker->activate();
            pool->setEventTracker(ownTracker);
            ownTracker->release();
        }
    }
    return result;
}

/* Lets go of the pool. When nothing else holds it, it is shut down first and the block it served from goes back. */
void igMemoryPoolContext::destroyPool(int handle)
{
    igResult detached, released, freed;
    if (handle >= 0 && handle < kIGMemoryPoolHandleMaxID) {
        MemoryPoolDescriptor *descriptor = &_memoryPools[handle];
        igMemoryPool *pool = descriptor->_memoryPool;
        if (pool != 0) {
            descriptor->_memoryPool = 0;
            if (pool->getRefCount() == 1) {
                if (pool->getTotalAllocatedSize() != 0) {
                    pool->displayPoolStatistics(0);
                }
                pool->deactivate();
                int flags = descriptor->_memoryPoolFlags;
                if (flags & kOwnsAlchemyMemory) {
                    descriptor->_memoryPoolFlags = flags & ~kOwnsAlchemyMemory;
                    void *memory = pool->getRawMemoryForPool();
                    if (memory != 0) {
                        detached = pool->setRawMemoryForPool(0, 0, 0);
                        igMemoryPool *sourcePool = igMemoryPool::getContainingMemoryPool(memory);
                        if (sourcePool != 0) {
                            sourcePool->release();
                            igMemory::igFree((Gap::igMemoryRef)memory);
                        }
                    }
                } else if (flags & kOwnsSystemMemory) {
                    descriptor->_memoryPoolFlags = flags & ~kOwnsSystemMemory;
                    void *memory = pool->getRawMemoryForPool();
                    if (memory != 0) {
                        int size = pool->getPoolSize();
                        released = pool->setRawMemoryForPool(0, 0, 0);
                        freed = igSystemMemoryManager->systemDeallocate(memory, size);
                    }
                }
            }
            pool->release();
            if (handle == _nextUserHandle + 1) _nextUserHandle = handle;
        }
    }
}

/* Reads the event trackers' settings and gives each pool a tracker: the global one, its own, or none. */
void igMemoryPoolContext::globalEventTrackingInitialize()
{
    igRegistry *registry = ArkCore->getRegistry();
    igMemoryPool *bootstrapPool = ArkCore->getInitialMemoryPool();
    igMemoryPool *systemPool = ArkCore->getSystemMemoryPool();
    igMemoryPool *trackerPool = igMemoryPool::getNonTrackedMemoryPool();
    bool globalTrackerByDefault = isEnableEventTracking();
    bool useGlobalEventTracker = globalTrackerByDefault;
    bool useSeparateEventTrackers = isSeparateEventTrackers();
    bool showLeaksOnExit;
    bool saveEventTrackerOnExit;
    bool showMemoryStatisticsOnExit;
    bool showObjectStatisticsOnExit;
    igStringRef memoryEventFormat;
    igStringRef markerEventFormat;
    igStringRef notificationEventFormat;
    igStringRef eventTrackerFileName;
    igStringRef symbolsFileName;
    int initialCapacity;
    int scopeFlags;
    int eventTypeFilter;
    int markerTypeFilter;
    int notificationTypeFilter;
    int notificationCodeFilter;
    igStringRef systemPoolEventTrackerFileName;
    registry->getValue(igRegistry::SECTION_CORE, "useGlobalEventTracker", useGlobalEventTracker, globalTrackerByDefault, 0);
    setEnableEventTracking(useGlobalEventTracker);
    ArkCore->setUseGlobalEventTracker(useGlobalEventTracker);
    registry->getValue(igRegistry::SECTION_CORE, "useSeparateEventTrackers", useSeparateEventTrackers, useSeparateEventTrackers, 0);
    setSeparateEventTrackers(useSeparateEventTrackers);
    registry->getValue(igRegistry::SECTION_CORE, "showLeaksOnExit", showLeaksOnExit, 0, 0);
    ArkCore->setShowLeaksOnExit(showLeaksOnExit);
    registry->getValue(igRegistry::SECTION_CORE, "showMemoryStatisticsOnExit", showMemoryStatisticsOnExit, 0, 0);
    ArkCore->setShowMemoryStatisticsOnExit(showMemoryStatisticsOnExit);
    registry->getValue(igRegistry::SECTION_CORE, "showObjectStatisticsOnExit", showObjectStatisticsOnExit, 0, 0);
    ArkCore->setShowObjectStatisticsOnExit(showObjectStatisticsOnExit);
    registry->getValue(igRegistry::SECTION_CORE, "eventTrackerInitialCapacity", initialCapacity, 0x80000, 0);
    ArkCore->setEventTrackerInitialCapacity(initialCapacity);
    registry->getValue(igRegistry::SECTION_CORE, "eventTrackerEventTypeFilter", eventTypeFilter, -1, 0);
    ArkCore->setEventTrackerEventTypeFilter(eventTypeFilter);
    registry->getValue(igRegistry::SECTION_CORE, "eventTrackerMarkerTypeFilter", markerTypeFilter, -1, 0);
    ArkCore->setEventTrackerMarkerTypeFilter(markerTypeFilter);
    registry->getValue(igRegistry::SECTION_CORE, "eventTrackerMaxCallStackDepth", igEventTracker::kMaxCallStackDepth, igEventTracker::kMaxCallStackDepth, 0);
    registry->getValue(igRegistry::SECTION_CORE, "eventTrackerNotificationTypeFilter", notificationTypeFilter, -1, 0);
    ArkCore->setEventTrackerNotificationTypeFilter(notificationTypeFilter);
    registry->getValue(igRegistry::SECTION_CORE, "eventTrackerNotificationCodeFilter", notificationCodeFilter, -1, 0);
    ArkCore->setEventTrackerNotificationCodeFilter(notificationCodeFilter);
    registry->getValue(igRegistry::SECTION_CORE, "memoryEventFormat", memoryEventFormat, "", 0);
    ArkCore->setMemoryEventFormat(memoryEventFormat.p);
    registry->getValue(igRegistry::SECTION_CORE, "markerEventFormat", markerEventFormat, "", 0);
    ArkCore->setMarkerEventFormat(markerEventFormat.p);
    registry->getValue(igRegistry::SECTION_CORE, "notificationEventFormat", notificationEventFormat, "", 0);
    ArkCore->setNotificationEventFormat(notificationEventFormat.p);
    registry->getValue(igRegistry::SECTION_CORE, "eventTrackerScopeFlags", scopeFlags, -1, 0);
    igMemoryPool::setEventTrackerScopeFlags(scopeFlags);
    registry->getValue(igRegistry::SECTION_CORE, "saveEventTrackerOnExit", saveEventTrackerOnExit, 0, 0);
    ArkCore->setSaveEventTrackerOnExit(saveEventTrackerOnExit);
    registry->getValue(igRegistry::SECTION_CORE, "eventTrackerFileName", eventTrackerFileName, "", 0);
    ArkCore->setEventTrackerFileName(eventTrackerFileName.p);
    registry->getValue(igRegistry::SECTION_CORE, "systemPoolEventTrackerFileName", systemPoolEventTrackerFileName, "", 0);
    ArkCore->setSystemPoolEventTrackerFileName(systemPoolEventTrackerFileName.p);
    registry->getValue(igRegistry::SECTION_CORE, "symbolsFileName", symbolsFileName, "", 0);
    ArkCore->setSymbolsFileName(symbolsFileName.p);
    /* The program's symbols, for the call stacks of the events. */
    if (symbolsFileName.p != 0 && *symbolsFileName.p != 0) {
        igElfFile *file = igElfFile::_instantiateFromPool(trackerPool);
        igSymbolTable *symbolTable = igSymbolTable::_instantiateFromPool(trackerPool);
        if (file != 0) {
            if (file->open(symbolsFileName.p) == g_resultSuccess) {
                if (file->loadSymbolTable(symbolTable, true) == g_resultFailure) {
                    symbolTable->release();
                    symbolTable = 0;
                }
                bool showSectionHeaders = 0;
                registry->getValue(igRegistry::SECTION_CORE, "showSectionHeaders", showSectionHeaders, 0, 0);
                if (showSectionHeaders) { file->dumpSectionHeaders(); }
                bool showSymbols = 0;
                registry->getValue(igRegistry::SECTION_CORE, "showSymbols", showSymbols, 0, 0);
                if (showSymbols) { file->dumpSymbols(); }
                file->close();
            }
            file->release();
        }
        ArkCore->setSymbolTable(symbolTable);
    }
    /* With a global tracker all pools use it but those that inhibit it or have one of their own; without it only the pools
     * that ask for one of their own get one. The pool of the trackers' own memory never has one. */
    if (useGlobalEventTracker) {
        igEventTracker *tracker = igEventTracker::_instantiateFromPool(trackerPool);
        tracker->setCapacity(initialCapacity);
        tracker->activate();
        tracker->setDetachAllocations(true);
        if (*systemPoolEventTrackerFileName.p != 0) {
            if (systemPool != bootstrapPool) {
                igEventTracker *own = igEventTracker::_instantiateFromPool(trackerPool);
                own->setCapacity(0x6000); /* 24,576 events, whatever the settings say */
                own->activate();
                systemPool->setEventTracker(own);
                own->release();
            }
        }
        for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (i != kIGMemoryPoolHandleNonTrackedID) {
                igMemoryPool *pool = _memoryPools[i]._memoryPool;
                char *options = 0;
                if (_memoryPools[i]._memoryPoolInfo != 0) { options = _memoryPools[i]._memoryPoolInfo->_releaseOptions.p; }
                if (pool != 0 && pool->getEventTracker() == 0 && (options == 0 || strstr(options, "InhibitEventTracker") == 0)) {
                    if ((useSeparateEventTrackers && i != kIGMemoryPoolHandleDefaultID) || (options != 0 && strstr(options, "UseEventTracker") != 0)) {
                        igEventTracker *own = igEventTracker::_instantiateFromPool(trackerPool);
                        own->setCapacity(trackerSizeFor(_memoryPools[i]._memoryPoolInfo, initialCapacity));
                        own->activate();
                        pool->setEventTracker(own);
                        own->release();
                    } else {
                        pool->setEventTracker(tracker);
                    }
                }
            }
        }
        tracker->setDetachAllocations(false);
        if (tracker->getRefCount() > 1) {
            ArkCore->setEventTracker(tracker);
        } else {
            tracker->release();
        }
    } else {
        for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
            if (i != kIGMemoryPoolHandleNonTrackedID) {
                igMemoryPool *pool = _memoryPools[i]._memoryPool;
                char *options = 0;
                if (_memoryPools[i]._memoryPoolInfo != 0) { options = _memoryPools[i]._memoryPoolInfo->_releaseOptions.p; }
                if (pool != 0 && pool->getEventTracker() == 0 && options != 0 && strstr(options, "UseEventTracker") != 0) {
                    igEventTracker *own = igEventTracker::_instantiateFromPool(trackerPool);
                    own->setCapacity(trackerSizeFor(_memoryPools[i]._memoryPoolInfo, initialCapacity));
                    own->activate();
                    pool->setEventTracker(own);
                    own->release();
                }
            }
        }
    }
}
}
}

static int compareClassNames(const void *a, const void *b)
{
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

namespace Gap {
namespace Core {
/* Prints the statistics and leaks asked for, then takes the trackers from the pools. */
void igMemoryPoolContext::globalEventTrackingReset()
{
    unsigned int allocationCount;
    unsigned int deallocationCount;
    unsigned int allocationSum;
    unsigned int deallocationSum;
    unsigned int totalEventCount;
    unsigned int leakCount;
    unsigned int allocationSizeSum;
    unsigned int deallocationSizeSum;
    unsigned int outstandingSizeSum;
    unsigned int outstandingSizeAtHighest;
    unsigned int largestAllocationSize;
    unsigned int outstandingSizeAtSecondFrame;
    char label[140];
    unsigned int counts[igEventTracker::kEventTypeLast];
    char typeName[80];
    igEventTracker *globalTracker = ArkCore->getEventTracker();
    if (globalTracker != 0) {
        if (ArkCore->getShowObjectStatisticsOnExit()) {
            igStringTable *classNames;
            int k;
            int next;
            classNames = globalTracker->getClassNames();
            if (classNames != 0) {
                int count = classNames->getCount();
                int size = count * 4;
                next = 0;
                const char **sorted = (const char **)igSystemMalloc(size);
                memset(sorted, 0, size);
                IG_PRINTF(("    Class                                      allocCnt   freeCnt  allocSum   freeSum\n"));
                for (k = 0; k < count; k++) {
                    if (next == -1) { break; }
                    sorted[k] = classNames->get(next);
                    next = classNames->next(next);
                }
                qsort(sorted, count, 4, compareClassNames);
                for (next = 0; next < count; next++) {
                    const char *className = sorted[next];
                    globalTracker->getObjectStatistics(0, -1, className, allocationCount, deallocationCount, allocationSum, deallocationSum);
                    sprintf(label, "%s,", className);
                    IG_PRINTF(("    %-42s %8d, %8d, %8d, %8d\n", label, allocationCount, deallocationCount, allocationSum, deallocationSum));
                }
            }
        }
        if (ArkCore->getShowMemoryStatisticsOnExit()) {
            totalEventCount = 0;
            leakCount = 0;
            allocationSizeSum = 0;
            deallocationSizeSum = 0;
            outstandingSizeSum = 0;
            outstandingSizeAtHighest = 0;
            largestAllocationSize = 0;
            outstandingSizeAtSecondFrame = 0;
            unsigned int outstandingSizeAtLastFrame = 0;
            globalTracker->getEventStatistics(0, -1, totalEventCount, counts, leakCount, allocationSizeSum, deallocationSizeSum,
                                              outstandingSizeSum, outstandingSizeAtHighest, largestAllocationSize,
                                              outstandingSizeAtSecondFrame, igEventTracker::kSceneStart, 1,
                                              outstandingSizeAtLastFrame, igEventTracker::kSceneEnd, -1);
            for (igEventTracker::EventType type = igEventTracker::kEventTypeAny; type < igEventTracker::kEventTypeLast; type = (igEventTracker::EventType)(type + 1)) {
                unsigned int *count = &counts[type];
                if (*count != 0) {
                    sprintf(typeName, "%s", globalTracker->getEventTypeName(type));
                    IG_PRINTF(("        %-21s %8d\n", typeName, *count));
                }
            }
            IG_PRINTF(("    Total events:             %8d\n    Leak count:               %8d\n    Total allocation sum:     %8d\n    Total deallocation sum:   %8d\n    Total outstanding:        %8d\n    Second frame outstanding: %8d\n    Last frame outstanding:   %8d\n    Highest outstanding:      %8d\n    Largest allocation:       %8d\n", totalEventCount, leakCount,
                            allocationSizeSum, deallocationSizeSum, outstandingSizeSum, outstandingSizeAtSecondFrame,
                            outstandingSizeAtLastFrame, outstandingSizeAtHighest, largestAllocationSize));
        }
    }
    for (int i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            int j;
            int seen;
            igEventTracker *tracker = pool->getEventTracker();
            seen = 0;
            if (tracker != 0) {
                for (j = 0; j < i; j++) {
                    igMemoryPool *earlier = _memoryPools[j]._memoryPool;
                    if (earlier != 0 && earlier->getEventTracker() == tracker) { seen = 1; break; }
                }
                if (tracker != 0 && seen == 0) {
                    if (ArkCore->getShowLeaksOnExit() && tracker->getOutstandingAllocationCount() > 0) {
                        tracker->printOutstandingAllocations();
                    }
                    tracker->deactivate();
                }
            }
        }
    }
    {
        igEventTracker *tracker = ArkCore->getEventTracker();
        if (tracker != 0) {
            tracker->release();
            ArkCore->setEventTracker(0);
        }
    }
    for (int k = 0; k < kIGMemoryPoolHandleMaxID; k++) {
        igMemoryPool *pool = _memoryPools[k]._memoryPool;
        if (pool != 0 && pool->getEventTracker() != 0) { pool->setEventTracker(0); }
    }
}

/* Writes each tracker to a file: the first of the bootstrap and default pools' to the one the registry names, the
 * system pool's to its own, any other to one named after the pool. */
void igMemoryPoolContext::globalEventTrackingOutput()
{
    char fileName[256];
    int i, j, seen;
    igEventTracker *tracker;
    bool isMainWritten = false;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            tracker = pool->getEventTracker();
            seen = 0;
            if (tracker != 0) {
                for (j = 0; j < i; j++) {
                    pool = _memoryPools[j]._memoryPool;
                    if (pool != 0 && pool->getEventTracker() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (seen == 0 && tracker != 0) {
                    fileName[255] = 0;
                    if (!isMainWritten && (i == kIGMemoryPoolHandleBootstrapID || i == kIGMemoryPoolHandleDefaultID)) {
                        strncpy(fileName, ArkCore->getEventTrackerFileName(), 255);
                        isMainWritten = true;
                    } else if (i == kIGMemoryPoolHandleSystemID) {
                        strncpy(fileName, ArkCore->getSystemPoolEventTrackerFileName(), 255);
                    } else {
                        fileName[0] = 0;
                    }
                    if (fileName[0] == 0) {
                        sprintf(fileName, "%s.igm", getMemoryPoolName(i));
                    }
                    if (tracker->getCount() != 0) {
                        igResult written = tracker->writeToFile(fileName);
                    }
                }
            }
        }
    }
}

/* A scope is entered or left: makes its pools, or resets and destroys them. */
igResult igMemoryPoolContext::handleStateTransition(unsigned int scopeCode, bool isExit)
{
    int i;
    MemoryPoolDescriptor *descriptor = _memoryPools;
    igResult result = g_resultSuccess;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        unsigned int scopeOptions = descriptor->_memoryPoolScopeOptions;
        if ((scopeOptions & ~kIGMemoryPoolContextScopeOnDemand) != 0 && (scopeOptions & ~kIGMemoryPoolContextScopeMask) == scopeCode) {
            if (isExit) {
                if (descriptor->_memoryPool != 0) {
                    if (scopeOptions & kIGMemoryPoolContextScopeReset) {
                        descriptor->_memoryPool->reset();
                    }
                    if (descriptor->_memoryPoolScopeOptions & kIGMemoryPoolContextScopeCreate) {
                        destroyPool(i);
                    }
                }
            } else if (scopeOptions & kIGMemoryPoolContextScopeCreate) {
                if (initializePool(i, true) == g_resultFailure) {
                    result = g_resultFailure;
                }
            }
        }
        descriptor++;
    }
    return result;
}

/* The calls below reach each tracker once, though several pools may share it. */
void igMemoryPoolContext::setEventTag(const char *tag)
{
    int i, j, seen;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            igEventTracker *tracker = pool->getEventTracker();
            seen = 0;
            if (tracker != 0) {
                for (j = 0; j < i; j++) {
                    igMemoryPool *earlier = _memoryPools[j]._memoryPool;
                    if (earlier != 0 && earlier->getEventTracker() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (seen == 0 && tracker != 0) {
                    tracker->setEventTag(tag);
                }
            }
        }
    }
}

void igMemoryPoolContext::pushEventTag(const char *tag, const char **stack, int count)
{
    int i, j, seen;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            igEventTracker *tracker = pool->getEventTracker();
            seen = 0;
            if (tracker != 0) {
                for (j = 0; j < i; j++) {
                    igMemoryPool *earlier = _memoryPools[j]._memoryPool;
                    if (earlier != 0 && earlier->getEventTracker() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (seen == 0 && tracker != 0) {
                    if (count <= 0) { return; }
                    *stack = tracker->getEventTag();
                    count--;
                    stack++;
                    tracker->setEventTag(tag);
                }
            }
        }
    }
}

void igMemoryPoolContext::popEventTag(const char **stack, int count)
{
    int i, j, seen;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            igEventTracker *tracker = pool->getEventTracker();
            seen = 0;
            if (tracker != 0) {
                for (j = 0; j < i; j++) {
                    igMemoryPool *earlier = _memoryPools[j]._memoryPool;
                    if (earlier != 0 && earlier->getEventTracker() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (seen == 0 && tracker != 0) {
                    if (count <= 0) { return; }
                    tracker->setEventTag(*stack);
                    stack++;
                    count--;
                }
            }
        }
    }
}

void igMemoryPoolContext::setEventClassName(const char *className)
{
    int i, j, seen;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            igEventTracker *tracker = pool->getEventTracker();
            seen = 0;
            if (tracker != 0) {
                for (j = 0; j < i; j++) {
                    igMemoryPool *earlier = _memoryPools[j]._memoryPool;
                    if (earlier != 0 && earlier->getEventTracker() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (seen == 0 && tracker != 0) {
                    tracker->setEventClassName(className);
                }
            }
        }
    }
}

void igMemoryPoolContext::pushEventClassName(const char *className, const char **stack, int count)
{
    int i, j, seen;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            igEventTracker *tracker = pool->getEventTracker();
            seen = 0;
            if (tracker != 0) {
                for (j = 0; j < i; j++) {
                    igMemoryPool *earlier = _memoryPools[j]._memoryPool;
                    if (earlier != 0 && earlier->getEventTracker() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (seen == 0 && tracker != 0) {
                    if (count <= 0) { return; }
                    *stack = tracker->getEventClassName();
                    count--;
                    stack++;
                    tracker->setEventClassName(className);
                }
            }
        }
    }
}

void igMemoryPoolContext::popEventClassName(const char **stack, int count)
{
    int i, j, seen;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            igEventTracker *tracker = pool->getEventTracker();
            seen = 0;
            if (tracker != 0) {
                for (j = 0; j < i; j++) {
                    igMemoryPool *earlier = _memoryPools[j]._memoryPool;
                    if (earlier != 0 && earlier->getEventTracker() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (seen == 0 && tracker != 0) {
                    if (count <= 0) { return; }
                    tracker->setEventClassName(*stack);
                    stack++;
                    count--;
                }
            }
        }
    }
}

void igMemoryPoolContext::appendMarker(igEventTracker::MarkerType markerType, int markerIndex, const char *markerLabel)
{
    int i, j, seen;
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        igMemoryPool *pool = _memoryPools[i]._memoryPool;
        if (pool != 0) {
            igEventTracker *tracker = pool->getEventTracker();
            seen = 0;
            if (tracker != 0) {
                for (j = 0; j < i; j++) {
                    igMemoryPool *earlier = _memoryPools[j]._memoryPool;
                    if (earlier != 0 && earlier->getEventTracker() == tracker) {
                        seen = 1;
                        break;
                    }
                }
                if (seen == 0 && tracker != 0 && tracker->isEventTypeFilterFlag(igEventTracker::kMarker) &&
                    tracker->isMarkerTypeFilterFlag(markerType)) {
                    igEventData eventData(markerType, markerIndex, markerLabel);
                    tracker->recordEvent(&eventData, -1);
                }
            }
        }
    }
}

void igMemoryPoolContext::displayPoolStatistics(const char *label, igMemoryPool *pool)
{
    int i, count, first;
    count = 0;
    first = -1;
    if (label == 0) {
        label = "Pool statistics";
    }
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        if (pool == _memoryPools[i]._memoryPool) {
            igMetaObject *meta = pool->getMeta();
            IG_PRINTF(("%s (%s - %s):\n", label, getMemoryPoolName(i), meta->getName()));
            count++;
            if (count == 1) {
                first = i;
            }
        }
    }
    if (count == 0) {
        IG_PRINTF(("%s:\n", label));
    }
    pool->displayPoolStatistics(0);
    if (first != -1) {
        IG_PRINTF(("    Handle                                %s (%d)\n", g_memoryContextNames[first], first));
    }
}

void igMemoryPoolContext::displayPoolStatistics(const char *label)
{
    igMemoryPool *pool;
    int j, i, seen;
    if (label == 0) {
        label = "Memory pool statistics:\n";
    }
    IG_PRINTF((label, label));
    for (i = 0; i < kIGMemoryPoolHandleMaxID; i++) {
        pool = _memoryPools[i]._memoryPool;
        seen = 0;
        if (pool != 0) {
            for (j = 0; j < i; j++) {
                if (_memoryPools[j]._memoryPool == pool) {
                    seen = 1;
                    break;
                }
            }
            if (seen == 0) {
                displayPoolStatistics(0, pool);
            }
        }
    }
    IG_PRINTF(("\n"));
    igMemoryPool::displayGlobalPoolStatistics("Combined pool statistics");
    igSystemMemoryManager->dumpStatistics();
}

/* The top of the stack, or the program's context while nothing is on it. */
igMemoryPoolContext *igMemoryPoolContext::getCurrentMemoryPoolContext()
{
    if (_memoryPoolContextStackIndex > 0 && _memoryPoolContextStackIndex < kIGMemoryPoolContextMaxStackSize) {
        return _memoryPoolContextStack[_memoryPoolContextStackIndex - 1];
    }
    if (_memoryPoolContextStackIndex == 0 && igAlchemyMemoryPoolContext != 0) {
        return igAlchemyMemoryPoolContext;
    }
    return 0;
}

igResult igMemoryPoolContext::pushMemoryPoolContext(igMemoryPoolContext *context)
{
    if (context != 0 && _memoryPoolContextStackIndex >= 0 && _memoryPoolContextStackIndex < kIGMemoryPoolContextMaxStackSize) {
        _memoryPoolContextStack[_memoryPoolContextStackIndex] = context;
        _memoryPoolContextStackIndex++;
        context->ref();
        return g_resultSuccess;
    }
    return g_resultFailure;
}

igMemoryPoolContext *igMemoryPoolContext::popMemoryPoolContext()
{
    if (_memoryPoolContextStackIndex > 0 && _memoryPoolContextStackIndex <= kIGMemoryPoolContextMaxStackSize) {
        igMemoryPoolContext *context = _memoryPoolContextStack[--_memoryPoolContextStackIndex];
        if (context != 0) {
            context->release();
        }
        return context;
    }
    return 0;
}

/* The context is there before the object system and after it. */
void *igMemoryPoolContext::operator new(size_t size)
{
    if (ArkCore->_isBootstrapped) {
        return igObject::operator new(size, 0);
    }
    return ::malloc(size);
}

void igMemoryPoolContext::operator delete(void *ptr)
{
    if (ArkCore->_isBootstrapped) {
        igObject::operator delete(ptr);
        return;
    }
    ::free(ptr);
}

void igDisplayMemoryPoolStatistics(const char *label, igMemoryPool *memoryPool)
{
    if (memoryPool != 0) {
        igAlchemyMemoryPoolContext->displayPoolStatistics(label, memoryPool);
        return;
    }
    igAlchemyMemoryPoolContext->displayPoolStatistics(label);
}

igMemoryPoolContext *igGetCurrentMemoryPoolContext()
{
    return igMemoryPoolContext::getCurrentMemoryPoolContext();
}

igMemoryPool *igGetMemoryPool(int handle)
{
    return igGetCurrentMemoryPoolContext()->getMemoryPool(handle);
}

igMemoryPool *igGetMemoryPool(const char *name)
{
    return igGetCurrentMemoryPoolContext()->getMemoryPool(name);
}

const char *igGetMemoryPoolName(int handle)
{
    return igGetCurrentMemoryPoolContext()->getMemoryPoolName(handle);
}

const char *igGetMemoryPoolName(igMemoryPool *pool)
{
    return igGetCurrentMemoryPoolContext()->getMemoryPoolName(pool);
}

int igGetMemoryPoolHandle(const char *name)
{
    return igGetCurrentMemoryPoolContext()->getMemoryPoolHandle(name);
}
}
}

igMemoryPool *Memory_GetCurrentAllocator(void)
{
    igMemoryPool *pool = igGetMemoryPool(kIGMemoryPoolHandleCurrentID);
    if (pool == 0) {
        pool = igGetMemoryPool(kIGMemoryPoolHandleBootstrapID);
    }
    return pool;
}
