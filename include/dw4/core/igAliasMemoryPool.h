#ifndef DW4_CORE_IGALIASMEMORYPOOL_H
#define DW4_CORE_IGALIASMEMORYPOOL_H

#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igEventTracker.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* A pool that takes its memory from another one and keeps a limit and statistics of its own. 184 bytes. */
class igAliasMemoryPool : public igMemoryPool {
public:
    bool _isActive;                                /* +112 */
    bool _isReassignable;                          /* +113 */
    char _pad114[2];
    igSmartPointer<igSemaphore> _allocationLock;   /* +116 */
    int _poolIndex;                                /* +120 */
    char _pad124[4];
    unsigned long long _allocedBytes;              /* +128 */
    int _nAllocs;                                  /* +136 */
    int _nFrees;                                   /* +140 */
    unsigned long long _maxSize;                   /* +144 */
    igSmartPointer<igEventTracker> _eventTracker;  /* +152 */
    char _pad156[4];
    unsigned long long _allocedBytesHigh;          /* +160 */
    int _netAllocsHigh;                            /* +168 */
    unsigned int _elementSize;                     /* +172 */
    unsigned short _alignment;                     /* +176 */
    char _pad178[2];
    igSmartPointer<igMemoryPool> _aliasedMemoryPool; /* +180 */
    IG_BOOTSTRAP_OBJECT_DEFINE(igAliasMemoryPool)
    static igMetaField *k_poolIndex;
    static igMetaField *k_allocedBytes;
    static igMetaField *k_nAllocs;
    static igMetaField *k_nFrees;
    static igMetaField *k_maxSize;
    static igMetaField *k_eventTracker;
    static igMetaField *k_allocedBytesHigh;
    static igMetaField *k_netAllocsHigh;
    static igMetaField *k_isActive;
    static igMetaField *k_isReassignable;
    static igMetaField *k_allocationLock;
    static igMetaField *k_elementSize;
    static igMetaField *k_alignment;
    static igMetaField *k_aliasedMemoryPool;
    virtual igResult setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory);
    virtual bool usesAlchemyRawMemory();
    virtual void *getRawMemoryForPool() const;
    virtual bool usesRawMemory() const;
    virtual void activate();
    virtual void reset();
    virtual void deactivate();
    virtual bool isActive() const;
    virtual igResult setAutoLockAllocationState(bool autoLock);
    virtual igResult setPoolSize(long long bytes);
    virtual long long getPoolSize() const;
    virtual igResult setAlignment(unsigned short bytes);
    virtual unsigned short getAlignment() const;
    virtual igResult setElementSize(unsigned int bytes);
    virtual unsigned int getElementSize() const;
    virtual igResult setMaxSize(long long bytes);
    virtual long long getMaxSize() const;
    virtual igResult configureFromInfo(igMemoryPoolInfo *memoryPoolInfo);
    virtual long long getLargestAvailableAllocationSize() const;
    virtual long long getTotalAllocatedSize() const;
    virtual long long getTotalAllocatedSizeWithOverhead() const;
    virtual long long getTotalFreeSize() const;
    virtual void *allocElement();
    virtual void *malloc(unsigned int size);
    virtual void *mallocAligned(unsigned int size, unsigned short alignment);
    virtual void *calloc(int elementCount, int elementSize);
    virtual void *callocAligned(int elementCount, int elementSize, unsigned short alignment);
    virtual void *realloc(void *ptr, unsigned int newSize);
    virtual void *reallocAligned(void *ptr, unsigned int newSize, unsigned short newAlignment);
    virtual igResult gangAlloc(int n, unsigned int *size, void **array);
    virtual igResult gangAllocAligned(int n, unsigned int *size, void **array, unsigned short *alignment);
    virtual void gangFree(unsigned int n, void **array);
    virtual void *selfContiguousMalloc(unsigned int size);
    virtual void free(void *mem);
    inline virtual bool implementsGetMemorySize() const { return true; }
    virtual unsigned int getMemorySize(const void *mem) const;
    virtual bool contains(const void *mem) const;
    virtual void dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename);
    virtual void displayPoolStatistics(const char *label);
    virtual igEventTracker *getEventTracker();
    virtual void setEventTracker(igEventTracker *eventTracker);
    virtual int getMemoryPoolIndex();
    virtual void setMemoryPoolIndex(int index);
    virtual igMemoryPool *getAliasedMemoryPool();
    virtual void setAliasedMemoryPool(igMemoryPool *pool);
    virtual long long getTotalAllocatedSizeHigh() const;
    virtual long long getTotalAllocatedSizeHighWithOverhead() const;
    virtual void *memoryOperation(void *oldMem, int newSize, unsigned short alignment);
    void lock();
    void *unlockAndReturn(void *mem);
    void unlock();
};
}
}

#endif
