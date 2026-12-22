namespace Gap {
namespace Core {

/* A block's size is a word that grows down from the end of the memory; _nextInt is where the next one goes. The size
 * covers the padding before the block, and the top bit marks a block that was freed below others. */
enum { kFreedBlock = 0x80000000, kBlockSizeMask = 0x7fffffff };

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
        _nextInt = _stackPtr + _totalSize - 4;
        _nextInt = _nextInt - (_nextInt & 3);
        _isActive = true;
    }
}

void igStackMemoryPool::reset()
{
    _stackPtr = (unsigned int)_rawMemory;
    _nextInt = _stackPtr + _totalSize - 4;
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
    long long available = (long long)_nextInt - (long long)_stackPtr;
    return available > 0 ? available : 0;
}

/* The sum of all block sizes, freed blocks below others included. It goes down from the top block, whose size is the
 * last one written, to the start of the memory. */
long long igStackMemoryPool::getTotalAllocatedSize() const
{
    long long total = 0;
    if (!_isActive) {
        return 0;
    }
    unsigned int memory = _stackPtr;
    unsigned int *size = &((unsigned int *)_nextInt)[1];
    unsigned int start = (unsigned int)_rawMemory;
    while (memory != start) {
        unsigned int blockSize = *size & kBlockSizeMask;
        size++;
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
    long long available = (long long)_nextInt - (long long)_stackPtr;
    return available > 0 ? available : 0;
}

void *igStackMemoryPool::allocElement()
{
    int total, padding, mask;
    if (!_isActive) {
        return 0;
    }
    int size = _elementSize;
    if (size == 0) {
        return 0;
    }
    /* matching construct: the size is tested twice. The allocating functions repeat one body; as calls of malloc, or of one
     * inline function, each takes other registers */
    if (size == 0) {
        return 0;
    }
    unsigned short alignment = _alignment;
    mask = alignment - 1;
    padding = (alignment - ((int)_stackPtr & mask)) & mask;
    total = size + padding;
    if ((int)(_nextInt - _stackPtr) < total) {
        return 0;
    }
    int mem = _stackPtr + padding;
    _stackPtr += total;
    *(unsigned int *)_nextInt = total;
    _nextInt -= 4;
    return (void *)mem;
}

void *igStackMemoryPool::malloc(unsigned int size)
{
    int total, padding, mask;
    if (size == 0) {
        return 0;
    }
    unsigned short alignment = _alignment;
    mask = alignment - 1;
    int mem = _stackPtr;
    padding = mask & (alignment - (mem & mask));
    total = size + padding;
    if ((int)_nextInt - mem < total) {
        return 0;
    }
    _stackPtr = mem + total;
    *(unsigned int *)_nextInt = total;
    _nextInt -= 4;
    return (void *)(mem + padding);
}

void *igStackMemoryPool::mallocAligned(unsigned int size, unsigned short alignment)
{
    int total, padding, mask;
    if (size == 0) {
        size = 1;
    }
    unsigned short poolAlignment = _alignment;
    if (size == 0) {
        return 0;
    }
    alignment = alignment > poolAlignment ? alignment : poolAlignment;
    unsigned short align = alignment;
    mask = align - 1;
    padding = (align - ((int)_stackPtr & mask)) & mask;
    total = size + padding;
    if ((int)_nextInt - (int)_stackPtr < total) {
        return 0;
    }
    void *mem = (void *)(_stackPtr + padding);
    _stackPtr += total;
    *(unsigned int *)_nextInt = total;
    _nextInt -= 4;
    return mem;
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
        unsigned short alignment = _alignment;
        int mask = alignment - 1;
        int padding = (alignment - (_stackPtr & mask)) & mask;
        int total = size + padding;
        if ((int)(_nextInt - _stackPtr) < total) {
            return 0;
        }
        void *mem = (void *)(_stackPtr + padding);
        _stackPtr += total;
        *(unsigned int *)_nextInt = total;
        _nextInt -= 4;
        memset(mem, 0, size);
        return mem;
    }
}

