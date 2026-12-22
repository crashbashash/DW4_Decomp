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
        igReport_Printf("%s:\n");
        igReport_Flush();
    }
    igAliasMemoryPool *pool = this;
    freeCount = pool->_nFrees;
    allocCount = pool->_nAllocs;
    netCountHigh = pool->_netAllocsHigh;
    netCount = allocCount - freeCount;
    if (getAliasedMemoryPool() != 0) {
        poolName = ((const char *)Memory_GetPoolName((int)getAliasedMemoryPool()));
    } else {
        poolName ="(null)";
    }
    allocated = (int)getTotalAllocatedSize();
    allocatedWithOverhead = (int)getTotalAllocatedSizeWithOverhead();
    allocatedHigh = (int)getTotalAllocatedSizeHigh();
    allocatedWithOverheadHigh = (int)getTotalAllocatedSizeHighWithOverhead();
    maxSize = (int)getMaxSize();
    igReport_Printf("    Aliased memory pool:                  %s\n    Total allocation:                     %u\n    Total allocation with overhead:       %u\n    Total allocation high:                %u\n    Total allocation with overhead high:  %u\n    Allocation count:                     %u\n    Free count:                           %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\n    Max size limit:                       %u\n    Pool index:                           %d\n", poolName, allocated, allocatedWithOverhead, allocatedHigh, allocatedWithOverheadHigh, (long long)allocCount, (long long)freeCount, (long long)(int)netCount, (long long)netCountHigh, (long long)maxSize, getMemoryPoolIndex());
    igReport_Flush();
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
        igSmartPointer<igFile> r(igFile::_instantiateFromPool(getMemoryPool()));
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

void FUN_002d1660(void) {
    __do_global_ctors();
    __do_global_dtors();
}

void FUN_002d1690(int extra0)
{
}

long long g_objectSystemRefCount;

void igObjectSystem_Acquire(int headerVersion) {
    int *probe;
    int system;

    if (g_objectSystemRefCount++ == 0) {
        /* The first set-up writes the two status constants again, with the values the static initialiser
         * gives them. */
        const_cast<igResult &>(g_resultSuccess).v = 0;
        const_cast<igResult &>(g_resultFailure).v = 1;
        igPsx2_InitializeIop();
        system = (int)igObjectSystem_OperatorNew(0x3A0);
        if (system != 0) {
            system = ((int)igObjectSystem_Construct((ObjectSystemView *)system));
        }
        (*(int *)&g_objectSystem) = system;
        igObjectSystem_Startup((ObjectSystemView *)system);
        Gap::Core::igStringObj::arkRegister();
        Gap::Core::igStringObjList::arkRegister();
        Gap::Core::igFile::arkRegister();
        Gap::Core::igRegistry::arkRegister();
        Gap::Core::igResource::arkRegister();
        probe = (int *)(&DAT_00530d80[0]);
        FUN_002d1690((int)&probe);
        igObjectSystem_Initialize(g_objectSystem);
    }
    igObjectSystem_CheckHeaderVersion((void *)((*(int *)&g_objectSystem)), headerVersion);
}

void igObjectSystem_Release(void) {
    ObjectSystemView *core;
    void *p;
    int *h;
    int rc;

    if (g_objectSystem->preExitDone == 0) {
        igObjectSystem_PreExit(g_objectSystem);
    }
    if (--g_objectSystemRefCount == 0) {
        igObjectSystem_Finalize(g_objectSystem);
        igObjectSystem_Shutdown(g_objectSystem);
        core = g_objectSystem;
        if (core != 0) {
            if (&core->basePath.p) {
                p = core->basePath.p;
                if (p != 0) {
                    h = (int *)((char *)(p) - 8);
                    rc = *(int *)((char *)(p) - 4) - 1;
                    *(int *)((char *)(p) - 4) = rc;
                    if (rc == 0) {
                        StringChunk_ReleaseHeader((StringChunk *)(*h), (StringTokenHeader *)h);
                    }
                }
            }
            if (&core->rootPath.p) {
                p = core->rootPath.p;
                if (p != 0) {
                    h = (int *)((char *)(p) - 8);
                    rc = *(int *)((char *)(p) - 4) - 1;
                    *(int *)((char *)(p) - 4) = rc;
                    if (rc == 0) {
                        StringChunk_ReleaseHeader((StringChunk *)(*h), (StringTokenHeader *)h);
                    }
                }
            }
            igObjectSystem_OperatorDelete(core);
        }
        (*(void * *)&g_objectSystem) = 0;
    }
}

int g_emptyMetaEnum;

int igMetaEnum_GetEmpty(void) {
    if (g_emptyMetaEnum == 0) {
        g_emptyMetaEnum = ((int)Gap::Core::igMetaEnum::createMetaEnum((char *)(""), 0, 0, 0));
    }
    return g_emptyMetaEnum;
}

void igObjectSystem_SetIniText(const char *text) {
    *(const char **)0x586DE0 = text;
}


void igObjectSystem_CheckHeaderVersion(void *self, int headerVersion) {
    int answer;

    if ((headerVersion != 0xC80) && (((ObjectSystemView *)self)->reportHeaderVersionMismatch == 1)) {
        IG_REPORT_ALWAYS(ERROR, ("The headers used to build the Alchemy Core (version %d) do not match the currently registring dll or application (version %d).\nThis usually means some API changed and you are likely to get unexpected behaviour.\nTo try and load the dll or application anyways, try putting \nfailOnDllVersionMismatch = false in the CORE section of your alchemy.ini", 0xC80, headerVersion));
    }
}

void *igObjectSystem_Construct(ObjectSystemView *self) {
    self->rootPath.p = 0;
    self->basePath.p = 0;
    self->started = 0;
    self->preExitDone = 0;
    self->exitDone = 0;
    self->active = 0;
    self->metaRegistry = 0;
    self->bootstrapPool = 0;
    self->f32 = 0;
    self->metaEnumList = 0;
    self->exitCallbacks = 0;
    self->registrationCallbacks = 0;
    self->configRegistry = 0;
    self->resourceTempPool = 0;
    self->resourceTempPoolSize = 0;
    self->useGlobalEventTracker = 0;
    self->saveEventTrackerOnExit = 0;
    self->showLeaksOnExit = 0;
    self->showMemoryStatisticsOnExit = 0;
    self->showObjectStatisticsOnExit = 0;
    self->reportHeaderVersionMismatch = 0;
    self->warnOnDllDateMismatch = 0;
    self->eventTrackerInitialCapacity = (void *)0x80000;
    self->eventTrackerEventTypeFilter = -1;
    self->eventTrackerMarkerTypeFilter = -1;
    self->eventTrackerNotificationTypeFilter = -1;
    self->eventTrackerNotificationCodeFilter = -1;
    self->memoryEventFormat[0] = 0;
    self->markerEventFormat[0] = 0;
    self->notificationEventFormat[0] = 0;
    self->eventTrackerFileName[0] = 0;
    self->symbolsFileName[0] = 0;
    self->symbolTable = 0;
    self->globalEventTracker = 0;
    self->systemPool = 0;
    self->f92 = 0;
    self->fastPool = 0;
    self->driverDataPool = 0;
    self->copyVTables = 0;
    self->vtableClassNames = 0;
    self->driverDatabase = 0;
    self->vtableProbeOffset = 0;
    self->pluginHelper = 0;
    self->f108 = 0;
    self->retainedObject = 0;
    return self;
}

