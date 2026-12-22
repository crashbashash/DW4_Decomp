#ifndef DW4_CORE_IGSTACKMEMORYPOOL_H
#define DW4_CORE_IGSTACKMEMORYPOOL_H

#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igEventTracker.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Core {
/* A pool that hands out one block after the other. A freed block can be used again when all behind it are free as
 * well. 152 bytes. */
class igStackMemoryPool : public igMemoryPool {
public:
    unsigned short _alignment;                     /* +112 */
    char _pad114[2];
    void *_rawMemory;                              /* +116 */
    unsigned long long _totalSize;                 /* +120 */
    unsigned int _elementSize;                     /* +128 */
    unsigned int _stackPtr;                        /* +132 */
    unsigned int _nextInt;                         /* +136 */
    bool _isActive;                                /* +140 */
    bool _isAlchemyMemory;                         /* +141 */
    char _pad142[2];
    int _poolIndex;                                /* +144 */
    igSmartPointer<igEventTracker> _eventTracker;  /* +148 */
    IG_OBJECT_DEFINE(igStackMemoryPool)
    static igMetaField *k_alignment;
    static igMetaField *k_rawMemory;
    static igMetaField *k_totalSize;
    static igMetaField *k_elementSize;
    static igMetaField *k_stackPtr;
    static igMetaField *k_nextInt;
    static igMetaField *k_isActive;
    static igMetaField *k_isAlchemyMemory;
    static igMetaField *k_poolIndex;
    static igMetaField *k_eventTracker;
    virtual igResult setRawMemoryForPool(void *rawMemory, long long bytes, bool isAlchemyMemory);
    inline virtual bool usesAlchemyRawMemory() { return _isAlchemyMemory; }
    virtual void *getRawMemoryForPool() const;
    inline virtual bool usesRawMemory() const { return true; }
    virtual void activate();
    virtual void reset();
    virtual void deactivate();
    virtual bool isActive() const;
    virtual igResult setPoolSize(long long bytes);
    virtual long long getPoolSize() const;
    virtual igResult setAlignment(unsigned short bytes);
    virtual unsigned short getAlignment() const;
    virtual igResult setElementSize(unsigned int bytes);
    virtual unsigned int getElementSize() const;
    inline virtual igResult setMaxSize(long long bytes) { return g_resultFailure; }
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
    inline virtual bool implementsGetMemorySize() const { return true; }
    virtual unsigned int getMemorySize(const void *mem) const;
    virtual bool contains(const void *mem) const;
    virtual void dump(unsigned int bytesPerGrouping, unsigned int groupingsPerLine, unsigned int digitsOfAddr, const char *filename);
    virtual igEventTracker *getEventTracker();
    virtual void setEventTracker(igEventTracker *eventTracker);
    virtual int getMemoryPoolIndex();
    virtual void setMemoryPoolIndex(int index);
    virtual void loadPoolMemoryMap(igPointerList *memoryMap);
};
}
}

#endif
