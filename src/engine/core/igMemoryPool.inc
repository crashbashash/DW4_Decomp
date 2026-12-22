namespace Gap {
namespace Core {

igMemoryPool::igMemoryPool()
{
}

igMemoryPool::igMemoryPool(bool boot) : igObject(boot)
{
}

igMemoryPool::igMemoryPool(const igMemoryPool &other) : igObject(other)
{
}

void igMemoryPool::__bootstrapDestruct()
{
    igObject::__bootstrapDestruct();
}

void *igMemoryPool::operator new(unsigned int cSize, unsigned int allocSize, igMemoryPool *mp)
{
    return ::malloc(allocSize + cSize);
}

void igMemoryPool::operator delete(void *mem)
{
    ::free(mem);
}

igAllocationFailureCallback igMemoryPool::_allocationFailureCallback;

int igMemoryPool::allocationFailure(unsigned int requestSize, int retryCount)
{
    if (_allocationFailureCallback != 0) {
        return _allocationFailureCallback();
    }
    return retryCount == 4;
}

bool igMemoryPool::_defaultUpdateStatistics = 1;

void igMemoryPool::initDefaults()
{
    _updateStatistics = _defaultUpdateStatistics;
    addMemoryPool(this);
}

void igMemoryPool::releaseDefaults()
{
    removeMemoryPool(this);
}

igMemoryPool *igMemoryPool::getDefaultMemoryPool()
{
    return igGetMemoryPool(kIGMemoryPoolHandleDefaultID);
}

igMemoryPool *igMemoryPool::getCurrentMemoryPool()
{
    return igGetMemoryPool(kIGMemoryPoolHandleCurrentID);
}

igMemoryPool *igMemoryPool::getNonTrackedMemoryPool()
{
    return igGetMemoryPool(kIGMemoryPoolHandleNonTrackedID);
}

igMemoryDictionary *igMemoryPool::_memoryDictionary;

void igMemoryPool::setMemoryDictionary(igMemoryDictionary *memoryDictionary)
{
    igMemoryDictionary *current = _memoryDictionary;
    if (current != memoryDictionary) {
        if (current != 0) {
            _memoryDictionary = 0;
            current->deactivate();
            current->release();
        }
        _memoryDictionary = memoryDictionary;
    }
}

igResult igMemoryPool::findMemoryDirectoryEntry(const void *address, igMemoryPool *&pool)
{
    int poolIndex;
    if (_memoryDictionary != 0) {
        if (_memoryDictionary->find(address, poolIndex) == g_resultSuccess) {
            pool = getMemoryPoolByIndex(poolIndex);
            if (pool != 0) {
                return g_resultSuccess;
            }
        }
    }
    pool = 0;
    return g_resultFailure;
}

/* The directory is made with its first entry, sized by the registry's `memoryDictionarySize`. */
igResult igMemoryPool::addMemoryDirectoryEntry(void *address, igMemoryPool *pool)
{
    int dictionarySize;
    if (_memoryDictionary == 0) {
        dictionarySize = 0x1000;
        ArkCore->getRegistry()->getValue(igRegistry::SECTION_CORE, "memoryDictionarySize", dictionarySize, 0x1000, 0);
        _memoryDictionary = igMemoryDictionary::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleNonTracked));
        _memoryDictionary->setCapacity(dictionarySize);
        _memoryDictionary->activate();
        setMemoryDictionary(_memoryDictionary);
    }
    return _memoryDictionary->add(address, pool->getMemoryPoolIndex());
}

igResult igMemoryPool::removeMemoryDirectoryEntry(void *address, igMemoryPool *pool)
{
    if (_memoryDictionary != 0) {
        return _memoryDictionary->remove(address);
    }
    return g_resultFailure;
}

/* A pool goes at the end of its list until that holds 31, then into the first slot a removed pool left. Its index is
 * the position in the list times two, plus one for a pool of raw memory. */
