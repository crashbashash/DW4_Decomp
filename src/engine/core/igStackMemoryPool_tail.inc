namespace Gap {
namespace Core {

igResult igStackMemoryPool::configureFromInfo(igMemoryPoolInfo *memoryPoolInfo)
{
    igResult result = igMemoryPool::configureFromInfo(memoryPoolInfo);
    return result;
}

/* The blocks grow up from the start of the raw memory, their sizes down from its end. */
void igStackMemoryPool::activate()
{
    unsigned int memory = (unsigned int)_rawMemory;
    if (memory != 0) {
        _stackPtr = memory;
        _nextInt = (int)((unsigned long long)_stackPtr + _totalSize + 0xFFFFFFFFFFFFFFFCULL);
        _nextInt = _nextInt - (_nextInt & 3);
        _isActive = true;
    }
}

void igStackMemoryPool::reset()
{
    _stackPtr = (unsigned int)_rawMemory;
    _nextInt = (int)(_stackPtr + _totalSize + (long long)(unsigned __int128)(unsigned long long)-4LL);
    _nextInt = _nextInt - (_nextInt & 3);
}

void igStackMemoryPool::deactivate()
{
    reset();
    _isActive = false;
}

bool igStackMemoryPool::isActive() const
{
    return _isActive;
}

igResult igStackMemoryPool::setPoolSize(long long bytes)
{
    return g_resultFailure;
}

long long igStackMemoryPool::getPoolSize() const
{
    return _totalSize;
}

igResult igStackMemoryPool::setAlignment(unsigned short bytes)
{
    _alignment = bytes;
    return g_resultSuccess;
}

unsigned short igStackMemoryPool::getAlignment() const
{
    return _alignment;
}

igResult igStackMemoryPool::setElementSize(unsigned int bytes)
{
    _elementSize = bytes;
    return g_resultSuccess;
}

unsigned int igStackMemoryPool::getElementSize() const
{
    return _elementSize;
}

igResult igStackMemoryPool::setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory)
{
    if (!_isActive) {
        _rawMemory = rawMemory;
        _totalSize = bytes;
        _isAlchemyMemory = isAlchemyMemory;
        return g_resultSuccess;
    }
    return g_resultFailure;
}

void *igStackMemoryPool::getRawMemoryForPool() const
{
    return _rawMemory;
}

long long igStackMemoryPool::getMaxSize() const
{
    return _totalSize;
}

long long igStackMemoryPool::getLargestAvailableAllocationSize() const
{
    long long r = (long long)_nextInt - (long long)_stackPtr;
    if (r > 0) return r;
    return 0;
}

long long igStackMemoryPool::getTotalAllocatedSize() const
{
    unsigned int memory;
    long long total = 0;
    StackBlockRecord *record;
    unsigned int start;
    if (!_isActive) {
        return 0;
    }
    memory = _stackPtr;
    record = (StackBlockRecord *)_nextInt + 1;
    start = (unsigned int)_rawMemory;
    while (memory != start) {
        unsigned int blockSize = record->size;
        record++;
        total += blockSize;
        memory -= blockSize;
    }
    return total;
}

long long igStackMemoryPool::getTotalAllocatedSizeWithOverhead() const
{
    return _totalSize - getTotalFreeSize();
}

long long igStackMemoryPool::getTotalFreeSize() const
{
    long long r = (long long)_nextInt - (long long)_stackPtr;
    if (r > 0) return r;
    return 0;
}

void *igStackMemoryPool::allocElement()
{
    int total, padding, mask;
    int mem;
    unsigned short alignment;
    int size;
    if (!_isActive) {
        return 0;
    }
    size = _elementSize;
    if (size == 0) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }
    alignment = _alignment;
    mask = alignment - 1;
    padding = (alignment - ((int)_stackPtr & mask)) & mask;
    total = size + padding;
    if ((int)_nextInt - (int)_stackPtr < total) {
        return 0;
    }
    mem = (int)_stackPtr + padding;
    _stackPtr += total;
    *(int *)_nextInt = total;
    _nextInt -= 4;
    return (void *)mem;
}

