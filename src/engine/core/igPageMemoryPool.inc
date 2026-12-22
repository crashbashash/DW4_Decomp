#include "src/engine/core/igMemoryPoolMacros.h"

/* The kit's constants (alchemy-kit_202309 igCore/igPageMemoryPool.h): 32 regions cover the address space, and a region's
 * buffer has two bits a page, for the first and the last page of a block. */
#define kIGPageMemoryRegionCount 32
#define kIGPageMemoryRegionSizeBytes 134217728
#define kIGPageMemoryRegionBitBufferSize 2048
#define kIGPageMemoryRegionWordFieldCount 16
#define kIGPageMemoryRegionPageSize 4096
#define kIGPageMemoryBlockStart 0x01
#define kIGPageMemoryBlockEnd 0x02
#define kIGPageMemoryBlockBitCount 0x02
#define kIGPageMemoryBlockEndWordMask 0xaaaaaaaa

namespace Gap {
namespace Core {
int igPageMemoryPool::_defaultMessageLevel = 1;
int igPageMemoryPool::_defaultPoolOptionFlags = 6;

igPageMemoryPool::igPageMemoryPool()
{
}

igPageMemoryPool::igPageMemoryPool(const igPageMemoryPool &other) : igMemoryPool(other)
{
}

void igPageMemoryPool::__bootstrapDestruct()
{
    igMemoryPool::__bootstrapDestruct();
}

void igPageMemoryPool::userAllocateFields(bool allocatePersistentFields)
{
    igObject::userAllocateFields(allocatePersistentFields);
}

void igPageMemoryPool::userDeallocateFields()
{
    igMemoryPool *pool = getMemoryPool();
    for (int i = 0; i < kIGPageMemoryRegionCount; i++) {
        if (_regionBits[i] != 0) {
            pool->free(_regionBits[i]);
            _regionBits[i] = 0;
        }
    }
    igObject::userDeallocateFields();
}

void igPageMemoryPool::userResetFields(bool resetPersistent)
{
    igObject::userResetFields(resetPersistent);
    _poolOptionFlags = _defaultPoolOptionFlags;
    memset(_regionBits, 0, sizeof(_regionBits));
}

igResult igPageMemoryPool::configureFromInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    igResult result;
    result = igMemoryPool::configureFromInfo(memoryPoolInfo);
    const char *options = memoryPoolInfo->getReleaseOptions();
    const char *messages = memoryPoolInfo->getReleaseMessages();
    const char *source = memoryPoolInfo->getSource();
    if (options != 0) {
        int flags = 0;
        if (strstr(options, "Fill") != 0) {
            flags |= kFillMemory;
        }
        if (strstr(options, "Zero") != 0) {
            flags |= kZeroMemory;
        }
        if (strstr(options, "Physical") != 0) {
            flags |= kPhysicalAllocator;
        }
        if (strstr(options, "AutoLock") != 0) {
            flags |= kAutoLock;
        }
        if (strstr(options, "SystemMemoryExhausted") != 0) {
            flags |= kAssertOnSystemMemoryExhausted;
        }
        if (strstr(options, "MaxSizeReached") != 0) {
            flags |= kAssertOnMaxSizeReached;
        }
        setPoolOptionFlags(flags);
    }
    if (source != 0 && strstr(source, "Physical") != 0) {
        setPoolOptionFlags(_poolOptionFlags | kPhysicalAllocator);
    }
    if (messages != 0) {
        MessageLevel level = _messageLevel;
        if (strstr(messages, "NoMessages") != 0) {
            level = kNoMessages;
        } else if (strstr(messages, "ErrorMessages") != 0) {
            level = kErrorMessages;
        } else if (strstr(messages, "WarningMessages") != 0) {
            level = kWarningMessages;
        } else if (strstr(messages, "Notifications") != 0) {
            level = kNotifications;
        }
        _messageLevel = level;
    }
    return result;
}

void igPageMemoryPool::activate()
{
    if (!_isActive) {
        clearLocalStatistics();
        _isActive = true;
        if (_poolOptionFlags & kAutoLock) {
            igResult result = setAutoLockAllocationState(true);
        }
    }
}

void igPageMemoryPool::reset()
{
    igMemoryPool *pool;
    clearLocalStatistics();
    pool = getMemoryPool();
    for (int i = 0; i < kIGPageMemoryRegionCount; i++) {
        unsigned int **region = &_regionBits[i];
        unsigned int *bits = *region;
        if (bits != 0) {
            pool->free(bits);
            *region = 0;
        }
    }
}

void igPageMemoryPool::deactivate()
{
    if (_isActive) {
        if ((int)_localNetAllocated != 0) {
            IG_MEMORY_POOL_REPORT_NOTIFICATION(("igPageMemoryPool[%d](E84) being reset with outstanding memory blocks of %d bytes.\n", _poolIndex, (int)_localNetAllocated));
            displayOutstandingAllocations();
        } else if (_localNetAllocationCount != 0) {
            IG_MEMORY_POOL_REPORT_NOTIFICATION(("igPageMemoryPool[%d](E85) being reset with %d outstanding allocations.\n", _poolIndex, (int)_localNetAllocationCount));
            displayOutstandingAllocations();
        }
        _isActive = false;
        reset();
    }
}

bool igPageMemoryPool::isActive() const
{
    return _isActive;
}

void *igPageMemoryPool::getRawMemoryForPool() const
{
    return 0;
}

igResult igPageMemoryPool::setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory)
{
    return g_resultFailure;
}

