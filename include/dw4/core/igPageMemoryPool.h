#ifndef DW4_CORE_IGPAGEMEMORYPOOL_H
#define DW4_CORE_IGPAGEMEMORYPOOL_H

#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igEventTracker.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* A pool of whole pages, with two bits for each that mark the first and the last page of a block. 272 bytes. */
class igPageMemoryPool : public igMemoryPool {
public:
    enum MessageLevel { kNoMessages, kErrorMessages, kWarningMessages, kNotifications };
    enum PoolOptionFlags { kFillMemory = 1, kZeroMemory = 2, kAutoLock = 4, kPhysicalAllocator = 8, kAssertOnMaxSizeReached = 16, kAssertOnSystemMemoryExhausted = 32, kAssertOnMemoryOperation = 64 };
    bool _isActive;                                /* +112 */
    char _pad113[3];
    igSmartPointer<igSemaphore> _allocationLock;   /* +116 */
    unsigned long long _maxSize;                   /* +120 */
    igSmartPointer<igEventTracker> _eventTracker;  /* +128 */
    int _poolIndex;                                /* +132 */
    MessageLevel _messageLevel;                    /* +136 */
    int _poolOptionFlags;                          /* +140 */
    unsigned int * _regionBits[32];                /* +144 */
    IG_BOOTSTRAP_OBJECT_DEFINE(igPageMemoryPool)
    static igMetaField *k_maxSize;
    static igMetaField *k_eventTracker;
    static igMetaField *k_isActive;
    static igMetaField *k_allocationLock;
    static igMetaField *k_poolIndex;
    static igMetaField *k_messageLevel;
    static igMetaField *k_poolOptionFlags;
    static igMetaEnum *getMessageLevelMetaEnum();
    static igMetaEnum *getPoolOptionFlagsMetaEnum();
private:
    static igMetaEnum *PoolOptionFlags_Meta;
    static igMetaEnum *MessageLevel_Meta;
public:
    static int _defaultMessageLevel;
    static int _defaultPoolOptionFlags;
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userDeallocateFields();
    virtual void userResetFields(bool resetPersistent);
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
    virtual void free(void *mem);
    virtual bool implementsGetMemorySize() const;
    virtual unsigned int getMemorySize(const void *mem) const;
    virtual bool contains(const void *mem) const;
    virtual void dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename);
    virtual void displayPoolStatistics(const char *label);
    virtual void displayOutstandingAllocations();
    virtual igEventTracker *getEventTracker();
    virtual void setEventTracker(igEventTracker *eventTracker);
    virtual int getMemoryPoolIndex();
    virtual void setMemoryPoolIndex(int index);
    virtual void loadPoolMemoryMap(igPointerList *memoryMap);
    virtual long long getTotalAllocatedSizeHigh() const;
    virtual long long getTotalAllocatedSizeHighWithOverhead() const;
    virtual long long getTotalPageSize() const;
    virtual void *memoryOperation(void *oldMem, int newSize, unsigned short alignment);
    virtual bool getPageState(const void *mem) const;
    virtual void setPageState(void *mem, int size, bool isAllocated);
    virtual unsigned int getBlockSize(const void *mem) const;
    void lock();
    void *unlockAndReturn(void *mem);
    void setPoolOptionFlags(int flags);
    void *igPage_malloc(int size);
    void igPage_free(void *mem, int size);
    void *igPage_realloc(void *mem, int newSize, int oldSize);
    void *igPage_memalign(int alignment, int size);
    inline bool testMessageLevel(MessageLevel level) const { return _messageLevel >= level ? true : false; }
    inline int isPhysicalAllocator() const { return (_poolOptionFlags & kPhysicalAllocator) != 0; }
    inline int isFillMemory() const { return (_poolOptionFlags & kFillMemory) != 0; }
    inline int isZeroMemory() const { return (_poolOptionFlags & kZeroMemory) != 0; }
    inline int isAssertOnMaxSizeReached() const { return (_poolOptionFlags & kAssertOnMaxSizeReached) != 0; }
    inline int isAssertOnMemoryOperation() const { return (_poolOptionFlags & kAssertOnMemoryOperation) != 0; }
};
}
}

#endif
