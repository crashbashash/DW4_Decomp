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
        if (findMemoryDirectoryEntry(mem, pool) == g_resultSuccess) {
            return pool == this;
        }
    }
    return false;
}

unsigned int igAliasMemoryPool::getMemorySize(const void *mem) const
{
    return _aliasedMemoryPool->getMemorySize(mem);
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
    /* matching construct: the last two values are kept 128 bits wide; as long long the calls load them otherwise */
    __int128 allocatedWithOverheadHigh;
    __int128 maxSize;
    if (label != 0 && *label != 0) {
        IG_PRINTF(("%s:\n"));    /* A bug of the original: the label is not passed */
    }
    freeCount = _nFrees;
    allocCount = _nAllocs;
    netCountHigh = _netAllocsHigh;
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
    lock();
    const char *message = "The method dump() has no meaning for an igAliasMemoryPool\n";
    if (filename != 0) {
        igSmartPointer<igFile> file(igFile::_instantiateRefFromPool(getMemoryPool()));
        if (file->fopen(filename, "w") == 0) {
            unlock();
            return;
        }
        file->fprintf(message);
        file->fclose();
    } else {
        printf(message);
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
    lock();
    if (alignment < _alignment) {
        alignment = _alignment;
    }
    requested = newSize;
    /* Where the aliased pool's blocks can name another pool, they name this one while they are out, and their own again before
     * they go back; else a directory of the memory keeps that. */
    for (;;) {
        if (newSize == -1) {
            mem = 0;
            if (oldMem == 0) {
                unlock();
                return 0;
            }
            int size = getMemorySize(oldMem);
            _allocedBytes -= size;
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
            if (allocationFailure(newSize, kAllocationFailureMaxSizeExceeded) == 0) {
                mem = 0;
                break;
            }
            continue;
        }
        if (oldMem != 0) {
            if (_aliasedMemoryPool != 0) {
                if (oldMem != 0) {
                    int size = getMemorySize(oldMem);
                    _allocedBytes -= size;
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
            int netCount = _nAllocs - _nFrees;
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

igAliasMemoryPool::igAliasMemoryPool()
{
}

/* For a pool made before the object system runs (_instantiateFromPool): after the base's constructor with `boot`, the default
 * constructor runs on the same object. igObject::igObject(bool) does the same. */
igAliasMemoryPool::igAliasMemoryPool(bool boot) : igMemoryPool(boot)
{
    new (this, 0) igAliasMemoryPool;
}

igAliasMemoryPool::igAliasMemoryPool(const igAliasMemoryPool &other) : igMemoryPool(other)
{
}

void igAliasMemoryPool::__bootstrapDestruct()
{
    igObject::release(_aliasedMemoryPool);
    bootstrapReset();
    igMemoryPool::__bootstrapDestruct();
}
}
}
