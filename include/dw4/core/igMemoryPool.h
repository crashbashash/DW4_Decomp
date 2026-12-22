#ifndef DW4_CORE_IGMEMORYPOOL_H
#define DW4_CORE_IGMEMORYPOOL_H

#include "dw4/core/igObject.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"

namespace Gap { namespace Core { class igEventData; } }
namespace Gap { namespace Core { class igInternalMemoryPoolList; } }
namespace Gap { namespace Core { class igMemory; } }

namespace Gap {
namespace Core {
/* Where memory comes from. The base of all pools, with the counts of what was taken and given back. 112 bytes. */
class igMemoryPool : public igObject {
public:
    long long _localAllocated;                     /* +8 */
    long long _localFreed;                         /* +16 */
    long long _localNetAllocated;                  /* +24 */
    long long _localNetAllocatedHigh;              /* +32 */
    long long _localAllocatedWithOverhead;         /* +40 */
    long long _localFreedWithOverhead;             /* +48 */
    long long _localNetAllocatedWithOverhead;      /* +56 */
    long long _localNetAllocatedWithOverheadHigh;  /* +64 */
    long long _localAllocationCount;               /* +72 */
    long long _localFreeCount;                     /* +80 */
    long long _localNetAllocationCount;            /* +88 */
    long long _localNetAllocationCountHigh;        /* +96 */
    bool _updateStatistics;                        /* +104 */
    bool _updateGlobalStatistics;                  /* +105 */
    char _pad106[6];
    IG_BOOTSTRAP_ABSTRACT_OBJECT_DEFINE(igMemoryPool)
    static igMetaField *k_localAllocated;
    static igMetaField *k_localFreed;
    static igMetaField *k_localNetAllocated;
    static igMetaField *k_localNetAllocatedHigh;
    static igMetaField *k_localAllocatedWithOverhead;
    static igMetaField *k_localFreedWithOverhead;
    static igMetaField *k_localNetAllocatedWithOverhead;
    static igMetaField *k_localNetAllocatedWithOverheadHigh;
    static igMetaField *k_localAllocationCount;
    static igMetaField *k_localFreeCount;
    static igMetaField *k_localNetAllocationCount;
    static igMetaField *k_localNetAllocationCountHigh;
    static igMetaField *k_updateStatistics;
    static igMetaField *k_updateGlobalStatistics;
    static bool _defaultUpdateStatistics;
    static void *operator new(unsigned int size, void *memory, void *unused) { return memory; }
    static void *operator new(unsigned int cSize, unsigned int allocSize, igMemoryPool *mp);
    static void operator delete(void *mem);
    inline long long getLocalAllocated() const { return _localAllocated; }
    inline long long getLocalFreed() const { return _localFreed; }
    inline long long getLocalNetAllocated() const { return _localNetAllocated; }
    inline long long getLocalNetAllocatedHigh() const { return _localNetAllocatedHigh; }
    inline long long getLocalAllocatedWithOverhead() const { return _localAllocatedWithOverhead; }
    inline long long getLocalFreedWithOverhead() const { return _localFreedWithOverhead; }
    inline long long getLocalNetAllocatedWithOverhead() const { return _localNetAllocatedWithOverhead; }
    inline long long getLocalNetAllocatedWithOverheadHigh() const { return _localNetAllocatedWithOverheadHigh; }
    inline long long getLocalAllocationCount() const { return _localAllocationCount; }
    inline long long getLocalFreeCount() const { return _localFreeCount; }
    inline long long getLocalNetAllocationCount() const { return _localNetAllocationCount; }
    inline long long getLocalNetAllocationCountHigh() const { return _localNetAllocationCountHigh; }
    virtual void initDefaults();
    virtual void releaseDefaults();
    virtual int allocationFailure(unsigned int requestSize, int reason);
    virtual igResult setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory) = 0;
    virtual bool usesAlchemyRawMemory() = 0;
    virtual void *getRawMemoryForPool() const = 0;
    virtual bool trim(bool evenPresized);
    virtual bool trimAll(bool evenPresized);
    virtual bool usesRawMemory() const = 0;
    virtual void activate() = 0;
    virtual void reset() = 0;
    virtual void deactivate() = 0;
    virtual bool isActive() const = 0;
    virtual igResult setAutoLockAllocationState(bool autoLock);
    virtual igResult setPoolSize(long long bytes) = 0;
    virtual long long getPoolSize() const = 0;
    virtual igResult setAlignment(unsigned short bytes) = 0;
    virtual unsigned short getAlignment() const = 0;
    virtual igResult setElementSize(unsigned int bytes) = 0;
    virtual unsigned int getElementSize() const = 0;
    virtual igResult setMaxSize(long long bytes) = 0;
    virtual long long getMaxSize() const = 0;
    virtual igResult setPreSize(unsigned int bytes);
    virtual unsigned int getPreSize() const;
    virtual igResult configureFromInfo(igMemoryPoolInfo *memoryPoolInfo);
    virtual long long getLargestAvailableAllocationSize() const = 0;
    virtual long long getTotalAllocatedSize() const = 0;
    virtual long long getTotalAllocatedSizeWithOverhead() const = 0;
    virtual long long getTotalFreeSize() const = 0;
    virtual void updateUserStatistics(int size, int sizeWithOverhead, int allocation);
    virtual void clearLocalStatistics();
    virtual void updateLocalStatistics(int size, int sizeWithOverhead, int allocation);
    virtual void *allocElement() = 0;
    virtual void *malloc(unsigned int size) = 0;
    virtual void *mallocAligned(unsigned int size, unsigned short alignment) = 0;
    virtual void *calloc(int elementCount, int elementSize) = 0;
    virtual void *callocAligned(int elementCount, int elementSize, unsigned short alignment) = 0;
    virtual void *realloc(void *ptr, unsigned int newSize) = 0;
    virtual void *reallocAligned(void *ptr, unsigned int newSize, unsigned short newAlignment) = 0;
    virtual char *strdup(const char *str);
    virtual char *strdupAligned(const char *str, unsigned short alignment);
    virtual igResult gangAlloc(int n, unsigned int *size, void **array) = 0;
    virtual igResult gangAllocAligned(int n, unsigned int *size, void **array, unsigned short *alignment) = 0;
    virtual void gangFree(unsigned int n, void **array) = 0;
    virtual void *selfContiguousMalloc(unsigned int size);
    virtual void free(void *mem) = 0;
    virtual void igRecordEvent(igEventData *eventData, unsigned int trackingTargetFlags, int stackFramesToSkip);
    virtual void *allocElementTracked(unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void *mallocTracked(unsigned int size, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void *mallocAlignedTracked(unsigned int size, unsigned short alignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void *callocTracked(int elementCount, int elementSize, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void *callocAlignedTracked(int elementCount, int elementSize, unsigned short alignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void *reallocTracked(void *ptr, unsigned int newSize, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void *reallocAlignedTracked(void *ptr, unsigned int newSize, unsigned short newAlignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual char *strdupTracked(const char *str, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual char *strdupAlignedTracked(const char *str, unsigned short alignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual igResult gangAllocTracked(int n, unsigned int *size, void **array, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual igResult gangAllocAlignedTracked(int n, unsigned int *size, void **array, unsigned short *alignment, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void gangFreeTracked(unsigned int n, void **array, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void *selfContiguousMallocTracked(unsigned int size, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void freeTracked(igMemory *mem, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual void freeTracked(void *mem, unsigned int trackingTargetFlags, const char *group, const char *annotation, const char *file, int line, int stackFramesToSkip);
    virtual bool implementsGetMemorySize() const = 0;
    virtual unsigned int getMemorySize(const void *mem) const = 0;
    virtual bool contains(const void *mem) const = 0;
    virtual void dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename) = 0;
    virtual void displayPoolStatistics(const char *label);
    virtual void displayOutstandingAllocations();
    virtual igEventTracker *getEventTracker();
    virtual void setEventTracker(igEventTracker *eventTracker);
    virtual int getMemoryPoolIndex();
    virtual void setMemoryPoolIndex(int index);
    virtual igResult setContainingMemoryPool(const void *mem, igMemoryPool *pool);
    virtual bool isReassignable(igMemoryPool *pool);
    virtual int getMemoryBlockMemoryPoolIndex(const void *mem);
    virtual void loadPoolMemoryMap(igPointerList *memoryMap);
    virtual void bootstrapInit();
    virtual void bootstrapReset();
    static igAllocationFailureCallback _allocationFailureCallback;
    static long long _globalAllocated;
    static long long _globalFreed;
    static long long _globalNetAllocated;
    static long long _globalNetAllocatedHigh;
    static long long _globalAllocatedWithOverhead;
    static long long _globalFreedWithOverhead;
    static long long _globalNetAllocatedWithOverhead;
    static long long _globalNetAllocatedWithOverheadHigh;
    static long long _globalAllocationCount;
    static long long _globalFreeCount;
    static long long _globalNetAllocationCount;
    static long long _globalNetAllocationCountHigh;
    static igInternalMemoryPoolList *_MemoryPools; /* our name */
    static igInternalMemoryPoolList *_RawMemoryPools; /* our name */
    static int _EventTrackerScopeFlags;
    static igMemoryDictionary *_memoryDictionary;
    static void updateGlobalStatistics(int size, int sizeWithOverhead, int allocation);
    static void displayGlobalPoolStatistics(const char *label);
    static void setEventTrackerScopeFlags(int flags);
    static igMemoryPool *getDefaultMemoryPool();
    static igMemoryPool *getCurrentMemoryPool(); /* our name */
    static igMemoryPool *getNonTrackedMemoryPool();
    static void addMemoryPool(igMemoryPool *memPool);
    static void removeMemoryPool(igMemoryPool *memPool);
    static igMemoryPool *getMemoryPoolByIndex(int index);
    static int getMemoryPoolIndex(igMemoryPool *memPool);
    static igMemoryPool *getContainingMemoryPool(const void *mem);
    static void loadAllPoolMemoryMap(igPointerList *memoryMap);
    static void initBootstrap(igMemoryPool *initialPool);
    static void exitBootstrap(igMemoryPool *initialPool);
    static void setMemoryDictionary(igMemoryDictionary *memoryDictionary);
    static igResult findMemoryDirectoryEntry(const void *address, igMemoryPool *&pool);
    static igResult addMemoryDirectoryEntry(void *address, igMemoryPool *pool);
    static igResult removeMemoryDirectoryEntry(void *address, igMemoryPool *pool);
};
}
}

#endif
