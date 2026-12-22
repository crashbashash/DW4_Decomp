#ifndef DW4_GFX_IGPSX2HANDLEPOOL_H
#define DW4_GFX_IGPSX2HANDLEPOOL_H

#include "dw4/core/igMemory.h"
#include "dw4/core/igMemoryPool.h"
#include <string.h>
#include "dw4/core/igStringRef.h"

/* The 20-byte record behind each of igPsx2VisualContext's element pools: a handle pool of T elements. It hands out
 * indices into `elements` and takes them back through a stack of free indices, the scheme of the kit's igTHandlePool
 * (alchemy-kit_202309, igCore/igHandlePool.h: getFreeElement, freeElement, isIndexAllocated). DW4's pool is a plain
 * record, not an igDataList: the context allocates it from its list memory pool and names it by the registry value
 * that sized it. The pools and their elements: _pLightList (p2Light, IG_GFX_VC_LIGHT_ARRAY_SIZE), _pBufList
 * (igPsx2RenderDestination, IG_GFX_VC_RD_ARRAY_SIZE), _pClutList (igPsx2ClutRecord, IG_GFX_VC_CLUT_ARRAY_SIZE),
 * _pTexList (igPsx2TextureRecord, IG_GFX_VC_TEXTURE_ARRAY_SIZE) and _pDLists (pointers to igPsx2RenderList). */
template <class T> struct igPsx2HandlePool {
    unsigned short capacity;      /* elements allocated in `elements` */
    unsigned short freeCapacity;  /* room in `freeHandles` */
    unsigned short freeCount;     /* indices in `freeHandles` */
    short pad6;
    igStringRef name;
    unsigned short *freeHandles;  /* the free indices, last in first out */
    T *elements;

    igPsx2HandlePool(int count, const char *poolName) {
        int i;
        igMemoryPool *owner;
        name = poolName;
        if (count == 0) count = 1;
        owner = ((Gap::igMemoryRef)this)->getMemoryPool();
        elements = (T *)owner->callocAligned(count, sizeof(T), 0x10);
        freeHandles = (unsigned short *)owner->calloc(count, 2);
        freeCapacity = count;
        capacity = count;
        freeCount = count;
        for (i = 0; i < count; i++) freeHandles[i] = i;
    }
    ~igPsx2HandlePool() {
        name = (const char *)0;
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)elements);
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)freeHandles);
    }
    static void *operator new(unsigned size, igMemoryPool *pool) { return Gap::Core::igMemory::igMallocFromPool(size, pool); }
    static void operator delete(void *block) { Gap::Core::igMemory::operator delete(block); }

    /* Takes a free index, growing the elements and the free stack by four when none is left. */
    int getFreeElement() {
        int handle;
        if (freeCount <= 0) {
            elements = (T *)Gap::Core::igMemory::igReallocAligned(elements, (capacity + 4) * sizeof(T), 0x10);
            memset(elements + capacity, 0, 4 * sizeof(T));
            if (freeCapacity < 4) {
                igMemoryPool *owner = ((Gap::igMemoryRef)this)->getMemoryPool();
                freeHandles = (unsigned short *)owner->realloc(freeHandles, 8);
                freeCapacity = 4;
            }
            int i = 0;
            do {
                freeHandles[i] = capacity + i;
                i++;
            } while (i < 4);
            freeCount = 4;
            capacity = capacity + 4;
        }
        handle = freeHandles[freeCount - 1];
        freeCount = freeCount - 1;
        return handle;
    }

    /* Gives an index back, growing the free stack by eight when it is full. */
    void freeElement(int handle) {
        if (handle < capacity && handle >= 0) {
            if (freeCount >= freeCapacity) {
                igMemoryPool *owner = ((Gap::igMemoryRef)this)->getMemoryPool();
                freeCapacity = freeCapacity + 8;
                freeHandles = (unsigned short *)owner->realloc(freeHandles, freeCapacity * 2);
            }
            freeHandles[freeCount] = handle;
            freeCount = freeCount + 1;
        }
    }

    T *getElement(int handle) { return &elements[handle]; }

    bool isIndexAllocated(int handle) {
        int i;
        if (handle < capacity && handle >= 0) {
            for (i = 0; i < freeCount; i++) {
                if (handle == freeHandles[i]) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }
};

#endif