bool igPageMemoryPool::usesAlchemyRawMemory()
{
    return false;
}

bool igPageMemoryPool::usesRawMemory() const
{
    return true;
}

igResult igPageMemoryPool::setAutoLockAllocationState(bool autoLock)
{
    setPoolOptionFlags(autoLock ? _poolOptionFlags | kAutoLock : _poolOptionFlags & ~kAutoLock);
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

igResult igPageMemoryPool::setPoolSize(long long bytes)
{
    return g_resultFailure;
}

long long igPageMemoryPool::getPoolSize() const
{
    return _maxSize;
}

igResult igPageMemoryPool::setMaxSize(long long bytes)
{
    _maxSize = bytes;
    return g_resultSuccess;
}

long long igPageMemoryPool::getMaxSize() const
{
    return _maxSize;
}

igResult igPageMemoryPool::setAlignment(unsigned short bytes)
{
    return g_resultFailure;
}

unsigned short igPageMemoryPool::getAlignment() const
{
    return kIGPageMemoryRegionPageSize;
}

igResult igPageMemoryPool::setElementSize(unsigned int bytes)
{
    return g_resultSuccess;
}

unsigned int igPageMemoryPool::getElementSize() const
{
    return 0;
}

long long igPageMemoryPool::getLargestAvailableAllocationSize() const
{
    return _maxSize - _localNetAllocatedWithOverhead;
}

long long igPageMemoryPool::getTotalAllocatedSize() const
{
    return _localNetAllocated;
}

long long igPageMemoryPool::getTotalAllocatedSizeWithOverhead() const
{
    return _localNetAllocatedWithOverhead;
}

long long igPageMemoryPool::getTotalAllocatedSizeHigh() const
{
    return _localNetAllocatedHigh;
}

long long igPageMemoryPool::getTotalAllocatedSizeHighWithOverhead() const
{
    return _localNetAllocatedWithOverheadHigh;
}

long long igPageMemoryPool::getTotalPageSize() const
{
    return _localNetAllocatedWithOverhead;
}

long long igPageMemoryPool::getTotalFreeSize() const
{
    return _maxSize - _localNetAllocatedWithOverhead;
}

void *igPageMemoryPool::allocElement()
{
    return 0;
}

void igPageMemoryPool::lock()
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->obtainResource(true);
    }
}

void *igPageMemoryPool::unlockAndReturn(void *mem)
{
    if (_allocationLock != 0) {
        igResult result = _allocationLock->releaseResource();
    }
    return mem;
}

void *igPageMemoryPool::malloc(unsigned int size)
{
    return memoryOperation(0, size, 0);
}

void *igPageMemoryPool::mallocAligned(unsigned int size, unsigned short alignment)
{
    return memoryOperation(0, size, alignment);
}

void *igPageMemoryPool::calloc(int elementCount, int elementSize)
{
    int total = elementCount * elementSize;
    void *mem = memoryOperation(0, total, 0);
    if (mem != 0 && total != 0) {
        if (isFillMemory() || !isZeroMemory()) {
            memset(mem, 0, total);
        }
    }
    return mem;
}

void *igPageMemoryPool::callocAligned(int elementCount, int elementSize, unsigned short alignment)
{
    int total = elementCount * elementSize;
    void *mem = memoryOperation(0, total, alignment);
    if (mem != 0 && total != 0) {
        int flags = _poolOptionFlags;
        if (hasPoolOption(flags, kFillMemory) || !hasPoolOption(flags, kZeroMemory)) {
            memset(mem, 0, total);
        }
    }
    return mem;
}

void *igPageMemoryPool::realloc(void *ptr, unsigned int newSize)
{
    return memoryOperation(ptr, newSize, 0);
}

