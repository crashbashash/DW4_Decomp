#ifndef DW4_CORE_IGMEMORY_H
#define DW4_CORE_IGMEMORY_H

#include "dw4/support/gap_classes.h"

namespace Gap {
namespace Core {
class igMemory;
}
typedef void *igRawRef;
typedef Core::igMemory *igMemoryRef;

namespace Core {
/* A block of a pool (alchemy-kit_202309 igCore/igMemory.h): the static functions allocate from the current pool or a
 * given one and free to the pool that holds the block. An igMemoryRef is a block known to come from a pool, an igRawRef
 * any pointer. */
class igMemory {
protected:
    static igMemoryRef _instantiate(unsigned int nBytes, igMemoryPool *memPool);

public:
    void *operator new(unsigned int s, unsigned int nbytes, igMemoryPool *memPool);
    void operator delete(void *ptr);
    static igMemoryRef igMalloc(unsigned int bytes);
    static igMemoryRef igMallocFromPool(unsigned int bytes, igMemoryPool *pool);
    static igMemoryRef igMallocAligned(unsigned int bytes, unsigned short alignment);
    static igMemoryRef igMallocAlignedFromPool(unsigned int bytes, unsigned short alignment, igMemoryPool *pool);
    static igMemoryRef igCalloc(unsigned int elementCount, unsigned int elementSize);
    static igMemoryRef igRealloc(igMemoryRef ptr, unsigned int bytes);
    static igMemoryRef igReallocAligned(igMemoryRef ptr, unsigned int bytes, unsigned short alignment);
    static igMemoryRef igRealloc(igRawRef ptr, unsigned int bytes);
    static igMemoryRef igReallocAligned(igRawRef ptr, unsigned int bytes, unsigned short alignment);
    static void igFree(igMemoryRef ptr);
    static void igFree(igRawRef ptr);
    static void igFreeToPool(igRawRef ptr, igMemoryPool *pool);
    static char *igStrdupFromPool(const char *str, igMemoryPool *pool);
    igMemoryRef createCopy() const;
    void release();
    unsigned int getSize() const;
    igMemoryPool *getMemoryPool() const;
    static void dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr,
                     void *startAddr, unsigned long long dumpSize, const char *filename = 0);
};

/* From the system's heap, past the pools. */
void *igSystemMalloc(unsigned int size);
void igSystemFree(void *ptr);
}
}

/* From the pool of a handle (a kIGMemoryPoolHandle value), else the current one, aligned to 16 bytes. */
extern "C" {
igMemoryPool *Memory_GetAllocatorOrDefault(int selector);
void *Memory_AllocateAligned16(unsigned int size, int selector);
void Memory_FreeToSelector(void *block, int selector);
void *Memory_ReallocateAligned16(void *block, unsigned int size, int selector);
}

#endif
