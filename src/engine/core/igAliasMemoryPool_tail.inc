namespace Gap {
namespace Core {

igMemoryPool *igAliasMemoryPool::getAliasedMemoryPool()
{
    return _aliasedMemoryPool;
}

/* Allocations made through this pool from now on come from `pool`, which is asked whether it can hand its blocks
 * over to this one. */
void igAliasMemoryPool::setAliasedMemoryPool(igMemoryPool *pool)
{
    _aliasedMemoryPool = pool;
    if (pool != 0) {
        _isReassignable = pool->isReassignable(this);
    } else {
        _isReassignable = false;
    }
}

void igAliasMemoryPool::activate()
{
    _allocedBytes = 0;
    _allocedBytesHigh = 0;
    _nAllocs = 0;
    _nFrees = 0;
    _netAllocsHigh = 0;
    _isActive = 1;
}

void igAliasMemoryPool::reset()
{
    _allocedBytes = 0;
    _allocedBytesHigh = 0;
    _nAllocs = 0;
    _nFrees = 0;
    _netAllocsHigh = 0;
}

void igAliasMemoryPool::deactivate()
{
    reset();
    _isActive = 0;
}

bool igAliasMemoryPool::isActive() const
{
    return _isActive;
}

void *igAliasMemoryPool::getRawMemoryForPool() const
{
    return 0;
}

igResult igAliasMemoryPool::setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory)
{
    return g_resultFailure;
}

bool igAliasMemoryPool::usesAlchemyRawMemory()
{
    return 0;
}

bool igAliasMemoryPool::usesRawMemory() const
{
    return 0;
}

igResult igAliasMemoryPool::setAutoLockAllocationState(bool autoLock)
{
    if (autoLock == false) {
        igSmartPointer<igSemaphore> held = _allocationLock;
        _allocationLock = 0;
        if (held != 0) {
            held->obtainResource(true);
            held->deactivate();
        }
    } else if (autoLock == true) {
        if (_allocationLock != 0) {
            return g_resultSuccess;
        }
        igSmartPointer<igSemaphore> created = igSemaphore::_instantiateRefFromPool(getMemoryPool());
        created->activate();
        _allocationLock = created;
    }
    return g_resultSuccess;
}

igResult igAliasMemoryPool::setPoolSize(long long bytes)
{
    return g_resultFailure;
}

long long igAliasMemoryPool::getPoolSize() const
{
    return 0;
}

igResult igAliasMemoryPool::setMaxSize(long long bytes)
{
    _maxSize = bytes;
    return g_resultSuccess;
}

long long igAliasMemoryPool::getMaxSize() const
{
    return _maxSize;
}

igResult igAliasMemoryPool::setAlignment(unsigned short bytes)
{
    _alignment = bytes;
    return g_resultSuccess;
}

unsigned short igAliasMemoryPool::getAlignment() const
{
    return _alignment;
}

igResult igAliasMemoryPool::setElementSize(unsigned int bytes)
{
    _elementSize = bytes;
    return g_resultSuccess;
}

unsigned int igAliasMemoryPool::getElementSize() const
{
    return _elementSize;
}

igResult igAliasMemoryPool::configureFromInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    igResult result = igMemoryPool::configureFromInfo(memoryPoolInfo);
    return result;
}

long long igAliasMemoryPool::getLargestAvailableAllocationSize() const
{
    return _maxSize - _allocedBytes;
}

long long igAliasMemoryPool::getTotalAllocatedSize() const
{
    return _allocedBytes;
}

long long igAliasMemoryPool::getTotalAllocatedSizeWithOverhead() const
{
    return _allocedBytes;
}

long long igAliasMemoryPool::getTotalAllocatedSizeHigh() const
{
    return _allocedBytesHigh;
}

long long igAliasMemoryPool::getTotalAllocatedSizeHighWithOverhead() const
{
    return _allocedBytesHigh;
}

long long igAliasMemoryPool::getTotalFreeSize() const
{
    return _maxSize - _allocedBytes;
}

void *igAliasMemoryPool::allocElement()
{
    return malloc(_elementSize);
}

void igAliasMemoryPool::lock()
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->obtainResource(true);
    }
}

void igAliasMemoryPool::unlock()
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->releaseResource();
    }
}

void *igAliasMemoryPool::unlockAndReturn(void *mem)
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->releaseResource();
    }
    return mem;
}

void *igAliasMemoryPool::malloc(unsigned int size)
{
    return memoryOperation(0, size, _alignment);
}

void *igAliasMemoryPool::mallocAligned(unsigned int size, unsigned short alignment)
{
    return memoryOperation(0, size, alignment);
}

