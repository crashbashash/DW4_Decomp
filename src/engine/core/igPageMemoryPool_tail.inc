namespace Gap {
namespace Core {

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

void igPageMemoryPool::constructFields(int flag)
{
    igObject::constructFields(flag);
}

void igPageMemoryPool::destructFields()
{
    igMemoryPool *pool = getMemoryPool();
    for (int i = 0; i < 32; i++) {
        if (_regionBits[i] != 0) {
            pool->free(_regionBits[i]);
            _regionBits[i] = 0;
        }
    }
    igObject::destructFields();
}

void igPageMemoryPool::resetFields(int flag)
{
    igObject::resetFields(flag);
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
        int level = _messageLevel;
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
    int i;
    clearLocalStatistics();
    pool = getMemoryPool();
    i = 0;
    do {
        unsigned int **region = &_regionBits[i];
        unsigned int *bits = *region;
        if (bits != 0) {
            pool->free(bits);
            *region = 0;
        }
        i++;
    } while (i < 32);
}


void igPageMemoryPool::deactivate()
{
    int r;
    if (_isActive != 0) {
        if ((int)_localNetAllocated != 0) {
            if (_messageLevel >= 3) {
                IG_REPORT_ALWAYS(NOTICE, ("igPageMemoryPool[%d](E84) being reset with outstanding memory blocks of %d bytes.\n", _poolIndex, (int)_localNetAllocated));
            }
            displayOutstandingAllocations();
        } else {
            if (_localNetAllocationCount != 0) {
                if (_messageLevel >= 3) {
                    IG_REPORT_ALWAYS(NOTICE, ("igPageMemoryPool[%d](E85) being reset with %d outstanding allocations.\n", _poolIndex, (int)_localNetAllocationCount));
                }
                displayOutstandingAllocations();
            }
        }
        _isActive = 0;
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
    return 0;
}

bool igPageMemoryPool::usesRawMemory() const
{
    return 1;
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
    return PAGE_POOL_ALIGNMENT;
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
    void *p = memoryOperation(0, total, 0);
    if (p != 0) {
        if (total != 0) {
            if (isFillMemory() || !isZeroMemory()) {
                memset(p, 0, total);
            }
        }
    }
    return p;
}

void *igPageMemoryPool::callocAligned(int elementCount, int elementSize, unsigned short alignment)
{
    int total = elementCount * elementSize;
    void *r = memoryOperation(0, total, alignment);
    if (r != 0) {
        if (total != 0) {
            unsigned f = _poolOptionFlags;
            if (((f & 1) ? 1 : 0) || !((f & 2) ? 1 : 0)) {
                memset(r, 0, total);
            }
        }
    }
    return r;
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
    return 1;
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
    if (eventTracker == 0 || ((igObject *)eventTracker)->getMemoryPool() != this) {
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


/* The page pool's allocate / reallocate / free core: size -1 frees `block`; otherwise the size is
 * rounded up to whole 4KB pages and the block (re)allocated from the system allocator, with the
 * out-of-memory hook given a chance to make room before the maximum size refuses the request. */
void *igPageMemoryPool::memoryOperation(void *oldMem, int newSize, unsigned short alignment)
{
    unsigned int blockSize = 0;
    void *result;
    void *pages;
    int r;

    if (isAssertOnMemoryOperation()) {
        if (_messageLevel >= 2) {
            IG_REPORT_ALWAYS(NOTICE, ("igPageMemoryPool(E110): Assert-on-memory-operation is in effect and %s was requested.",
                               (newSize == -1 && oldMem == 0) ?"a deallocation" :"an allocation"));
        }
        if (allocationFailure(newSize, 4) == 0) {
            return 0;
        }
    }
    lock();
    if (alignment < 4096) {
        alignment = 4096;
    }
    for (;;) {
        if (newSize == -1) {
            result = 0;
            blockSize = oldMem != 0 ? getBlockSize(oldMem) : 0;
            if (blockSize != 0 && isFillMemory()) {
                memset(oldMem, 0xFD, blockSize);
            }
            if (_updateStatistics) {
                updateUserStatistics(blockSize, blockSize, 0);
            }
            igPage_free(oldMem, blockSize);
            break;
        }
        if (newSize < 4096) {
            newSize = 4096;
        } else {
            int partial = newSize % 4096;
            if (partial != 0) {
                newSize += 4096 - partial;
            }
        }
        if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize) {
            if (allocationFailure(newSize, 1) != 0) {
                continue;
            }
            if (isAssertOnMaxSizeReached()) {
                if (_messageLevel > 0) {
                    if ((unsigned int)(newSize + (int)_localNetAllocated) > _maxSize && _messageLevel > 0) {
                        Memory_PrintPoolStatistics(0, (void *)this);
                        IG_REPORT_ALWAYS(NOTICE, ("igPageMemoryPool(E101): Maximum memory size limit of %d bytes reached.  %d bytes already allocated.", (int)_maxSize, (int)_localNetAllocated));
                    }
                }
            } else if (_messageLevel >= 3) {
     IG_REPORT_ALWAYS(NOTICE, ("igPageMemoryPool::memoryOperation[%d](E91) - Operation refused request of %d bytes\nPool has already allocated %u bytes of maximum %u bytes\n", _poolIndex, newSize, (int)_localNetAllocated, (int)_maxSize));
 }
            result = 0;
            break;
        }
        if (oldMem != 0) {
            blockSize = getBlockSize(oldMem);
            if (alignment <= 4096) {
                pages = igPage_realloc(oldMem, newSize, blockSize);
            } else {
                pages = igPage_memalign(alignment, newSize);
            }
        } else if (alignment > 4096) {
            pages = igPage_memalign(alignment, newSize);
        } else {
            pages = igPage_malloc(newSize);
        }
        if (pages != 0) {
            if (oldMem != 0 && alignment > 4096) {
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
            if (_messageLevel >= 3) {
                IG_REPORT_ALWAYS(NOTICE, ("igPageMemoryPool::memoryOperation[%d](E94) - Operation failed on request of %d bytes\n", _poolIndex, newSize));
            }
            result = 0;
        }
        if (result != 0 && oldMem == 0) {
            if (isFillMemory()) {
                memset(result, 0xCD, newSize);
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
        mem = g_activeSystemAllocator->AllocateAligned(size);
    } else {
        mem = g_activeSystemAllocator->AllocateSized(size);
    }
    if (mem != 0) {
        setPageState(mem, size, true);
    }
    return mem;
}

void igPageMemoryPool::igPage_free(void *mem, int size)
{
    if (isPhysicalAllocator()) {
        g_activeSystemAllocator->FreeAligned(mem, size);
    } else {
        g_activeSystemAllocator->FreeSized(mem, size);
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
        newMem = g_activeSystemAllocator->ReallocateAligned(mem, newSize, oldSize);
    } else {
        newMem = g_activeSystemAllocator->ReallocateSized(mem, newSize, oldSize);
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
        mem = g_activeSystemAllocator->AllocateAligned(size);
    } else {
        mem = g_activeSystemAllocator->AllocateSized(size);
    }
    if (mem != 0) {
        setPageState(mem, size, true);
    }
    return mem;
}

bool igPageMemoryPool::getPageState(const void *mem) const
{
    unsigned int *t;
    unsigned int v;
    t = _regionBits[(unsigned int)mem >> 27];
    if (t == 0) return 0;
    v = ((unsigned int)mem & 0x7ffffff) >> 12;
    return ((1 << ((v & 0xF) * 2)) & t[v >> 4]) != 0;
}

/* Marks the block's first page as a block start and its last as a block end (the region's bits come with its first
 * block), or clears both. */
void igPageMemoryPool::setPageState(void *mem, int size, bool isAllocated)
{
    {
        unsigned int word, bit;
        unsigned int *bits;
        unsigned int page;
        bits = _regionBits[(unsigned int)mem >> 27];
        page = ((unsigned int)mem & 0x7ffffff) >> 12;
        word = page >> 4;
        bit = 1 << ((page & 0xF) * 2);
        if (bits == 0) {
            bits = (unsigned int *)getMemoryPool()->calloc(0x800, 4);
            _regionBits[(unsigned int)mem >> 27] = bits;
        }
        if (isAllocated) {
            bits[word] |= bit;
        } else {
            bits[word] &= ~bit;
        }
    }
    if (size > 0) {
        size -= 1;
    }
    mem = (char *)mem + size;
    {
        unsigned int *bits;
        unsigned int page;
        unsigned int **region;
        unsigned int word;
        unsigned int bit;
        region = (unsigned int **)(char *)_regionBits + ((unsigned int)mem >> 27); /* the char * conversion keeps retail's addu operand order */
        bits = *region;
        page = ((unsigned int)mem & 0x7ffffff) >> 12;
        word = page >> 4;
        bit = 2 << ((page & 0xF) * 2);
        if (bits == 0) {
            bits = (unsigned int *)getMemoryPool()->calloc(0x800, 4);
            *region = bits;
        }
        if (isAllocated) {
            bits[word] |= bit;
        } else {
            bits[word] &= ~bit;
        }
    }
}


/* Size of the block that starts at `block`, 0 when no block starts there. A table word holds two
 * bits per page, "first page of a block" (even bits) and "last page of a block" (odd bits,
 * 0xAAAAAAAA); the size is counted page by page up to the first last-page bit. */
unsigned int igPageMemoryPool::getBlockSize(const void *mem) const
{
    unsigned slot = (unsigned)mem >> 27;
    unsigned *tbl = _regionBits[slot];
    unsigned size = 4096;
    unsigned page;
    unsigned bit;
    unsigned end;
    unsigned word;
    unsigned mask;
    if (tbl == 0) {
        return 0;
    }
    page = ((unsigned)mem & 0x7ffffff) >> 12;
    bit = page & 15;
    word = page >> 4;
    end = 2 << (bit * 2);
    if (((1 << (bit * 2)) & tbl[word]) == 0) {
        return 0;
    }
    if ((tbl[word] & 0xAAAAAAAA) != 0) {
        for (; end != 0; end <<= 2) {
            if (end & tbl[word]) {
                return size;
            }
            size += 4096;
        }
    } else {
        size += (16 - bit) << 12;
    }
    for (;;) {
        word++;
        if (word >= 2048) {
            slot++;
            if (slot >= 32) {
                return 0;
            }
            word = 0;
            tbl = _regionBits[slot];
            if (tbl == 0) {
                return 0;
            }
        }
        if ((tbl[word] & 0xAAAAAAAA) != 0) {
            for (mask = 2; mask != 0; mask <<= 2) {
                if (mask & tbl[word]) {
                    return size;
                }
                size += 4096;
            }
            if (_messageLevel >= 1) {
                Memory_PrintPoolStatistics(0, (void *)this);
                IG_REPORT_ALWAYS(NOTICE, ("igPageMemoryPool::getBlockSize - Should not be reached."));
            }
        } else {
            size += 0x10000;
        }
    }
}

void igPageMemoryPool::displayOutstandingAllocations()
{
    int table;
    unsigned int *bits;
    unsigned int word;
    unsigned int page;
    int address;
    int tableBase;

    table = 0;
    do {
        bits = _regionBits[table];
        word = 0;
        if (bits != 0) {
            tableBase = table << 27;
            do {
                if (*bits != 0) {
                    page = 0;
                    do {
                        if (*bits & (1 << page)) {
                            address = (page << 12) + (tableBase + (word << 17));
                            igReport_Printf("    Outstanding allocation at 0x%08x size %d\n", address, getBlockSize((void *)address));
                            igReport_Flush();
                        }
                        page++;
                    } while (page < 32U);
                }
                word++;
                bits++;
            } while (word < 0x800U);
        }
        table++;
    } while (table < 32);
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