void *igStackMemoryPool::callocAligned(int elementCount, int elementSize, unsigned short alignment)
{
    int size = elementCount * elementSize;
    if (size == 0) {
        size = 1;
    }
    unsigned short poolAlignment = _alignment;
    if (size == 0) {
        return 0;
    } else {
        alignment = alignment > poolAlignment ? alignment : poolAlignment;
        unsigned short align = alignment;
        int mask = align - 1;
        int padding = (align - ((int)_stackPtr & mask)) & mask;
        int total = size + padding;
        if ((int)_nextInt - (int)_stackPtr < total) {
            return 0;
        }
        void *mem = (void *)(_stackPtr + padding);
        _stackPtr += total;
        *(unsigned int *)_nextInt = total;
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
            unsigned int copied = size < newSize ? size : newSize;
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
            unsigned int copied = size < newSize ? size : newSize;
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
 * them fit; otherwise every result is cleared. */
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
        /* A bug of the original: the addresses are worked out from _stackPtr, which stands still here, instead of from
         * `top`, so all blocks get the same address. */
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

/* The same as gangAlloc with an alignment for each block, the larger one of its own and the pool's. */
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
        /* A bug of the original, as in gangAlloc: the blocks lie over one another, each at _stackPtr rounded up to its
         * alignment. */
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
    unsigned int *size;
    unsigned int start;
    if (!contains(mem)) {
        return 0;
    }
    size = &((unsigned int *)_nextInt)[1];
    unsigned int blockSize = *size & kBlockSizeMask;
    start = _stackPtr - blockSize;
    while (start > (unsigned int)mem) {
        size++;
        blockSize = *size & kBlockSizeMask;
        start -= blockSize;
    }
    return blockSize - ((unsigned int)mem - start);
}

bool igStackMemoryPool::contains(const void *mem) const
{
    return (unsigned int)mem >= (unsigned int)_rawMemory &&
           (unsigned long long)(unsigned int)mem < (unsigned long long)(unsigned int)_rawMemory + _totalSize;
}

/* Frees the `n` blocks of a gangAlloc, which lie one after the other with array[n - 1] on top. When that one is the top
 * block of the pool, all of them are taken off. Otherwise they are only marked as freed, and go when what lies above them
 * does.
 * A bug of the original: after taking them off, `size` still stands at the gang's own lowest block (free moves on first).
 * So the blocks below that were freed before stay, and that block's size stays in the list as the top block's. */
void igStackMemoryPool::gangFree(unsigned int n, void **array)
{
    unsigned int last;
    unsigned int i;
    unsigned int *end = (unsigned int *)_nextInt;
    last = (unsigned int)array[n - 1];
    unsigned int top = _stackPtr;
    unsigned int start = top - end[1];
    unsigned int *size = end + 1;
    if (!(start > last)) {
        /* The gang is on top. */
        _stackPtr = start;
        for (i = 0; i < n - 1; i++) {
            size++;
            _stackPtr = _stackPtr - (*size & kBlockSizeMask);
        }
        while (_stackPtr != (unsigned int)_rawMemory && (*size & kFreedBlock)) {
            _stackPtr = _stackPtr - (*size & kBlockSizeMask);
            size++;
        }
        _nextInt = (unsigned int)(size - 1);
        return;
    }
    /* Down to the gang's last block, then mark it and those before it. */
    size++;
    start = start - (*size & kBlockSizeMask);
    while (start > last) {
        size++;
        start = start - (*size & kBlockSizeMask);
    }
    for (i = 0; i < n; i++) {
        *size = *size | kFreedBlock;
        size++;
    }
}

/* A freed top block gives its memory back, with every block below it already marked free (bit 31 of its size);
 * any other block is only marked. */
void igStackMemoryPool::free(void *mem)
{
    unsigned int *size;
    unsigned int start;
    if (mem != 0 && contains(mem)) {
        size = &((unsigned int *)_nextInt)[1];
        unsigned int top = _stackPtr;
        unsigned int topSize = *size;
        start = top - topSize;
        if (!(start > (unsigned int)mem)) {
            size++;
            _stackPtr = top - (topSize & kBlockSizeMask);
            while (_stackPtr != (unsigned int)_rawMemory && (*size & kFreedBlock)) {
                _stackPtr = _stackPtr - (*size & kBlockSizeMask);
                size++;
            }
            _nextInt = (unsigned int)(size - 1);
            return;
        }
        size++;
        start = start - (*size & kBlockSizeMask);
        while (start > (unsigned int)mem) {
            size++;
            start = start - (*size & kBlockSizeMask);
        }
        *size = *size | kFreedBlock;
    }
}

igEventTracker *igStackMemoryPool::getEventTracker()
{
    return _eventTracker;
}

void igStackMemoryPool::setEventTracker(igEventTracker *eventTracker)
{
    if (eventTracker == 0 || eventTracker->getMemoryPool() != this) {
        _eventTracker = eventTracker;
    }
}

void igStackMemoryPool::dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename)
{
    igMemory::dump(bytesPerGrouping, groupingsPerLine, digitsOfAddr, _rawMemory, _stackPtr - (unsigned int)_rawMemory, filename);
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
    if (isActive()) {
        igMemoryMapItem *created = new igMemoryMapItem;
        igMemoryMapItem *region = created;
        created->_start = (unsigned int)_rawMemory;
        region->_size = _totalSize;
        region->setAnnotation("Pool igStackMemoryPool");
        region->setPoolName(igGetMemoryPoolName(this));
        memoryMap->sortedAdd(region, igMemoryMapItemCompareFunction);
    }
}
}
}