void igMemoryPool::addMemoryPool(igMemoryPool *memPool)
{
    igInternalMemoryPoolList *list;
    int position;
    int isRaw;

    if (!memPool->usesRawMemory()) {
        list = _MemoryPools;
        position = list->getCount();
        isRaw = 0;
    } else {
        isRaw = 1;
        list = _RawMemoryPools;
        position = list->getCount();
    }
    if (position < 31) {
        list->append(memPool);
    } else {
        position = list->find(0);
        if (position == -1) {
            position = list->getCount();
            list->append(memPool);
        } else {
            list->set(position, memPool);
        }
    }
    isRaw = isRaw + (position * 2);
    memPool->setMemoryPoolIndex(isRaw);
}

void igMemoryPool::removeMemoryPool(igMemoryPool *memPool)
{
    int position;

    if (!memPool->usesRawMemory()) {
        position = _MemoryPools->find(memPool);
        if (position >= 0) {
            _MemoryPools->set(position, 0);
        }
    } else {
        position = _RawMemoryPools->find(memPool);
        if (position >= 0) {
            _RawMemoryPools->set(position, 0);
        }
    }
}

/* The active pool holding `mem`: the pools of raw memory are asked first, the newest of each list first. */
igMemoryPool *igMemoryPool::getContainingMemoryPool(const void *mem)
{
    int i;
    igMemoryPool *pool;
    for (i = _RawMemoryPools->getCount() - 1; i >= 0; i--) {
        pool = _RawMemoryPools->get(i);
        if (pool != 0 && pool->isActive() && pool->contains(mem)) {
            return pool;
        }
    }
    for (i = _MemoryPools->getCount() - 1; i >= 0; i--) {
        pool = _MemoryPools->get(i);
        if (pool != 0 && pool->isActive() && pool->contains(mem)) {
            return pool;
        }
    }
    return 0;
}

igResult igMemoryPool::setContainingMemoryPool(const void *mem, igMemoryPool *pool)
{
    return g_resultFailure;
}

bool igMemoryPool::isReassignable(igMemoryPool *pool)
{
    return 0;
}

int igMemoryPool::getMemoryBlockMemoryPoolIndex(const void *mem)
{
    return -1;
}

int igMemoryPool::getMemoryPoolIndex()
{
    return getMemoryPoolIndex(this);
}

void igMemoryPool::setMemoryPoolIndex(int index)
{

}

/* A pool's index: its position in its list times two, plus one for a pool of raw memory (an odd index). While the
 * object system is down it is 0. */
int igMemoryPool::getMemoryPoolIndex(igMemoryPool *memPool)
{
    if (ArkCore->_isBootstrapped && !memPool->usesRawMemory()) {
        return (unsigned int)_MemoryPools->find(memPool) << 1;
    }
    bool none = 0;
    if (ArkCore->_isBootstrapped) {
        return ((unsigned int)_RawMemoryPools->find(memPool) << 1) | 1;
    }
    return none;
}

igMemoryPool *igMemoryPool::getMemoryPoolByIndex(int index)
{
    if (index & 1) {
        return _RawMemoryPools->get(index >> 1);
    }
    return _MemoryPools->get(index >> 1);
}

void igMemoryPool::loadPoolMemoryMap(igPointerList *memoryMap)
{

}

void igMemoryPool::loadAllPoolMemoryMap(igPointerList *memoryMap)
{
    int i;
    igMemoryPool *pool;

    for (i = _RawMemoryPools->getCount() - 1; i >= 0; i--) {
        pool = _RawMemoryPools->get(i);
        if (pool != 0 && pool->isActive()) {
            pool->loadPoolMemoryMap(memoryMap);
        }
    }
    for (i = _MemoryPools->getCount() - 1; i >= 0; i--) {
        pool = _MemoryPools->get(i);
        if (pool != 0 && pool->isActive()) {
            pool->loadPoolMemoryMap(memoryMap);
        }
    }
}

