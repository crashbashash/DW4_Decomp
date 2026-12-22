namespace Gap {
namespace Core {

void igMemoryPool::displayPoolStatistics(const char *label)
{
    long long netCountHigh, netCount, freeCount, allocationCount, netWithOverheadHigh, netWithOverhead, freedWithOverhead, allocatedWithOverhead;
    long long netAllocatedHigh, netAllocated, freed, allocated;
    __int128 arenaSize;

    if (label != 0 && *label != 0) {
        igReport_Printf("%s:\n");
        igReport_Flush();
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
    igReport_Printf("    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\n    Total pool arena size:                %u\n    Max size limit:                       %u\n", (int)allocated, (int)freed, (int)netAllocated, (int)netAllocatedHigh, (long long)(int)allocatedWithOverhead, (long long)(int)freedWithOverhead, (long long)(int)netWithOverhead, (long long)(int)netWithOverheadHigh, (long long)(int)allocationCount, (long long)(int)freeCount, (long long)(int)netCount, (long long)(int)netCountHigh, (long long)arenaSize, (long long)(int)getMaxSize());
    igReport_Flush();
}
}
}

namespace Gap {
namespace Core {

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
}
}

namespace Gap {
namespace Core {

void igMemoryPool::displayGlobalPoolStatistics(const char *label)
{
    if (label != 0 && *label != 0) {
        igReport_Printf("%s:\n", label);
        igReport_Flush();
    }
    igReport_Printf("    Total allocated:                      %u\n    Total freed:                          %u\n    Net allocated:                        %u\n    Net allocated high:                   %u\n    Total allocated with overhead:        %u\n    Total freed with overhead:            %u\n    Net allocated with overhead:          %u\n    Net allocated high with overhead:     %u\n    Total allocation count:               %u\n    Total free count:                     %u\n    Net allocation count:                 %u\n    Net allocation count high:            %u\n", (int)_globalAllocated, (int)_globalFreed, (int)_globalNetAllocated, (int)_globalNetAllocatedHigh, (int)_globalAllocatedWithOverhead, (int)_globalFreedWithOverhead, (int)_globalNetAllocatedWithOverhead, (long long)(int)_globalNetAllocatedWithOverheadHigh, (long long)(int)_globalAllocationCount, (long long)(int)_globalFreeCount, (long long)(int)_globalNetAllocationCount, (long long)(int)_globalNetAllocationCountHigh);
    igReport_Flush();
}
}
}

namespace Gap {
namespace Core {

void igMemoryPool::displayOutstandingAllocations()
{

}

bool igMemoryPool::trim(int pad)
{
    return 0;
}

bool igMemoryPool::trimAll(int pad)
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
        if (rawPool != 0 && rawPool->isActive() && rawPool->trim(pad)) {
            trimmed = true;
        }
        i--;
    }
    j = _MemoryPools->getCount() - 1;
    while (j >= 0) {
        pool = _MemoryPools->get(j);
        if (pool != 0 && pool->isActive() && pool->trim(pad)) {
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
    IG_OBJECT_RELEASE((::igObject *)eventTracker);
}
}
}

namespace Gap {
namespace Core {

void igMemoryPool::setEventTrackerScopeFlags(int flags)
{
    _EventTrackerScopeFlags = flags;
}
}
}

int Gap::Core::igMemoryPool::_EventTrackerScopeFlags = -1;

namespace Gap {
namespace Core {

void igMemoryPool::igRecordEvent(igEventData *eventData, unsigned int trackingTargetFlags, int stackFramesToSkip)
{
    if (trackingTargetFlags == 0 || (trackingTargetFlags & _EventTrackerScopeFlags)) {
        igEventTracker *tracker = getEventTracker();
        if (tracker != 0) {
            ((igEventTrackerView *)tracker)->AddEvent((EventRecord *)eventData, stackFramesToSkip + 1);
        }
    }
}

/* Tells the pool's event tracker about one allocation or deallocation (alchemy-kit_202309 igCore/igMemoryPool.h, whose
 * later form asks for the tracker first). */
#define IG_RECORD_MEMORY_EVENT(type, addr, sz, align, scope, grp, ann, file, ln, skp) \
    { \
        EventRecord args; \
        igEventTracker_InitMemoryEvent(&args, type, addr, sz, align, (int)(grp), 0, 0, (int)(ann), (int)(file), ln, \
                                       ((MemoryContext *)Memory_GetCurrentContextAlias())->GetPoolName(this)); \
        igRecordEvent((igEventData *)&args, scope, skp); \
        igEventTracker_DestructEvent(&args, -1); \
    }

void *igMemoryPool::allocElementTracked(unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip)
{
    void *mem = allocElement();
    if (mem != 0) {
        IG_RECORD_MEMORY_EVENT(kMemoryAllocation, mem, Memory_GetBufferSize(mem), getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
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
        IG_RECORD_MEMORY_EVENT(kMemoryDeallocation, ptr, Memory_GetBufferSize(ptr), getAlignment(), trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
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
        IG_RECORD_MEMORY_EVENT(kMemoryDeallocation, ptr, Memory_GetBufferSize(ptr), 0, trackingTargetFlags, group, annotation, file, line, stackFramesToSkip + 1)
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
                total += Memory_GetBufferSize(array[i]);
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
}
}

namespace Gap {
namespace Core {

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
}
}

namespace Gap {
namespace Core {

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
}
}

namespace Gap {
namespace Core {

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
}
}

namespace Gap {
namespace Core {

igResult igMemoryPool::setAutoLockAllocationState(bool autoLock)
{
    return g_resultFailure;
}
}
}