void *igStackMemoryPool::malloc(unsigned int size)
{
    int total, padding, mask;
    int mem;
    unsigned short alignment;
    if (size == 0) {
        return 0;
    }
    alignment = _alignment;
    mask = alignment - 1;
    mem = _stackPtr;
    padding = mask & (alignment - (mem & mask));
    total = size + padding;
    if ((int)_nextInt - mem < total) {
        return 0;
    }
    _stackPtr = mem + total;
    *(int *)_nextInt = total;
    _nextInt -= 4;
    return (void *)(mem + padding);
}

void *igStackMemoryPool::mallocAligned(unsigned int size, unsigned short alignment)
{
    int total, padding, mask, mem;
    unsigned short align;
    unsigned short poolAlignment;
    if (size == 0) {
        size = 1;
    }
    poolAlignment = _alignment;
    if (size == 0) {
        return 0;
    }
    alignment = (alignment > poolAlignment) ? alignment : poolAlignment;
    align = alignment;
    mask = align - 1;
    padding = (align - ((int)_stackPtr & mask)) & mask;
    total = size + padding;
    if ((int)_nextInt - (int)_stackPtr < total) {
        return 0;
    }
    mem = (int)_stackPtr + padding;
    _stackPtr += total;
    *(int *)_nextInt = total;
    _nextInt -= 4;
    return (void *)mem;
}

void *igStackMemoryPool::calloc(int elementCount, int elementSize)
{
    int size = elementCount * elementSize;
    if (size == 0) {
        size = 1;
    }
    if (size == 0) {
        return 0;
    } else {
        void *mem;
        int padding;
        int mask;
        int total;
        unsigned short alignment = _alignment;
        mask = alignment - 1;
        padding = (alignment - ((int)_stackPtr & mask)) & mask;
        total = size + padding;
        if ((int)_nextInt - (int)_stackPtr < total) {
            return 0;
        }
        mem = (void *)((int)_stackPtr + padding);
        _stackPtr += total;
        *(int *)_nextInt = total;
        _nextInt -= 4;
        memset(mem, 0, size);
        return mem;
    }
}

void *igStackMemoryPool::callocAligned(int elementCount, int elementSize, unsigned short alignment)
{
    int size = elementCount * elementSize;
    unsigned short poolAlignment;
    if (size == 0) {
        size = 1;
    }
    poolAlignment = _alignment;
    if (size == 0) {
        return 0;
    } else {
        void *mem;
        int padding;
        int mask;
        int total;
        unsigned short align;
        alignment = (alignment > poolAlignment) ? alignment : poolAlignment;
        align = alignment;
        mask = align - 1;
        padding = (align - ((int)_stackPtr & mask)) & mask;
        total = size + padding;
        if ((int)_nextInt - (int)_stackPtr < total) {
            return 0;
        }
        mem = (void *)((int)_stackPtr + padding);
        _stackPtr += total;
        *(int *)_nextInt = total;
        _nextInt -= 4;
        memset(mem, 0, size);
        return mem;
    }
}

void *igStackMemoryPool::realloc(void *ptr, unsigned int newSize)
{
    void *mem;
    if (newSize != 0) {
        mem = malloc(newSize);
    } else {
        mem = 0;
    }
    if (ptr != 0) {
        if (mem != 0) {
            unsigned int size = getMemorySize(ptr);
            unsigned int copied = (size < newSize) ? size : newSize;
            if (mem != 0) {
                memcpy(mem, ptr, copied);
            }
        }
        free(ptr);
    }
    return mem;
}

void *igStackMemoryPool::reallocAligned(void *ptr, unsigned int newSize, unsigned short newAlignment)
{
    void *mem;
    if (newSize != 0) {
        mem = mallocAligned(newSize, newAlignment);
    } else {
        mem = 0;
    }
    if (ptr != 0) {
        if (mem != 0) {
            unsigned int size = getMemorySize(ptr);
            unsigned int copied = (size < newSize) ? size : newSize;
            if (mem != 0) {
                memcpy(mem, ptr, copied);
            }
        }
        free(ptr);
    }
    return mem;
}

static inline unsigned short largerAlignment(const igStackMemoryPool *pool, unsigned short alignment)
{
    return alignment > pool->_alignment ? alignment : pool->_alignment;
}