igResult igMemoryPool::setPreSize(unsigned int bytes)
{
    return g_resultFailure;
}

unsigned int igMemoryPool::getPreSize() const
{
    return 0;
}

igResult igMemoryPool::configureFromInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    igMemoryPoolInfo *info = (igMemoryPoolInfo *)(void *)memoryPoolInfo;
    igResult discarded;
    int maxSize;

    maxSize = info->_maxSize;
    if (maxSize != 0) {
        discarded = setMaxSize((long long)maxSize);
    }
    return g_resultSuccess;
}

void igMemoryPool::displayPoolStatistics(const char *label)
{
    long long netCountHigh, netCount, freeCount, allocationCount, netWithOverheadHigh, netWithOverhead, freedWithOverhead, allocatedWithOverhead;
    long long netAllocatedHigh, netAllocated, freed, allocated;
    __int128 arenaSize;

    if (label != 0 && *label != 0) {
        IG_PRINTF(("%s:\n"));
    }
    netCountHigh = _localNetAllocationCountHigh;
    netCount = _localNetAllocationCount;
    freeCount = _localFreeCount;
    allocationCount = _localAllocationCount;
    netWithOverheadHigh = _localNetAllocatedWithOverheadHigh;
    netWithOverhead = _localNetAllocatedWithOverhead;
    freedWithOverhead = _localFreedWithOverhead;
    allocatedWithOverhead = _localAllocatedWithOverhead;
    netAllocatedHigh = _localNetAllocatedHigh;
    netAllocated = _localNetAllocated;
    freed = _localFreed;
    allocated = _localAllocated;
    arenaSize = (int)getPoolSize();
    IG_PRINTF(("    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\n    Total pool arena size:                %u\n    Max size limit:                       %u\n", (int)allocated, (int)freed, (int)netAllocated, (int)netAllocatedHigh, (long long)(int)allocatedWithOverhead, (long long)(int)freedWithOverhead, (long long)(int)netWithOverhead, (long long)(int)netWithOverheadHigh, (long long)(int)allocationCount, (long long)(int)freeCount, (long long)(int)netCount, (long long)(int)netCountHigh, (long long)arenaSize, (long long)(int)getMaxSize()));
}

long long igMemoryPool::_globalAllocated;
long long igMemoryPool::_globalFreed;
long long igMemoryPool::_globalNetAllocated;
long long igMemoryPool::_globalNetAllocatedHigh;
long long igMemoryPool::_globalAllocatedWithOverhead;
long long igMemoryPool::_globalFreedWithOverhead;
long long igMemoryPool::_globalNetAllocatedWithOverhead;
long long igMemoryPool::_globalNetAllocatedWithOverheadHigh;
long long igMemoryPool::_globalAllocationCount;
long long igMemoryPool::_globalFreeCount;
long long igMemoryPool::_globalNetAllocationCount;
long long igMemoryPool::_globalNetAllocationCountHigh;

void igMemoryPool::displayGlobalPoolStatistics(const char *label)
{
    if (label != 0 && *label != 0) {
        IG_PRINTF(("%s:\n", label));
    }
    IG_PRINTF(("    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\n", (int)_globalAllocated, (int)_globalFreed, (int)_globalNetAllocated, (int)_globalNetAllocatedHigh, (int)_globalAllocatedWithOverhead, (int)_globalFreedWithOverhead, (int)_globalNetAllocatedWithOverhead, (long long)(int)_globalNetAllocatedWithOverheadHigh, (long long)(int)_globalAllocationCount, (long long)(int)_globalFreeCount, (long long)(int)_globalNetAllocationCount, (long long)(int)_globalNetAllocationCountHigh));
}

void igMemoryPool::displayOutstandingAllocations()
{

}

bool igMemoryPool::trim(bool evenPresized)
{
    return 0;
}