void *igPageMemoryPool::reallocAligned(void *ptr, unsigned int newSize, unsigned short newAlignment)
{
    return memoryOperation(ptr, newSize, newAlignment);
}

igResult igPageMemoryPool::gangAlloc(int n, unsigned int *size, void **array)
{
    return g_resultFailure;
}

igResult igPageMemoryPool::gangAllocAligned(int n, unsigned int *size, void **array, unsigned short *alignment)
{
    return g_resultFailure;
}

void igPageMemoryPool::gangFree(unsigned int n, void **array)
{
}

void igPageMemoryPool::free(void *mem)
{
    memoryOperation(mem, -1, 0);
}

bool igPageMemoryPool::contains(const void *mem) const
{
    return getPageState((void *)mem);
}

bool igPageMemoryPool::implementsGetMemorySize() const
{
    return true;
}

unsigned int igPageMemoryPool::getMemorySize(const void *mem) const
{
    return getBlockSize((void *)mem);
}

void igPageMemoryPool::setPoolOptionFlags(int flags)
{
    _poolOptionFlags = flags;
}

igEventTracker *igPageMemoryPool::getEventTracker()
{
    return _eventTracker;
}

void igPageMemoryPool::setEventTracker(igEventTracker *eventTracker)
{
    if (eventTracker == 0 || eventTracker->getMemoryPool() != this) {
        _eventTracker = eventTracker;
    }
}

void igPageMemoryPool::dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename)
{
}

int igPageMemoryPool::getMemoryPoolIndex()
{
    return _poolIndex;
}

void igPageMemoryPool::setMemoryPoolIndex(int index)
{
    _poolIndex = index;
}

/* The page pool's allocate / reallocate / free core: size -1 frees `oldMem`; otherwise the size is
 * rounded up to whole 4KB pages and the block (re)allocated from the system allocator, with the
 * out-of-memory hook given a chance to make room before the maximum size refuses the request. */