void *igAliasMemoryPool::calloc(int elementCount, int elementSize)
{
    int size = elementCount * elementSize;
    void *mem = memoryOperation(0, size, _alignment);
    if (mem != 0) {
        if (size != 0) {
            memset(mem, 0, size);
        }
    }
    return mem;
}

void *igAliasMemoryPool::callocAligned(int elementCount, int elementSize, unsigned short alignment)
{
    int size = elementCount * elementSize;
    void *mem = memoryOperation(0, size, alignment);
    if (mem != 0) {
        if (size != 0) {
            memset(mem, 0, size);
        }
    }
    return mem;
}

void *igAliasMemoryPool::realloc(void *ptr, unsigned int newSize)
{
    return memoryOperation(ptr, newSize, _alignment);
}

void *igAliasMemoryPool::reallocAligned(void *ptr, unsigned int newSize, unsigned short newAlignment)
{
    return memoryOperation(ptr, newSize, newAlignment);
}

void *igAliasMemoryPool::selfContiguousMalloc(unsigned int size)
{
    if (_aliasedMemoryPool != 0) {
        long long before = _aliasedMemoryPool->getTotalAllocatedSizeWithOverhead();
        void *mem = _aliasedMemoryPool->selfContiguousMalloc(size);
        long long added = _aliasedMemoryPool->getTotalAllocatedSizeWithOverhead() - before;
        if (_updateStatistics) {
            updateUserStatistics(size, (int)added, true);
        }
        return mem;
    }
    return 0;
}

igResult igAliasMemoryPool::gangAlloc(int n, unsigned int *size, void **array)
{
    if (_aliasedMemoryPool != 0) {
        return _aliasedMemoryPool->gangAlloc(n, size, array);
    }
    return g_resultFailure;
}

igResult igAliasMemoryPool::gangAllocAligned(int n, unsigned int *size, void **array, unsigned short *alignment)
{
    if (_aliasedMemoryPool != 0) {
        return _aliasedMemoryPool->gangAllocAligned(n, size, array, alignment);
    }
    return g_resultFailure;
}

void igAliasMemoryPool::gangFree(unsigned int n, void **array)
{
    if (_aliasedMemoryPool != 0) {
        _aliasedMemoryPool->gangFree(n, array);
    }
}

void igAliasMemoryPool::free(void *mem)
{
    memoryOperation(mem, -1, _alignment);
}
}
}