bool igMemoryPool::trimAll(bool evenPresized)
{
    int j;
    igMemoryPool *rawPool;
    int i;
    igMemoryPool *pool;
    bool trimmed;
    trimmed = false;
    i = _RawMemoryPools->getCount() - 1;
    while (i >= 0) {
        rawPool = _RawMemoryPools->get(i);
        if (rawPool != 0 && rawPool->isActive() && rawPool->trim(evenPresized)) {
            trimmed = true;
        }
        i--;
    }
    j = _MemoryPools->getCount() - 1;
    while (j >= 0) {
        pool = _MemoryPools->get(j);
        if (pool != 0 && pool->isActive() && pool->trim(evenPresized)) {
            trimmed = true;
        }
        j--;
    }
    return trimmed;
}

void *igMemoryPool::selfContiguousMalloc(unsigned int size)
{
    return malloc(size);
}

char *igMemoryPool::strdup(const char *str)
{
    char *copy = (char *)malloc(strlen(str) + 1);
    strcpy(copy, str);
    return copy;
}

char *igMemoryPool::strdupAligned(const char *str, unsigned short alignment)
{
    char *copy = (char *)mallocAligned(strlen(str) + 1, alignment);
    strcpy(copy, str);
    return copy;
}

igEventTracker *igMemoryPool::getEventTracker()
{
    return 0;
}

/* A pool that keeps no tracker drops the caller's reference to it. */
void igMemoryPool::setEventTracker(igEventTracker *eventTracker)
{
    IG_OBJECT_RELEASE((igObject *)eventTracker);
}

void igMemoryPool::setEventTrackerScopeFlags(int flags)
{
    _EventTrackerScopeFlags = flags;
}

int igMemoryPool::_EventTrackerScopeFlags = -1;

void igMemoryPool::igRecordEvent(igEventData *eventData, unsigned int trackingTargetFlags, int stackFramesToSkip)
{
    if (trackingTargetFlags == 0 || (trackingTargetFlags & _EventTrackerScopeFlags)) {
        igEventTracker *tracker = getEventTracker();
        if (tracker != 0) {
            tracker->recordEvent(eventData, stackFramesToSkip + 1);
        }
    }
}

/* Tells the pool's event tracker about one allocation or deallocation (alchemy-kit_202309 igCore/igMemoryPool.h, whose
 * later form asks for the tracker first). */
#define IG_RECORD_MEMORY_EVENT(type, addr, sz, align, scope, grp, ann, file, ln, skp) \
    { \
        igEventData eventData(igEventTracker::type, (igMemory *)(addr), sz, align, grp, 0, 0, ann, file, ln, \
                              igGetCurrentMemoryPoolContext()->getMemoryPoolName(this)); \
        igRecordEvent(&eventData, scope, skp); \
    }

void *igMemoryPool::allocElementTracked(unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    void *mem = allocElement();
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, mem, ((Gap::igMemoryRef)mem)->getSize(), getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return mem;
}

void *igMemoryPool::mallocTracked(unsigned int size, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    void *mem = malloc(size);
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, mem, size, getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return mem;
}

void *igMemoryPool::mallocAlignedTracked(unsigned int size, unsigned short alignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    void *mem = mallocAligned(size, alignment);
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, mem, size, alignment, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return mem;
}

void *igMemoryPool::callocTracked(int elementCount, int elementSize, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    void *mem = calloc(elementCount, elementSize);
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, mem, elementCount * elementSize, getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return mem;
}

void *igMemoryPool::callocAlignedTracked(int elementCount, int elementSize, unsigned short alignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    void *mem = callocAligned(elementCount, elementSize, alignment);
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, mem, elementCount * elementSize, alignment, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return mem;
}