/* Allocates `n` blocks at once. Three attempts: the worst-case total (every block padded by a
 * full alignment) fits, so each block is carved off the pool directly; the total without padding
 * fits, so the blocks are laid out against a local copy of the top and committed only if all of
 * them fit; otherwise every result is cleared. One index serves all four loops (its later uses
 * are numbered after every other local), and the pool's top is read from the pool where it is
 * used: the second attempt reads the unmoved top for each block, as retail does. */
igResult igStackMemoryPool::gangAlloc(int n, unsigned int *size, void **array)
{
    unsigned int i;
    unsigned int total = 0;
    for (i = 0; i < (unsigned short)n; i++) {
        total += size[i];
    }
    unsigned int mask = _alignment - 1;
    total += (mask + 4) * (unsigned short)n;
    unsigned int available = _nextInt + 4 - _stackPtr;
    if (total <= available) {
        unsigned int *end = (unsigned int *)_nextInt;
        for (i = 0; i < (unsigned short)n; i++) {
            unsigned int padding = mask & (_alignment - (_stackPtr & mask));
            unsigned int blockSize = padding + size[i];
            array[i] = (void *)(_stackPtr + padding);
            _stackPtr += blockSize;
            *end = blockSize;
            end--;
        }
        _nextInt = (unsigned int)end;
        return g_resultSuccess;
    }
    if (total - mask * (unsigned short)n <= available) {
        unsigned int *end = (unsigned int *)_nextInt;
        unsigned int top = _stackPtr;
        for (i = 0; i < (unsigned short)n; i++) {
            unsigned int padding = mask & (_alignment - (_stackPtr & mask));
            unsigned int blockSize = padding + size[i];
            if ((unsigned int)end - top < blockSize) {
                break;
            }
            array[i] = (void *)(_stackPtr + padding);
            top += blockSize;
            *end = blockSize;
            end--;
        }
        if (i == (unsigned short)n) {
            _stackPtr = top;
            _nextInt = (unsigned int)end;
            return g_resultSuccess;
        }
    }
    for (i = 0; i < (unsigned short)n; i++) {
        array[i] = 0;
    }
    return g_resultFailure;
}

igResult igStackMemoryPool::gangAllocAligned(int n, unsigned int *size, void **array, unsigned short *alignment)
{
    unsigned int i;
    unsigned int total = 0;
    unsigned int paddings = 0;
    for (i = 0; i < (unsigned short)n; i++) {
        total += size[i];
        paddings += largerAlignment(this, alignment[i]);
    }
    paddings -= (unsigned short)n;
    total += paddings + (unsigned short)n * 4;
    unsigned int available = _nextInt + 4 - _stackPtr;
    if (total <= available) {
        unsigned int *end = (unsigned int *)_nextInt;
        for (i = 0; i < (unsigned short)n; i++) {
            unsigned int align = largerAlignment(this, alignment[i]);
            unsigned int mask = align - 1;
            unsigned int padding = mask & (align - (_stackPtr & mask));
            unsigned int blockSize = padding + size[i];
            array[i] = (void *)(_stackPtr + padding);
            _stackPtr += blockSize;
            *end = blockSize;
            end--;
        }
        _nextInt = (unsigned int)end;
        return g_resultSuccess;
    }
    if (total - paddings <= available) {
        unsigned int *end = (unsigned int *)_nextInt;
        unsigned int top = _stackPtr;
        for (i = 0; i < (unsigned short)n; i++) {
            unsigned int align = largerAlignment(this, alignment[i]);
            unsigned int mask = align - 1;
            unsigned int padding = mask & (align - (_stackPtr & mask));
            unsigned int blockSize = padding + size[i];
            if ((unsigned int)end - top < blockSize) {
                break;
            }
            array[i] = (void *)(_stackPtr + padding);
            top += blockSize;
            *end = blockSize;
            end--;
        }
        if (i == (unsigned short)n) {
            _stackPtr = top;
            _nextInt = (unsigned int)end;
            return g_resultSuccess;
        }
    }
    for (i = 0; i < (unsigned short)n; i++) {
        array[i] = 0;
    }
    return g_resultFailure;
}

unsigned int igStackMemoryPool::getMemorySize(const void *mem) const
{
    StackBlockRecord *record;
    unsigned int start;
    unsigned int blockSize;
    if (!contains(mem)) {
        return 0;
    }
    record = (StackBlockRecord *)_nextInt + 1;
    blockSize = record->size;
    start = _stackPtr - blockSize;
    while (start > (unsigned int)mem) {
        record++;
        blockSize = record->size;
        start -= blockSize;
    }
    return blockSize - ((unsigned int)mem - start);
}