namespace Gap {
namespace Core {

/* Whether `mem` was allocated through this pool: a block that carries its pool's index is asked for it, any other
 * is looked up in the memory directory. */
bool igAliasMemoryPool::contains(const void *mem) const
{
    if (_isReassignable) {
        if (_poolIndex == _aliasedMemoryPool->getMemoryBlockMemoryPoolIndex(mem)) {
            return true;
        }
    } else {
        igMemoryPool *pool;
        if (findMemoryDirectoryEntry((void *)mem, pool) == g_resultSuccess) {
            return pool == this;
        }
    }
    return false;
}

unsigned int igAliasMemoryPool::getMemorySize(const void *mem) const
{
    return _aliasedMemoryPool->getMemorySize((void *)mem);
}

void igAliasMemoryPool::displayPoolStatistics(const char *label)
{
    int netCountHigh;
    long long netCount;
    int freeCount;
    int allocCount;
    const char *poolName;
    long long allocated;
    long long allocatedWithOverhead;
    long long allocatedHigh;
    __int128 allocatedWithOverheadHigh;
    __int128 maxSize;
    if ((char *)label != 0 && *(char *)label != 0) {
        IG_PRINTF(("%s:\n"));
    }
    igAliasMemoryPool *pool = this;
    freeCount = pool->_nFrees;
    allocCount = pool->_nAllocs;
    netCountHigh = pool->_netAllocsHigh;
    netCount = allocCount - freeCount;
    if (getAliasedMemoryPool() != 0) {
        poolName = igGetMemoryPoolName(getAliasedMemoryPool());
    } else {
        poolName ="(null)";
    }
    allocated = (int)getTotalAllocatedSize();
    allocatedWithOverhead = (int)getTotalAllocatedSizeWithOverhead();
    allocatedHigh = (int)getTotalAllocatedSizeHigh();
    allocatedWithOverheadHigh = (int)getTotalAllocatedSizeHighWithOverhead();
    maxSize = (int)getMaxSize();
    IG_PRINTF(("    Aliased memory pool:                  %s\n    Total allocation:                     %u\n    Total allocation with overhead:       %u\n    Total allocation high:                %u\n    Total allocation with overhead high:  %u\n    Allocation count:                     %u\n    Free count:                           %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\n    Max size limit:                       %u\n    Pool index:                           %d\n", poolName, allocated, allocatedWithOverhead, allocatedHigh, allocatedWithOverheadHigh, (long long)allocCount, (long long)freeCount, (long long)(int)netCount, (long long)netCountHigh, (long long)maxSize, getMemoryPoolIndex()));
}

igEventTracker *igAliasMemoryPool::getEventTracker()
{
    return _eventTracker;
}

void igAliasMemoryPool::setEventTracker(igEventTracker *eventTracker)
{
    _eventTracker = eventTracker;
}

void igAliasMemoryPool::dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename)
{
    const char *g;
    lock();
    g = "The method dump() has no meaning for an igAliasMemoryPool\n";
    if (filename != 0) {
        igSmartPointer<igFile> r(igFile::_instantiateRefFromPool(getMemoryPool()));
        if (r.p->fopen(filename, "w") == 0) {
            unlock();
            return;
        }
        r.p->fprintf(g);
        r.p->fclose();
    } else {
        printf(g);
    }
    unlock();
}

int igAliasMemoryPool::getMemoryPoolIndex()
{
    return _poolIndex;
}

void igAliasMemoryPool::setMemoryPoolIndex(int index)
{
    _poolIndex = index;
}

/* The pool's malloc / realloc / free core: size -1 frees `oldMem`; otherwise the block comes from the aliased pool,
 * with the allocation failure hook given a chance to make room before the maximum size refuses the request. */
void *igAliasMemoryPool::memoryOperation(void *oldMem, int newSize, unsigned short alignment)
{
    void *mem = 0;
    long long requested;
    int netCount;
    lock();
    if (alignment < _alignment) {
        alignment = _alignment;
    }
    requested = newSize;
    for (;;) {
        if (newSize == -1) {
            mem = 0;
            if (oldMem == 0) {
                unlock();
                return 0;
            }
            int size = getMemorySize(oldMem);
            _allocedBytes = _allocedBytes - size;
            _nFrees++;
            if (_isReassignable) {
                igResult result = _aliasedMemoryPool->setContainingMemoryPool(oldMem, _aliasedMemoryPool);
            } else {
                igResult result = removeMemoryDirectoryEntry(oldMem, this);
            }
            _aliasedMemoryPool->free(oldMem);
            break;
        }
        if (_allocedBytes + requested > _maxSize) {
            if (allocationFailure(newSize, 1) == 0) {
                mem = 0;
                break;
            }
            continue;
        }
        if (oldMem != 0) {
            if (_aliasedMemoryPool != 0) {
                if (oldMem != 0) {
                    int size = getMemorySize(oldMem);
            _allocedBytes = _allocedBytes - size;
                    _nFrees++;
                }
                if (_isReassignable) {
                    igResult result = _aliasedMemoryPool->setContainingMemoryPool(oldMem, _aliasedMemoryPool);
                } else {
                    igResult result = removeMemoryDirectoryEntry(oldMem, this);
                }
                mem = _aliasedMemoryPool->reallocAligned(oldMem, newSize, alignment);
            }
        } else {
            if (_aliasedMemoryPool != 0) {
                mem = _aliasedMemoryPool->mallocAligned(newSize, alignment);
            }
        }
        if (mem != 0) {
            _allocedBytes += newSize;
            if (_allocedBytesHigh < _allocedBytes) {
                _allocedBytesHigh = _allocedBytes;
            }
            _nAllocs++;
            netCount = _nAllocs - _nFrees;
            if (_netAllocsHigh < netCount) {
                _netAllocsHigh = netCount;
            }
            if (_isReassignable) {
                igResult result = _aliasedMemoryPool->setContainingMemoryPool(mem, this);
            } else {
                igResult result = addMemoryDirectoryEntry(mem, this);
            }
        }
        break;
    }
    return unlockAndReturn(mem);
}
}
}

namespace Gap {
namespace Core {

igAliasMemoryPool::igAliasMemoryPool()
{
}
}
}

namespace Gap {
namespace Core {

igAliasMemoryPool::igAliasMemoryPool(bool boot) : igMemoryPool(boot)
{
    new (this, 0) igAliasMemoryPool;
}
}
}

/* Copy-construct counterpart of igAliasMemoryPool_Initialize: runs the base-pool copy-construct
 * step (igMemoryPool_CopyConstruct: igObject_CopyConstructHeader, then the base vtable), publishes
 * the igAliasMemoryPool vtable and clears the allocation lock, event tracker and aliased-pool
 * references. Returns `self`. */
namespace Gap {
namespace Core {

igAliasMemoryPool::igAliasMemoryPool(const igAliasMemoryPool &other) : igMemoryPool(other)
{
}
}
}