void *igMemoryPool::reallocTracked(void *ptr, unsigned int newSize, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    if (ptr != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryDeallocation, ptr, ((Gap::igMemoryRef)ptr)->getSize(), getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    ptr = realloc(ptr, newSize);
    if (ptr != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, ptr, newSize, getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return ptr;
}

void *igMemoryPool::reallocAlignedTracked(void *ptr, unsigned int newSize, unsigned short newAlignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    if (ptr != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryDeallocation, ptr, ((Gap::igMemoryRef)ptr)->getSize(), 0, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    ptr = reallocAligned(ptr, newSize, newAlignment);
    if (ptr != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, ptr, newSize, newAlignment, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return ptr;
}

char *igMemoryPool::strdupTracked(const char *str, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    char *mem = strdup(str);
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, mem, strlen(str) + 1, getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return mem;
}

char *igMemoryPool::strdupAlignedTracked(const char *str, unsigned short alignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    char *mem = strdupAligned(str, alignment);
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, mem, strlen(str) + 1, alignment, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return mem;
}

igResult igMemoryPool::gangAllocTracked(int n, unsigned int *size, void **array, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    igResult result = gangAlloc(n, size, array);
    if (n != 0 && size != 0 && array != 0 && result == g_resultSuccess) {
        void *first = array[0];
        int total = 0;
        for (unsigned int i = 0; i < (unsigned short)n; i++) {
            total += size[i];
        }
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, first, total, getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return result;
}

igResult igMemoryPool::gangAllocAlignedTracked(int n, unsigned int *size, void **array, unsigned short *alignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    igResult result = gangAllocAligned(n, size, array, alignment);
    if (n != 0 && size != 0 && array != 0 && result == g_resultSuccess) {
        void *first = array[0];
        int total = 0;
        for (unsigned int i = 0; i < (unsigned short)n; i++) {
            total += size[i];
        }
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, first, total, 0, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return result;
}

void igMemoryPool::gangFreeTracked(unsigned int n, void **array, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    gangFree(n, array);
    if (n != 0 && array != 0) {
        int total = 0;
        void *first = array[0];
        for (unsigned int i = 0; i < n; i++) {
            if (array[i] != 0) {
                total += ((Gap::igMemoryRef)array[i])->getSize();
            }
        }
        IG_RECORD_MEMORY_EVENT(kMemoryDeallocation, first, total, 0, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
}

void *igMemoryPool::selfContiguousMallocTracked(unsigned int size, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    void *mem = selfContiguousMalloc(size);
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, mem, size, getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    return mem;
}

void igMemoryPool::freeTracked(igMemory *mem, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryDeallocation, mem, 0, 0, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    free(mem);
}

void igMemoryPool::freeTracked(void *mem, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryDeallocation, mem, 0, 0, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
    }
    free(mem);
}

/* The pool lists start with the bootstrap pool, which gets index 0. */
void igMemoryPool::initBootstrap(igMemoryPool *initialPool)
{
    _MemoryPools = new igInternalMemoryPoolList;
    _MemoryPools->append(initialPool);
    initialPool->_refAndMemPool._either._memPoolIndex = 0;
    _RawMemoryPools = new igInternalMemoryPoolList;
}

void igMemoryPool::exitBootstrap(igMemoryPool *initialPool)
{
    delete _MemoryPools;
    delete _RawMemoryPools;
    _MemoryPools = 0;
    _RawMemoryPools = 0;
    initialPool->bootstrapReset();
}

void igMemoryPool::bootstrapInit()
{
    _updateStatistics = _defaultUpdateStatistics;
}

void igMemoryPool::bootstrapReset()
{

}

void igMemoryPool::updateUserStatistics(int size, int sizeWithOverhead, int allocation)
{
    updateLocalStatistics(size, sizeWithOverhead, allocation);
    if (_updateGlobalStatistics != 0) {
        updateGlobalStatistics(size, sizeWithOverhead, allocation);
    }
}

void igMemoryPool::clearLocalStatistics()
{
    _localAllocated = 0;
    _localNetAllocated = 0;
    _localNetAllocatedHigh = 0;
    _localAllocatedWithOverhead = 0;
    _localNetAllocatedWithOverhead = 0;
    _localNetAllocatedWithOverheadHigh = 0;
    _localAllocationCount = 0;
    _localNetAllocationCount = 0;
    _localNetAllocationCountHigh = 0;
    _localFreed = 0;
    _localNetAllocated = 0;
    _localFreedWithOverhead = 0;
    _localNetAllocatedWithOverhead = 0;
    _localFreeCount = 0;
    _localNetAllocationCount = 0;
    _updateGlobalStatistics = 1;
    _updateStatistics = _defaultUpdateStatistics;
}

void igMemoryPool::updateLocalStatistics(int size, int sizeWithOverhead, int allocation)
{
    long long bytes;
    long long bytesWithOverhead;

    if (allocation != 0) {
        bytes = size;
        _localAllocated = _localAllocated + bytes;
        _localNetAllocated = _localNetAllocated + bytes;
        if (_localNetAllocatedHigh < _localNetAllocated) {
            _localNetAllocatedHigh = _localNetAllocated;
        }
        bytesWithOverhead = sizeWithOverhead;
        _localAllocatedWithOverhead = _localAllocatedWithOverhead + bytesWithOverhead;
        _localNetAllocatedWithOverhead = _localNetAllocatedWithOverhead + bytesWithOverhead;
        if (_localNetAllocatedWithOverheadHigh < _localNetAllocatedWithOverhead) {
            _localNetAllocatedWithOverheadHigh = _localNetAllocatedWithOverhead;
        }
        _localAllocationCount = _localAllocationCount + 1;
        _localNetAllocationCount = _localNetAllocationCount + 1;
        if (_localNetAllocationCountHigh < _localNetAllocationCount) {
            _localNetAllocationCountHigh = _localNetAllocationCount;
        }
    } else {
        bytes = size;
        bytesWithOverhead = sizeWithOverhead;
        _localFreed = _localFreed + bytes;
        _localNetAllocated = _localNetAllocated - bytes;
        _localFreedWithOverhead = _localFreedWithOverhead + bytesWithOverhead;
        _localNetAllocatedWithOverhead = _localNetAllocatedWithOverhead - bytesWithOverhead;
        _localFreeCount = _localFreeCount + 1;
        _localNetAllocationCount = _localNetAllocationCount - 1;
    }
}

/* A deallocation takes the size without its overhead off the overhead counts too, as retail does. */
void igMemoryPool::updateGlobalStatistics(int size, int sizeWithOverhead, int allocation)
{
    long long bytes;
    if (allocation != 0) {
        bytes = size;
        _globalAllocated += bytes;
        _globalNetAllocated += bytes;
        if (_globalNetAllocatedHigh < _globalNetAllocated) {
            _globalNetAllocatedHigh = _globalNetAllocated;
        }
        bytes = sizeWithOverhead;
        _globalAllocatedWithOverhead += bytes;
        _globalNetAllocatedWithOverhead += bytes;
        if (_globalNetAllocatedWithOverheadHigh < _globalNetAllocatedWithOverhead) {
            _globalNetAllocatedWithOverheadHigh = _globalNetAllocatedWithOverhead;
        }
        _globalAllocationCount += 1;
        _globalNetAllocationCount += 1;
        if (_globalNetAllocationCountHigh < _globalNetAllocationCount) {
            _globalNetAllocationCountHigh = _globalNetAllocationCount;
        }
    } else {
        bytes = size;
        _globalFreed += bytes;
        _globalNetAllocated -= bytes;
        _globalFreedWithOverhead += bytes;
        _globalNetAllocatedWithOverhead -= bytes;
        _globalFreeCount += 1;
        _globalNetAllocationCount -= 1;
    }
}

igResult igMemoryPool::setAutoLockAllocationState(bool autoLock)
{
    return g_resultFailure;
}
}
}
