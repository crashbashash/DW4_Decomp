#define EMIT(...) \
    do { \
        if (file) { file->fprintf(__VA_ARGS__); } \
        else IG_PRINTF((__VA_ARGS__)) \
    } while (0)

namespace Gap {
namespace Core {

igMemoryRef igMemory::_instantiate(unsigned int nBytes, igMemoryPool *memPool)
{
    return (igMemoryRef)operator new(sizeof(igMemory), nBytes, memPool);
}

void *igMemory::operator new(unsigned int, unsigned int nbytes, igMemoryPool *memPool)
{
    return memPool->malloc(nbytes);
}

igMemoryRef igMemory::igMalloc(unsigned int bytes)
{
    igMemoryPool *pool = igMemoryPool::getCurrentMemoryPool();
    return (igMemoryRef)pool->malloc(bytes);
}

igMemoryRef igMemory::igMallocFromPool(unsigned int bytes, igMemoryPool *pool)
{
    return (igMemoryRef)pool->malloc(bytes);
}

igMemoryRef igMemory::igMallocAligned(unsigned int bytes, unsigned short alignment)
{
    igMemoryPool *pool = igMemoryPool::getCurrentMemoryPool();
    return (igMemoryRef)pool->mallocAligned(bytes, alignment);
}

igMemoryRef igMemory::igMallocAlignedFromPool(unsigned int bytes, unsigned short alignment, igMemoryPool *pool)
{
    return (igMemoryRef)pool->mallocAligned(bytes, alignment);
}

igMemoryRef igMemory::igCalloc(unsigned int elementCount, unsigned int elementSize)
{
    igMemoryPool *pool = igMemoryPool::getCurrentMemoryPool();
    return (igMemoryRef)pool->calloc(elementCount, elementSize);
}

igMemoryRef igMemory::igRealloc(igMemoryRef ptr, unsigned int bytes)
{
    if (ptr == 0) {
        return igMalloc(bytes);
    }
    igMemoryPool *pool = igMemoryPool::getContainingMemoryPool(ptr);
    if (pool != 0) {
        return (igMemoryRef)pool->realloc(ptr, bytes);
    }
    return 0;
}

igMemoryRef igMemory::igReallocAligned(igMemoryRef ptr, unsigned int bytes, unsigned short alignment)
{
    if (ptr == 0) {
        return igMallocAligned(bytes, alignment);
    }
    igMemoryPool *pool = igMemoryPool::getContainingMemoryPool(ptr);
    if (pool != 0) {
        return (igMemoryRef)pool->reallocAligned(ptr, bytes, alignment);
    }
    return 0;
}

igMemoryRef igMemory::igRealloc(igRawRef ptr, unsigned int bytes)
{
    return igRealloc((igMemoryRef)ptr, bytes);
}

igMemoryRef igMemory::igReallocAligned(igRawRef ptr, unsigned int bytes, unsigned short alignment)
{
    return igReallocAligned((igMemoryRef)ptr, bytes, alignment);
}

void igMemory::igFree(igMemoryRef ptr)
{
    if (ptr != 0) {
        igMemoryPool *pool = igMemoryPool::getContainingMemoryPool(ptr);
        if (pool != 0) {
            pool->free(ptr);
        }
    }
}

void igMemory::igFree(igRawRef ptr)
{
    igFree((igMemoryRef)ptr);
}

void igMemory::igFreeToPool(igRawRef ptr, igMemoryPool *pool)
{
    pool->free(ptr);
}

unsigned int igMemory::getSize() const
{
    igMemoryPool *pool = igMemoryPool::getContainingMemoryPool(this);
    return pool->getMemorySize(this);
}

igMemoryPool *igMemory::getMemoryPool() const
{
    return igMemoryPool::getContainingMemoryPool(this);
}

igMemoryRef igMemory::createCopy() const
{
    igMemoryRef copy = _instantiate(getSize(), getMemoryPool());
    memcpy(copy, this, getSize());
    return copy;
}

char *igMemory::igStrdupFromPool(const char *str, igMemoryPool *pool)
{
    return pool->strdup(str);
}

void igMemory::operator delete(void *ptr)
{
    igFree((igMemoryRef)ptr);
}

void igMemory::release()
{
    igMemoryPool *pool = getMemoryPool();
    pool->free(this);
}

/* Hex dump: bytesPerGrouping (1..8) bytes per value, groupingsPerLine values per line, each line headed by its address
 * in digitsOfAddr hex digits when that is not zero. The text goes to the file when one is given (and opens), otherwise
 * to the console. */
#define DUMP_CASE(N, FMT, VALUE) \
        mask = (1 << (digitsOfAddr * 4)) - 1; \
        while (more) { \
            if (showAddr) { \
                if (digitsOfAddr < 8) { EMIT("0x%0*x: ", digitsOfAddr, addr & mask); } \
                else { EMIT("0x%08x: ", addr); } \
            } \
            for (i = 0; i < groupingsPerLine; i++) { \
                EMIT(FMT, VALUE); \
                addr = addr + N; \
                if ((unsigned long long)addr >= end) { more = 0; break; } \
            } \
            EMIT("\n"); \
        } \
        break;
void igMemory::dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr,
                    void *startAddr, unsigned long long dumpSize, const char *filename)
{
    unsigned int addr = (unsigned int)startAddr;
    bool showAddr = digitsOfAddr;
    bool more = 1;
    igFile *file = 0;
    unsigned long long end;
    if (!bytesPerGrouping) bytesPerGrouping = 1;
    else if (bytesPerGrouping > 8) bytesPerGrouping = 8;
    if (0 != filename) {
        igMemoryPool *pool;
        if (g_useOwnerAllocator) pool = igGetMemoryPool(kIGMemoryPoolHandleCurrent);
        else pool = igGetMemoryPool(kIGMemoryPoolHandleTemporary);
        file = igFile::_instantiateFromPool(pool);
        if (0 == file->fopen(filename, "w")) return;
    }
    {
        unsigned int mask;
        end = (unsigned long long)addr + dumpSize;
        unsigned int i;
        switch (bytesPerGrouping) {
        case 1: DUMP_CASE(1,"%02x ", *(unsigned char *)addr)
        case 2: DUMP_CASE(2,"%04x ", *(unsigned short *)addr)
        case 3: DUMP_CASE(3,"%06x ", *(unsigned int *)addr & 0xFFFFFF)
        case 4: DUMP_CASE(4,"%08x ", *(unsigned int *)addr)
        case 5: DUMP_CASE(5,"%010lx", *(unsigned long long *)addr & 0xFFFFFFFFFFULL)
        case 6: DUMP_CASE(6,"%012lx", *(unsigned long long *)addr & 0xFFFFFFFFFFFFULL)
        case 7: DUMP_CASE(7,"%014lx", *(unsigned long long *)addr & 0xFFFFFFFFFFFFFFULL)
        default: DUMP_CASE(8,"%016lx", *(unsigned long long *)addr)
        }
    }
    if (file) {
        file->fclose();
        file->release();
    }
}
#undef DUMP_CASE

igSystemMemory *igSystemMemoryManager;

void *igSystemMalloc(unsigned int size)
{
    if (igSystemMemoryManager == 0) {
        igSystemMemory::startUp();
    }
    if (igSystemMemoryManager != 0) {
        return igSystemMemoryManager->systemMalloc(size);
    }
    return ::malloc(size);
}

void igSystemFree(void *ptr)
{
    if (igSystemMemoryManager == 0) {
        igSystemMemory::startUp();
    }
    if (igSystemMemoryManager != 0) {
        igSystemMemoryManager->systemFree(ptr);
        return;
    }
    ::free(ptr);
}
}
}