namespace Gap {
namespace Core {

void igAliasMemoryPool::__bootstrapDestruct()
{
    igObject::release(_aliasedMemoryPool);
    bootstrapReset();
    igMemoryPool::__bootstrapDestruct();
}
}
}

void __do_global_ctors()
{
    __init_cpp();
}

void __do_global_dtors()
{
    __fini_cpp();
}

/* Its table is the only thing in the library that leads to the program's start-up constructors and destructors. */
class GlobalCtorLink {
public:
    virtual void runCtorsAndDtors();
    virtual void link();
};

void GlobalCtorLink::runCtorsAndDtors() {
    __do_global_ctors();
    __do_global_dtors();
}

void GlobalCtorLink::link()
{
}

long long g_objectSystemRefCount;

void Gap::Core::igRefAlchemy(int version)
{
    if (g_objectSystemRefCount++ == 0) {
        /* The first set-up writes the two status constants again, with the values the static initialiser
         * gives them. */
        const_cast<igResult &>(g_resultSuccess).v = 0;
        const_cast<igResult &>(g_resultFailure).v = 1;
        igPsx2_InitializeIop();
        ArkCore = new igArkCore;
        ArkCore->initBootstrap();
        igStringObj::arkRegister();
        igStringObjList::arkRegister();
        igFile::arkRegister();
        igRegistry::arkRegister();
        igResource::arkRegister();
        GlobalCtorLink ctors;
        ctors.link();
        ArkCore->init();
    }
    ArkCore->checkAlchemyVersion(version);
}

void Gap::Core::igReleaseAlchemy()
{
    if (!ArkCore->isPreExitStarted()) {
        ArkCore->preExit();
    }
    if (--g_objectSystemRefCount == 0) {
        ArkCore->exit();
        ArkCore->exitBootstrap();
        delete ArkCore;
        ArkCore = 0;
    }
}

igMetaEnum *g_emptyMetaEnum;

igMetaEnum *igMetaEnum_GetEmpty(void) {
    if (g_emptyMetaEnum == 0) {
        g_emptyMetaEnum = igMetaEnum::createMetaEnum("", 0, 0, 0);
    }
    return g_emptyMetaEnum;
}

void Gap::Core::igSetAlchemyIniContents(const char *contents)
{
    igArkCore::_alchemyIniContents = contents;
}

void Gap::Core::igArkCore::checkAlchemyVersion(int alchemyVersion)
{
    if (alchemyVersion != IG_ALCHEMY_VERSION && _failOnDllVersionMismatch == 1) {
        IG_REPORT_ALWAYS(ERROR, ("The headers used to build the Alchemy Core (version %d) do not match the currently registring dll or application (version %d).\nThis usually means some API changed and you are likely to get unexpected behaviour.\nTo try and load the dll or application anyways, try putting \nfailOnDllVersionMismatch = false in the CORE section of your alchemy.ini", IG_ALCHEMY_VERSION, alchemyVersion));
    }
}

Gap::Core::igArkCore::igArkCore()
{
    _initStarted = 0;
    _preExitStarted = 0;
    _exitStarted = 0;
    _isBootstrapped = 0;
    _metaObjectList = 0;
    _initMemoryPool = 0;
    _currentResourceTracker = 0;
    _metaEnums = 0;
    _classDestructorFunctions = 0;
    _classRegistrationFunctions = 0;
    _registry = 0;
    _resourceTempMemoryPool = 0;
    _resourceTempMemoryPoolSize = 0;
    _useGlobalEventTracker = 0;
    _saveEventTrackerOnExit = 0;
    _showLeaksOnExit = 0;
    _showMemoryStatisticsOnExit = 0;
    _showObjectStatisticsOnExit = 0;
    _failOnDllVersionMismatch = 0;
    _warnOnDllDateMismatch = 0;
    _eventTrackerInitialCapacity = 0x80000;
    _eventTrackerEventTypeFilter = -1;
    _eventTrackerMarkerTypeFilter = -1;
    _eventTrackerNotificationTypeFilter = -1;
    _eventTrackerNotificationCodeFilter = -1;
    _memoryEventFormat[0] = 0;
    _markerEventFormat[0] = 0;
    _notificationEventFormat[0] = 0;
    _eventTrackerFileName[0] = 0;
    _symbolsFileName[0] = 0;
    _symbolTable = 0;
    _eventTracker = 0;
    _systemMemoryPool = 0;
    _systemMemoryPoolSwapped = 0;
    _scratchMemoryPool = 0;
    _driverMemoryPool = 0;
    _moveVTablesToScratchPad = 0;
    _classNamesToVTableCache = 0;
    _driverDatabase = 0;
    _vTableOffset = 0;
    _pluginHelper = 0;
    _unknown108 = 0;
    _unknown112 = 0;
}

