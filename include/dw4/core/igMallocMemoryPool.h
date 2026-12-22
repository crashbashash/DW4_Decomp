#ifndef DW4_CORE_IGMALLOCMEMORYPOOL_H
#define DW4_CORE_IGMALLOCMEMORYPOOL_H

#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igEventTracker.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* A pool that takes each block from the system by itself and can put guard words around it. 160 bytes. */
class igMallocMemoryPool : public igMemoryPool {
public:
    enum MessageLevel { kNoMessages, kErrorMessages, kWarningMessages, kNotifications };
    enum PoolOptionFlags { kSentinels = 1, kFillMemory = 2, kZeroMemory = 4, kAutoLock = 8, kPageAllocator = 16, kPhysicalAllocator = 32, kAssertOnMaxSizeReached = 64, kAssertOnMemoryOperation = 256 };
    bool _isActive;                                /* +112 */
    char _pad113[3];
    igSmartPointer<igSemaphore> _allocationLock;   /* +116 */
    int _poolIndex;                                /* +120 */
    unsigned int _elementSize;                     /* +124 */
    unsigned long long _maxSize;                   /* +128 */
    unsigned long long _size;                      /* +136 */
    unsigned short _alignment;                     /* +144 */
    char _pad146[2];
    igSmartPointer<igEventTracker> _eventTracker;  /* +148 */
    MessageLevel _messageLevel;                    /* +152 */
    int _poolOptionFlags;                          /* +156 */
    IG_BOOTSTRAP_OBJECT_DEFINE(igMallocMemoryPool)
    static igMetaField *k_poolIndex;
    static igMetaField *k_elementSize;
    static igMetaField *k_maxSize;
    static igMetaField *k_size;
    static igMetaField *k_alignment;
    static igMetaField *k_eventTracker;
    static igMetaField *k_isActive;
    static igMetaField *k_allocationLock;
    static igMetaField *k_messageLevel;
    static igMetaField *k_poolOptionFlags;
    static igMetaEnum *getMessageLevelMetaEnum();
private:
    static igMetaEnum *MessageLevel_Meta;
public:
    static int _defaultMessageLevel;
    static int _defaultPoolOptionFlags;
    static unsigned char _instanceCount;
    virtual void initDefaults();
    inline virtual void releaseDefaults() { _instanceCount--; igMemoryPool::releaseDefaults(); }
    inline virtual void reset() {}
    inline virtual void deactivate() { _isActive = false; }
    inline virtual igResult setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory) { return g_resultFailure; }
    inline virtual bool usesAlchemyRawMemory() { return false; }
    inline virtual void *getRawMemoryForPool() const { return 0; }
    inline virtual bool usesRawMemory() const { return false; }
    virtual void userResetFields(bool resetPersistent);
    virtual void activate();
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
    virtual igEventTracker *getEventTracker();
    virtual void setEventTracker(igEventTracker *eventTracker);
    virtual int getMemoryPoolIndex();
    virtual void setMemoryPoolIndex(int index);
    virtual igResult setContainingMemoryPool(const void *mem, igMemoryPool *pool);
    virtual bool isReassignable(igMemoryPool *pool);
    virtual int getMemoryBlockMemoryPoolIndex(const void *mem);
    virtual void bootstrapInit();
    virtual long long getTotalAllocatedSizeHigh() const;
    virtual long long getTotalAllocatedSizeHighWithOverhead() const;
    virtual void *memoryOperation(void *oldMem, int newSize, unsigned short alignment);
    void lock();
    void *unlockAndReturn(void *mem);
    void unlock();
    void *igMalloc_malloc(unsigned int size);
    void igMalloc_free(void *mem);
    void *igMalloc_realloc(void *mem, unsigned int newSize);
    void *igMalloc_memalign(unsigned int alignment, unsigned int size);
    inline bool testMessageLevel(MessageLevel level) const { return _messageLevel >= level ? true : false; }
    inline int isPageAllocator() const { return (_poolOptionFlags & kPageAllocator) != 0; }
    inline int isPhysicalAllocator() const { return (_poolOptionFlags & kPhysicalAllocator) != 0; }
    inline int canHoldPoolIndex(int poolIndex) const { if (_poolIndex < 64 && poolIndex >= 64) { return 0; } return 1; }
    inline int isUseSentinels() const { return (_poolOptionFlags & kSentinels) != 0; }
    inline int isFillMemory() const { return (_poolOptionFlags & kFillMemory) != 0; }
    inline int isZeroMemory() const { return (_poolOptionFlags & kZeroMemory) != 0; }
    inline int isAssertOnMaxSizeReached() const { return (_poolOptionFlags & kAssertOnMaxSizeReached) != 0; }
    inline int isAssertOnMemoryOperation() const { return (_poolOptionFlags & kAssertOnMemoryOperation) != 0; }
};
}
}

#endif