void *igPageMemoryPool::memoryOperation(void *oldMem, int newSize, unsigned short alignment)
{
    unsigned int blockSize = 0;
    void *result;

    if (isAssertOnMemoryOperation()) {
        IG_MEMORY_POOL_REPORT_WARNING(("igPageMemoryPool(E110): Assert-on-memory-operation is in effect and %s was requested.",
                               (newSize == -1 && oldMem == 0) ?"a deallocation" :"an allocation"));
        if (allocationFailure(newSize, kAllocationFailureMemoryOperationInhibited) == 0) {
            return 0;
        }
    }
    lock();
    if (alignment < kIGPageMemoryRegionPageSize) {
        alignment = kIGPageMemoryRegionPageSize;
    }
    for (;;) {
        if (newSize == -1) {
            result = 0;
            blockSize = oldMem != 0 ? getBlockSize(oldMem) : 0;
            if (blockSize != 0 && isFillMemory()) {
                memset(oldMem, kFreedMemoryFill, blockSize);
            }
            if (_updateStatistics) {
                updateUserStatistics(blockSize, blockSize, 0);
            }
            igPage_free(oldMem, blockSize);
            break;
        }
        if (newSize < kIGPageMemoryRegionPageSize) {
            newSize = kIGPageMemoryRegionPageSize;
        } else {
            int partial = newSize % kIGPageMemoryRegionPageSize;
            if (partial != 0) {
                newSize += kIGPageMemoryRegionPageSize - partial;
            }
        }
        if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize) {
            if (allocationFailure(newSize, kAllocationFailureMaxSizeExceeded) != 0) {
                continue;
            }
            if (isAssertOnMaxSizeReached()) {
                if (testMessageLevel(kErrorMessages) && (unsigned int)(newSize + (int)_localNetAllocated) > _maxSize) {
                    IG_MEMORY_POOL_REPORT_ERROR(("igPageMemoryPool(E101): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated));
                }
            } else {
                IG_MEMORY_POOL_REPORT_NOTIFICATION(("igPageMemoryPool::memoryOperation[%d](E91) - Operation refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, newSize, (int)_localNetAllocated, (int)_maxSize));
            }
            result = 0;
            break;
        }
        void *pages;
        if (oldMem != 0) {
            blockSize = getBlockSize(oldMem);
            if (alignment <= kIGPageMemoryRegionPageSize) {
                pages = igPage_realloc(oldMem, newSize, blockSize);
            } else {
                pages = igPage_memalign(alignment, newSize);
            }
        } else if (alignment > kIGPageMemoryRegionPageSize) {
            pages = igPage_memalign(alignment, newSize);
        } else {
            pages = igPage_malloc(newSize);
        }
        if (pages != 0) {
            if (oldMem != 0 && alignment > kIGPageMemoryRegionPageSize) {
                if (_updateStatistics) {
                    updateUserStatistics(blockSize, blockSize, 0);
                }
                igPage_free(oldMem, blockSize);
            }
            if (_updateStatistics) {
                updateUserStatistics(newSize, newSize, 1);
            }
            result = pages;
        } else {
            IG_MEMORY_POOL_REPORT_NOTIFICATION(("igPageMemoryPool::memoryOperation[%d](E94) - Operation failed on request of %d bytes\n", _poolIndex, newSize));
            result = 0;
        }
        if (result != 0 && oldMem == 0) {
            if (isFillMemory()) {
                memset(result, kNewMemoryFill, newSize);
            } else if (isZeroMemory()) {
                memset(result, 0, newSize);
            }
        }
        break;
    }
    return unlockAndReturn(result);
}

void *igPageMemoryPool::igPage_malloc(int size)
{
    void *mem;
    if (_poolOptionFlags & kPhysicalAllocator) {
        mem = igSystemMemoryManager->systemMallocPhysical(size);
    } else {
        mem = igSystemMemoryManager->systemMallocPage(size);
    }
    if (mem != 0) {
        setPageState(mem, size, true);
    }
    return mem;
}

void igPageMemoryPool::igPage_free(void *mem, int size)
{
    if (isPhysicalAllocator()) {
        igSystemMemoryManager->systemFreePhysical(mem, size);
    } else {
        igSystemMemoryManager->systemFreePage(mem, size);
    }
    if (mem != 0) {
        setPageState(mem, size, false);
    }
}

void *igPageMemoryPool::igPage_realloc(void *mem, int newSize, int oldSize)
{
    void *newMem;
    if (mem != 0 && newSize == oldSize) {
        return mem;
    }
    if (mem != 0) {
        setPageState(mem, oldSize, false);
    }
    if (_poolOptionFlags & kPhysicalAllocator) {
        newMem = igSystemMemoryManager->systemReallocPhysical(mem, newSize, oldSize);
    } else {
        newMem = igSystemMemoryManager->systemReallocPage(mem, newSize, oldSize);
    }
    if (newMem != 0) {
        setPageState(newMem, newSize, true);
    }
    return newMem;
}

void *igPageMemoryPool::igPage_memalign(int alignment, int size)
{
    void *mem;
    if (_poolOptionFlags & kPhysicalAllocator) {
        mem = igSystemMemoryManager->systemMallocPhysical(size);
    } else {
        mem = igSystemMemoryManager->systemMallocPage(size);
    }
    if (mem != 0) {
        setPageState(mem, size, true);
    }
    return mem;
}

bool igPageMemoryPool::getPageState(const void *mem) const
{
    unsigned int *bits = _regionBits[(unsigned int)mem / kIGPageMemoryRegionSizeBytes];
    if (bits == 0) {
        return false;
    }
    unsigned int page = (unsigned int)mem % kIGPageMemoryRegionSizeBytes / kIGPageMemoryRegionPageSize;
    return ((kIGPageMemoryBlockStart << (page % kIGPageMemoryRegionWordFieldCount * kIGPageMemoryBlockBitCount)) & bits[page / kIGPageMemoryRegionWordFieldCount]) != 0;
}

/* Marks the block's first page as a block start and its last as a block end, or clears both. The address space is divided
 * into regions; each has words of its own, made with its first block, with kIGPageMemoryBlockBitCount bits a page. A block
 * can end in another region than it starts in, so region, word and bit are worked out for either page. */
void igPageMemoryPool::setPageState(void *mem, int size, bool isAllocated)
{
    /* the first page */
    unsigned int word, bit;
    unsigned int *bits = _regionBits[(unsigned int)mem / kIGPageMemoryRegionSizeBytes];
    unsigned int page = (unsigned int)mem % kIGPageMemoryRegionSizeBytes / kIGPageMemoryRegionPageSize;
    word = page / kIGPageMemoryRegionWordFieldCount;
    bit = kIGPageMemoryBlockStart << (page % kIGPageMemoryRegionWordFieldCount * kIGPageMemoryBlockBitCount);
    if (bits == 0) {
        bits = (unsigned int *)getMemoryPool()->calloc(kIGPageMemoryRegionBitBufferSize, sizeof(unsigned int));
        _regionBits[(unsigned int)mem / kIGPageMemoryRegionSizeBytes] = bits;
    }
    if (isAllocated) {
        bits[word] |= bit;
    } else {
        bits[word] &= ~bit;
    }
    /* the last page, the one with the block's last byte */
    if (size > 0) {
        size -= 1;
    }
    mem = (char *)mem + size;
    {
        unsigned int **regions = _regionBits;
        unsigned int **region = regions + (unsigned int)mem / kIGPageMemoryRegionSizeBytes;
        unsigned int *bits = *region;
        unsigned int page = (unsigned int)mem % kIGPageMemoryRegionSizeBytes / kIGPageMemoryRegionPageSize;
        unsigned int word = page / kIGPageMemoryRegionWordFieldCount;
        unsigned int bit = kIGPageMemoryBlockEnd << (page % kIGPageMemoryRegionWordFieldCount * kIGPageMemoryBlockBitCount);
        if (bits == 0) {
            bits = (unsigned int *)getMemoryPool()->calloc(kIGPageMemoryRegionBitBufferSize, sizeof(unsigned int));
            *region = bits;
        }
        if (isAllocated) {
            bits[word] |= bit;
        } else {
            bits[word] &= ~bit;
        }
    }
}

/* The size of the block that starts at `mem`, or 0 when none does: its pages up to the next one marked as a last page. */
unsigned int igPageMemoryPool::getBlockSize(const void *mem) const
{
    unsigned int region = (unsigned int)mem / kIGPageMemoryRegionSizeBytes;
    unsigned int *bits = _regionBits[region];
    unsigned int size = kIGPageMemoryRegionPageSize;
    unsigned int field;
    if (bits == 0) {
        return 0;
    }
    unsigned int page = (unsigned int)mem % kIGPageMemoryRegionSizeBytes / kIGPageMemoryRegionPageSize;
    field = page % kIGPageMemoryRegionWordFieldCount;
    unsigned int word = page / kIGPageMemoryRegionWordFieldCount;
    unsigned int end = kIGPageMemoryBlockEnd << (field * kIGPageMemoryBlockBitCount);
    if (((kIGPageMemoryBlockStart << (field * kIGPageMemoryBlockBitCount)) & bits[word]) == 0) {
        return 0;
    }
    if ((bits[word] & kIGPageMemoryBlockEndWordMask) != 0) {
        for (; end != 0; end <<= kIGPageMemoryBlockBitCount) {
            if (end & bits[word]) {
                return size;
            }
            size += kIGPageMemoryRegionPageSize;
        }
    } else {
        size += (kIGPageMemoryRegionWordFieldCount - field) * kIGPageMemoryRegionPageSize;
    }
    for (;;) {
        word++;
        if (word >= kIGPageMemoryRegionBitBufferSize) {
            region++;
            if (region >= kIGPageMemoryRegionCount) {
                return 0;
            }
            word = 0;
            bits = _regionBits[region];
            if (bits == 0) {
                return 0;
            }
        }
        if ((bits[word] & kIGPageMemoryBlockEndWordMask) != 0) {
            for (end = kIGPageMemoryBlockEnd; end != 0; end <<= kIGPageMemoryBlockBitCount) {
                if (end & bits[word]) {
                    return size;
                }
                size += kIGPageMemoryRegionPageSize;
            }
            IG_MEMORY_POOL_REPORT_ERROR(("igPageMemoryPool::getBlockSize - Should not be reached."));
        } else {
            size += kIGPageMemoryRegionWordFieldCount * kIGPageMemoryRegionPageSize;
        }
    }
}

void igPageMemoryPool::displayOutstandingAllocations()
{
    for (int region = 0; region < kIGPageMemoryRegionCount; region++) {
        unsigned int *bits = _regionBits[region];
        if (bits != 0) {
            for (unsigned int word = 0; word < kIGPageMemoryRegionBitBufferSize; word++, bits++) {
                if (*bits != 0) {
                    /* A bug of the original: it counts bits, two a page, as pages, so the addresses run ahead */
                    for (unsigned int bit = 0; bit < 32; bit++) {
                        if (*bits & (1 << bit)) {
                            int address = region * kIGPageMemoryRegionSizeBytes + word * (32 * kIGPageMemoryRegionPageSize) + bit * kIGPageMemoryRegionPageSize;
                            IG_PRINTF(("    Outstanding allocation at 0x%08x size %d\n", address, getBlockSize((void *)address)));
                        }
                    }
                }
            }
        }
    }
}

void igPageMemoryPool::displayPoolStatistics(const char *label)
{
    igMemoryPool::displayPoolStatistics(label);
}

void igPageMemoryPool::loadPoolMemoryMap(igPointerList *memoryMap)
{
    igMemoryPool::loadPoolMemoryMap(memoryMap);
}
}
}
