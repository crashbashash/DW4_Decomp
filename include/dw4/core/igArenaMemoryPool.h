#ifndef DW4_CORE_IGARENAMEMORYPOOL_H
#define DW4_CORE_IGARENAMEMORYPOOL_H

#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igEventTracker.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/core/igSmartPointer.h"

struct igArenaChunk;
struct igArenaState;

namespace Gap {
namespace Core {
/* The general-purpose pool, Doug Lea's allocator on memory of its own (docs/engine/arena-allocator.md). 208 bytes. */
class igArenaMemoryPool : public igMemoryPool {
public:
    enum ArenaMemoryPoolFlags { kSentinels = 1, kFillMemory = 2, kZeroMemory = 4, kAutoLock = 8, kContiguous = 16, kAssertOnMaxSizeReached = 32, kAssertOnPreSizeReached = 64, kAssertOnSystemMemoryExhausted = 128, kAssertOnMemoryOperation = 256, kInhibitArenaCountMessage = 512 };
    enum MessageLevel { kNoMessages, kErrorMessages, kWarningMessages, kNotifications };
    enum HeapIntegrityCheckLevel { kNoChecking, kLightChecking, kModerateChecking, kHeavyChecking };
    enum EAllocationTypeFlag { kAllocation = 1, kDeallocation = 2, kReallocation = 4, kAllocationTypeAny = 7 };
    enum ETriggerFlag { kIndexTrigger = 1, kAddressTrigger = 2, kSizeTrigger = 4, kOrdinalTrigger = 8, kEventTrackerOrdinalTrigger = 16 };
    typedef void (*igMemoryTriggerCheckCallback)(igArenaMemoryPool *pool, int allocationFlags, void *address, int size);
    typedef void (*igMemoryTriggerHandlerCallback)(igArenaMemoryPool *pool, int allocationFlags, void *address, int size, int ordinal, int eventTrackerOrdinal, int triggerFlags);
    igArenaState *_arenaState;                     /* +112 */
    bool _isActive;                                /* +116 */
    char _pad117[3];
    igSmartPointer<igSemaphore> _allocationLock;   /* +120 */
    void *_rawMemory;                              /* +124 */
    bool _isAlchemyMemory;                         /* +128 */
    char _pad129[7];
    unsigned long long _systemAllocated;           /* +136 */
    unsigned int _elementSize;                     /* +144 */
    char _pad148[4];
    unsigned long long _maxSize;                   /* +152 */
    unsigned long long _size;                      /* +160 */
    unsigned int _preSize;                         /* +168 */
    unsigned short _alignment;                     /* +172 */
    char _pad174[2];
    igSmartPointer<igEventTracker> _eventTracker;  /* +176 */
    int _poolIndex;                                /* +180 */
    HeapIntegrityCheckLevel _heapIntegrityCheckLevel; /* +184 */
    MessageLevel _messageLevel;                    /* +188 */
    int _poolOptionFlags;                          /* +192 */
    int _poolPreSized;                             /* +196 */
    unsigned int _smallestChunkSize;               /* +200 */
    char _pad204[4];
    IG_BOOTSTRAP_OBJECT_DEFINE(igArenaMemoryPool)
    static igMetaField *k_arenaState;
    static igMetaField *k_rawMemory;
    static igMetaField *k_isAlchemyMemory;
    static igMetaField *k_systemAllocated;
    static igMetaField *k_elementSize;
    static igMetaField *k_maxSize;
    static igMetaField *k_size;
    static igMetaField *k_preSize;
    static igMetaField *k_alignment;
    static igMetaField *k_eventTracker;
    static igMetaField *k_isActive;
    static igMetaField *k_allocationLock;
    static igMetaField *k_poolIndex;
    static igMetaField *k_heapIntegrityCheckLevel;
    static igMetaField *k_messageLevel;
    static igMetaField *k_poolOptionFlags;
    static igMetaField *k_poolPreSized;
    static igMetaField *k_smallestChunkSize;
    static igMetaEnum *getArenaMemoryPoolFlagsMetaEnum();
private:
    static igMetaEnum *ArenaMemoryPoolFlags_Meta;
public:
    static igMetaEnum *getMessageLevelMetaEnum();
private:
    static igMetaEnum *MessageLevel_Meta;
public:
    static int _defaultMessageLevel;
    static int _defaultPoolOptionFlags;
    static igMetaEnum *getHeapIntegrityCheckLevelMetaEnum();
private:
    static igMetaEnum *HeapIntegrityCheckLevel_Meta;
public:
    static int _defaultHeapIntegrityCheckLevel;
    static int _instanceCount;
    static int _checkAllocationType;
    static int _checkPoolIndex;
    static void *_checkAddress;
    static int _checkSize;
    static int _checkOrdinal;
    static int _checkEventTrackerOrdinal;
    static int _memoryOperationOrdinal;
    static int _checkTriggerFlags;
    static igMemoryTriggerCheckCallback _triggerCheckCallback;
    static igMemoryTriggerHandlerCallback _triggerHandlerCallback;
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userDeallocateFields();
    virtual void userResetFields(bool resetPersistent);
    virtual igResult setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory);
    virtual bool usesAlchemyRawMemory();
    virtual void *getRawMemoryForPool() const;
    virtual bool trim(bool evenPresized);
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
    virtual igResult setPreSize(unsigned int bytes);
    virtual unsigned int getPreSize() const;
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
    virtual igResult setContainingMemoryPool(const void *mem, igMemoryPool *pool);
    virtual bool isReassignable(igMemoryPool *pool);
    virtual int getMemoryBlockMemoryPoolIndex(const void *mem);
    virtual void loadPoolMemoryMap(igPointerList *memoryMap);
    virtual void bootstrapInit();
    virtual void bootstrapReset();
    virtual long long getTotalAllocatedSizeHigh() const;
    virtual long long getTotalAllocatedSizeHighWithOverhead() const;
    virtual long long getTotalArenaSize() const;
    virtual igResult checkHeap();
    virtual igResult checkHeapInternal();
    virtual void *memoryOperation(void *oldMem, int newSize, unsigned short alignment);
    virtual void *arenaAllocate(void *addressHint, int size);
    virtual igResult arenaDeallocate(void *address, int size);
    virtual void *arenaTop();
    virtual void setPrivateArenaState();
    virtual const void *getLowestAddress() const;
    virtual const void *getHighestAddress() const;
    virtual void arenaBlockManagement(void *address, int size);
    void lock();
    void *unlockAndReturn(void *mem);
    void unlock();
    void setPoolOptionFlags(int flags);
    int getArenaCount() const;
    int getArenaCountHigh() const;
    void *igArenaSystemMalloc(unsigned int nb, unsigned int rb);
    int igArenaSystemTrim(unsigned int pad, bool evenPresized);
    igResult trimArenaBlock(int index, igArenaChunk *start, igArenaChunk *end);
    igResult trimFreeBlockRange(igArenaChunk *start, igArenaChunk *end);
    void *igArena_malloc(unsigned int bytes);
    void igArena_free(void *mem);
    void consolidate();
    void *igArena_realloc(void *oldmem, unsigned int bytes);
    void *igArena_memalign(unsigned int alignment, unsigned int bytes);
    void igArenaInitState();
    void igArenaDoCheckChunk(igArenaChunk *p);
    void igArenaDoCheckFreeChunk(igArenaChunk *p);
    void igArenaDoCheckInUseChunk(igArenaChunk *p);
    void igArenaDoCheckRemallocedChunk(igArenaChunk *p, unsigned int s);
    void igArenaDoCheckMallocedChunk(igArenaChunk *p, unsigned int s);
    void igArenaDoCheckMallocState();
    igResult checkArena();
    igResult checkArenaBlock(int index, igArenaChunk *start, igArenaChunk *end);
    void displayOutstandingAllocationsBlock(int index, igArenaChunk *start, igArenaChunk *end);
    inline bool testHeapIntegrityCheckLevel(HeapIntegrityCheckLevel level) const { return _heapIntegrityCheckLevel >= level ? true : false; }
    inline bool testMessageLevel(MessageLevel level) const { return _messageLevel >= level ? true : false; }
    inline int isUseSentinels() const { return (_poolOptionFlags & kSentinels) != 0; }
    inline int isFillMemory() const { return (_poolOptionFlags & kFillMemory) != 0; }
    inline int isZeroMemory() const { return (_poolOptionFlags & kZeroMemory) != 0; }
    inline int isAssertOnMaxSizeReached() const { return (_poolOptionFlags & kAssertOnMaxSizeReached) != 0; }
    inline int isAssertOnSystemMemoryExhausted() const { return (_poolOptionFlags & kAssertOnSystemMemoryExhausted) != 0; }
    inline int isAssertOnMemoryOperation() const { return (_poolOptionFlags & kAssertOnMemoryOperation) != 0; }
    inline int canHoldPoolIndex(int poolIndex) const { if (_poolIndex < 64 && poolIndex >= 64) { return 0; } return 1; } /* our name */
};
}
}

#endif
