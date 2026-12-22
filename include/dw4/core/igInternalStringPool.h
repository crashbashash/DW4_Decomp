#ifndef DW4_CORE_IGINTERNALSTRINGPOOL_H
#define DW4_CORE_IGINTERNALSTRINGPOOL_H

#include "dw4/support/gap_classes.h"

/* The interned strings (alchemy-kit_202309 igCore/igInternalStringPool.h, igStringPoolAlgorithm.h,
 * igStringPoolContainer.h, igStringPoolItem.h): a sorted table of the strings, and the containers their text is
 * stored in. Each text follows its item, which counts the references to it. */
struct igStringRef;
static inline void retainString(const char *string);
static inline void releaseString(const char *string);

namespace Gap {
namespace Core {

class igSemaphore;
class igInternalStringPool;
class igStringPoolAlgorithm;
class igStringPoolItem;

/* A block of string storage. The free blocks are chained by their ends: the four bytes before an end hold the
 * distance to the next free end and the block's length, in words. */
class igStringPoolContainer {
private:
    igStringPoolAlgorithm *_items;
    igStringPoolContainer *_next;
    igStringPoolContainer *_previous;
    unsigned int _poolSize;
    char *_memoryPool;
    char *_endOfMemoryPool;
    char *_firstFreeBlock;
    int _maxAvailableSize; /* of the free blocks; -1 when it has to be looked up */
    bool _empty;

public:
    void *operator new(unsigned int size, igMemoryPool *mp);
    void operator delete(void *ptr);
    igStringPoolContainer(igStringPoolContainer *previous, igStringPoolAlgorithm *items, unsigned int size);
    ~igStringPoolContainer();
    char *mallocString(unsigned int nonPaddedSize, igStringPoolContainer **pool, igStringPoolItem **id);
    void internalRelease(const igStringPoolItem *id);
    inline igStringPoolContainer *getNext() const { return _next; }
    inline igStringPoolContainer *getPrevious() const { return _previous; }
    inline void setNext(igStringPoolContainer *next) {
        _next = next;
        if (_next) _next->_previous = this;
    }

private:
    void initPool();
    void destroyPool();
    char *reserveMemory(unsigned int paddedSize);
    void freeMemory(char *memory, unsigned int nonPaddedSize);
    int collapseFreeBlocks(char *previous, char *first, char *second);
};

/* The record in front of a string's text. */
class igStringPoolItem {
private:
    friend struct ::igStringRef;
    friend void ::retainString(const char *string);
    friend void ::releaseString(const char *string);
    igStringPoolContainer *_pool;
    mutable unsigned int _refCount;

public:
    void set(igStringPoolContainer *pool) {
        _pool = pool;
        _refCount = 1;
    }
    inline const char *getString() const { return (const char *)(this + 1); }
    inline igStringPoolContainer *getPool() const { return _pool; }
    inline void ref() const { ++_refCount; }
    inline void release() const {
        if (--_refCount == 0) {
            _pool->internalRelease(this);
        }
    }
    inline unsigned int getRefCount() const { return _refCount; }
};
typedef const igStringPoolItem *igStringPoolItemId;

/* The table: the items in the order of their text. */
class igStringPoolAlgorithm {
private:
    igInternalStringPool *_pool;
    unsigned int _count;
    unsigned int _powerOfTwo; /* the search's first step */
    unsigned int _capacity;
    igStringPoolItem **_items;
    int _emptyPages;
    static igSemaphore *_objectLock;

public:
    void *operator new(unsigned int size, igMemoryPool *mp);
    void operator delete(void *ptr);
    igStringPoolAlgorithm(igInternalStringPool *pool, unsigned int size);
    ~igStringPoolAlgorithm();
    static void enableLock(bool enable);
    inline igInternalStringPool *getStringPool() const { return _pool; }
    const char *containsString(const char *string);
    igStringPoolItem *setString(igStringPoolItem *id, igStringPoolContainer *storage, const char *mem);
    void destruct(igStringPoolItemId id);
    void reportEmptyContainer(igStringPoolContainer *page);

private:
    bool searchForString(const char *string, const char **location, unsigned int *position);
    void remove(unsigned int position);
    void insert(igStringPoolItem *item, unsigned int position);
};

class igInternalStringPool {
private:
    static igInternalStringPool *_defaultStringPool;
    igStringPoolAlgorithm *_items;
    igStringPoolContainer *_storage;
    unsigned int _poolSize;
    igMemoryPool *_memoryPool;

public:
    void *operator new(unsigned int size);
    static inline void *operator new(unsigned int, void *memory) { return memory; }
    void operator delete(void *ptr);
    igInternalStringPool();
    ~igInternalStringPool();
    /* matching construct: `new igInternalStringPool` written out. Its cleanup for a constructor that throws, which
     * units built with exceptions emit a table for, is not in retail. */
    static igInternalStringPool *getDefault() {
        if (_defaultStringPool == 0) {
            _defaultStringPool = new (operator new(sizeof(igInternalStringPool))) igInternalStringPool;
        }
        return _defaultStringPool;
    }
    const char *setString(const char *string);
    igMemoryPool *getMemoryPool() { return _memoryPool; }

protected:
    friend class igStringPoolAlgorithm;
    inline igStringPoolContainer *getContainer() { return _storage; }
    inline void setContainer(igStringPoolContainer *page) { _storage = page; }
    void removeStringPool();
};
}
}

#endif