bool igStackMemoryPool::contains(const void *mem) const
{
    bool contained = false;
    if ((unsigned int)mem >= (unsigned int)_rawMemory) {
        if ((unsigned long long)(unsigned int)mem < (unsigned long long)(unsigned int)_rawMemory + _totalSize) {
            contained = true;
        }
    }
    return contained;
}

void igStackMemoryPool::gangFree(unsigned int n, void **array)
{
    unsigned int last;
    unsigned int *end;
    unsigned int top;
    unsigned int start;
    unsigned int *size;
    unsigned int i;
    end = (unsigned int *)_nextInt;
    last = (unsigned int)array[n - 1];
    top = _stackPtr;
    start = top - end[1];
    size = end + 1;
    if (!(start > last)) {
        _stackPtr = start;
        for (i = 0; i < n - 1; i++) {
            size++;
            _stackPtr = _stackPtr - (*size & 0x7fffffff);
        }
        while (_stackPtr != (unsigned int)_rawMemory && (*size & 0x80000000)) {
            _stackPtr = _stackPtr - (*size & 0x7fffffff);
            size++;
        }
        _nextInt = (unsigned int)(size - 1);
        return;
    }
    size++;
    start = start - (*size & 0x7fffffff);
    while (start > last) {
        size++;
        start = start - (*size & 0x7fffffff);
    }
    for (i = 0; i < n; i++) {
        *size = *size | 0x80000000;
        size++;
    }
}

/* A freed top block gives its memory back, with every block below it already marked free (bit 31 of its size);
 * any other block is only marked. */
void igStackMemoryPool::free(void *mem)
{
    unsigned int *size;
    unsigned int start;
    unsigned int top;
    unsigned int topSize;
    if (mem != 0 && contains(mem)) {
        size = (unsigned int *)_nextInt + 1;
        top = _stackPtr;
        topSize = *size;
        start = top - topSize;
        if (!(start > (unsigned int)mem)) {
            size++;
            _stackPtr = top - (topSize & 0x7fffffff);
            while (_stackPtr != (unsigned int)_rawMemory && (*size & 0x80000000)) {
                _stackPtr = _stackPtr - (*size & 0x7fffffff);
                size++;
            }
            _nextInt = (unsigned int)(size - 1);
            return;
        }
        size++;
        start = start - (*size & 0x7fffffff);
        while (start > (unsigned int)mem) {
            size++;
            start = start - (*size & 0x7fffffff);
        }
        *size = *size | 0x80000000;
    }
}

igEventTracker *igStackMemoryPool::getEventTracker()
{
    return _eventTracker;
}

void igStackMemoryPool::setEventTracker(igEventTracker *eventTracker)
{
    if (eventTracker == 0 || ((igObject *)eventTracker)->getMemoryPool() != this) {
        _eventTracker = eventTracker;
    }
}

void igStackMemoryPool::dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename)
{
    Memory_DumpMemory(bytesPerGrouping, groupingsPerLine, digitsOfAddr, (unsigned int)_rawMemory, (long long)(_stackPtr - (unsigned int)_rawMemory), filename);
}

int igStackMemoryPool::getMemoryPoolIndex()
{
    return _poolIndex;
}

void igStackMemoryPool::setMemoryPoolIndex(int index)
{
    _poolIndex = index;
}

void igStackMemoryPool::loadPoolMemoryMap(igPointerList *memoryMap)
{
    DumpRegion *region;
    DumpRegion *created;

    if (isActive()) {
        created = DumpRegion_Allocate(sizeof(DumpRegion));
        if (created != 0) {
            created = DumpRegion_Init(created);
        }
        region = created;
        created->start = (unsigned int)_rawMemory;
        region->size = _totalSize;
        DumpRegion_SetAnnotation(region, "Pool igStackMemoryPool");
        DumpRegion_SetPoolName(region, (const char *)Memory_GetPoolName((int)this));
        List_InsertWords((::igDataList *)memoryMap, List_LowerBound((::igDataList *)memoryMap, &region, (Cmp)DumpRegion_CompareStart), 1, &region);
    }
}
}
}
