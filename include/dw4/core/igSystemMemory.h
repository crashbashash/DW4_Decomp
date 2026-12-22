#ifndef DW4_CORE_IGSYSTEMMEMORY_H
#define DW4_CORE_IGSYSTEMMEMORY_H

#include "dw4/core/igResult.h"

/* The system's memory (alchemy-kit_202309 igCore/igSystemMemory.h): what the memory pools take their memory from. It
 * keeps two bits of state for every 4 KB page of the address space, in 64 tables of 64 MB each. */

#define kIGSystemMemoryFailure ((void *)-1)
#define kIGSystemMemoryPageSize 4096
#define kIGSystemMemoryPageDWordSize (kIGSystemMemoryPageSize / 4)
#define kIGSystemMemoryArenaStateBitCount 2
#define kIGSystemMemoryArenaStateBitMask 3
#define kIGSystemMemoryArenaStateBlockAccessible 0x1
#define kIGSystemMemoryArenaStateBlockInUse 0x2
#define kIGSystemMemoryFlagsPerDWord (32 / kIGSystemMemoryArenaStateBitCount)
#define kIGSystemMemoryArenaCount 64
#define kIGSystemMemoryArenaPageCount (kIGSystemMemoryPageDWordSize * kIGSystemMemoryFlagsPerDWord)
#define kIGSystemMemoryArenaByteCount (kIGSystemMemoryArenaPageCount * kIGSystemMemoryPageSize)

namespace Gap {
namespace Core {

class igPointerList;

struct igSystemMemoryStatistics {
    unsigned int totalSystemMemorySize;
    unsigned int allocationSpan;
    unsigned int maximumSpan;
    unsigned int allocatedAndInUse;
    unsigned int allocatedAndAvailable;
    unsigned int freeFromTop;
    unsigned int codeStart;
    unsigned int codeSize;
    unsigned int dataStart;
    unsigned int dataSize;
    unsigned int initializedStart;
    unsigned int initializedSize;
    unsigned int uninitializedStart;
    unsigned int uninitializedSize;
    unsigned int stackStart;
    unsigned int stackSize;
    unsigned int fastStart;
    unsigned int fastSize;
    unsigned int virtualStart;
    unsigned int virtualSize;
    unsigned int heapTop;
};

/* A row of the memory map: a region, what it holds and the pool it belongs to. */
class igMemoryMapItem {
public:
    unsigned int _start;
    unsigned int _size;
    char _annotation[80];
    char _poolName[80];

    igMemoryMapItem();
    ~igMemoryMapItem();
    void setAnnotation(const char *value);
    void setPoolName(const char *value);
    void *operator new(unsigned int size);
    void operator delete(void *p);
};

/* Orders the map's rows by address. */
int igMemoryMapItemCompareFunction(const void *argument1, const void *argument2);

/* The page states of one 64 MB arena. */
class igSystemMemoryArenaState {
public:
    unsigned int getBlockState(unsigned int offset);
    void setBlockState(unsigned int offset, unsigned int state);
    void setBlockRangeState(unsigned int offset, unsigned int count, unsigned int state);
    unsigned int getBlockRunSize(unsigned int offset, unsigned int maxSize, unsigned int state, unsigned int mask);
    void getStateCounts(unsigned int counts[1 << kIGSystemMemoryArenaStateBitCount]);

private:
    unsigned int _bits[kIGSystemMemoryPageDWordSize];
};

class igSystemMemory {
public:
    igSystemMemory();
    virtual ~igSystemMemory();
    static void startUp();
    static void shutDown();
    virtual void systemMemoryClean();
    virtual void *systemMalloc(unsigned int size);
    virtual void *systemMemalign(unsigned int size, unsigned int align);
    virtual void *systemCalloc(unsigned int elementCount, unsigned int elementSize);
    virtual void *systemRealloc(void *ptr, unsigned int newSize);
    virtual char *systemStrdup(const char *str);
    virtual void systemFree(void *mem);
    virtual void *systemMallocPage(unsigned int size);
    virtual void systemFreePage(void *mem, unsigned int size);
    virtual void *systemReallocPage(void *ptr, unsigned int newSize, unsigned int oldSize);
    virtual void *systemMallocPhysical(unsigned int size);
    virtual void systemFreePhysical(void *mem, unsigned int size);
    virtual void *systemReallocPhysical(void *ptr, unsigned int newSize, unsigned int oldSize);
    virtual void *systemMemory(int size);
    virtual void *systemAllocate(void *address, unsigned int size);
    virtual igResult systemDeallocate(void *address, unsigned int size);
    virtual void *getSystemTop();
    virtual void *getSystemBase();
    virtual int getPageSize();
    virtual int getRegionSize();
    virtual void *getLowestAddress();
    virtual void *getHighestAddress();
    virtual void getSystemMemoryStatistics(igSystemMemoryStatistics &statistics);
    virtual unsigned int getSystemMallocOverhead(void *mem);
    virtual igResult setSystemMemoryInfo(unsigned int state, void *address, unsigned int size);
    virtual bool checkFree(void *address, unsigned int size);
    virtual void *findFit(unsigned int size);
    virtual void *mapMemory(void *ptr, int size, int prot, int type, int handle, int arg);
    virtual int unmapMemory(void *ptr, int size);
    virtual void getInfo(unsigned int *free, unsigned int *reserved, unsigned int *committed);
    virtual int getCPUInfo(int whole, unsigned int *kernel, unsigned int *user);
    virtual void dump();
    virtual void dumpBlock(void *address, unsigned int size);
    virtual void dumpStatistics();
    virtual void dumpMemoryMap(const char *label, const char *eventTrackerFileName, bool platformMap, bool sectionMap,
                               bool systemMap, bool poolMap);

protected:
    virtual void loadPlatformMemoryMap(igPointerList *memoryMap);
    virtual void loadSectionMemoryMap(igPointerList *memoryMap);
    virtual void loadSystemMemoryMap(igPointerList *memoryMap);
    virtual void loadPoolMemoryMap(igPointerList *memoryMap);
    virtual void *adjustHeap(int size);
    virtual igResult release(void *address, int size);
    virtual void *localAlloc(int size);
    virtual void localFree(void *address);
    virtual igResult commit(void *address, int size, bool doCommit);

    static igSystemMemoryArenaState *_arenaManagers[kIGSystemMemoryArenaCount];
    static void *_lowestAddress;
    static void *_highestAddress;
};

/* The PS2's: main RAM behind sbrk, and the scratchpad. */
class igPsx2SystemMemory : public igSystemMemory {
public:
    igPsx2SystemMemory();
    virtual ~igPsx2SystemMemory() {}
    virtual unsigned int getSystemMallocOverhead(void *mem);
    virtual void getSystemMemoryStatistics(igSystemMemoryStatistics &statistics);

protected:
    virtual void loadPlatformMemoryMap(igPointerList *memoryMap);
    virtual void loadSectionMemoryMap(igPointerList *memoryMap);
    virtual void *adjustHeap(int size);
};

extern igSystemMemory *igSystemMemoryManager;
void igSystemMemoryStartup();
void igSystemMemoryShutdown();
}
}

#endif
