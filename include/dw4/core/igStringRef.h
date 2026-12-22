#ifndef DW4_IGSTRINGREF_H
#define DW4_IGSTRINGREF_H

#include "dw4/support/gap_classes.h"

#include "dw4/core/igInternalStringPool.h"

/* igStringRef (alchemy-kit_202309 igCore/igStringRef.h): a counted reference to a string of the shared pool.
 * Constructing or assigning from characters interns them; copies share the string and count it. */

/* Both write the item's count themselves, a level of inlining less than igStringPoolItem::ref and release: that
 * decides which copies retail has out of line. */
static inline void retainString(const char *string) {
    if (string != 0) {
        Gap::Core::igStringPoolItemId item = (Gap::Core::igStringPoolItemId)string - 1;
        item->_refCount = item->_refCount + 1;
    }
}
static inline void releaseString(const char *string) {
    if (string != 0) {
        Gap::Core::igStringPoolItemId item = (Gap::Core::igStringPoolItemId)string - 1;
        int count = item->_refCount - 1;
        item->_refCount = count;
        if (count == 0) {
            item->_pool->internalRelease(item);
        }
    }
}
struct igStringRef {
    char *p;
    igStringRef() : p(0) {}
    igStringRef(const char *chars) {
        char *interned;
        if (chars == 0) {
            interned = 0;
        } else {
            interned = (char *)Gap::Core::igInternalStringPool::getDefault()->setString(chars);
        }
        p = interned;
    }
    igStringRef(const igStringRef &other) : p(other.p) { retainString(p); }
    ~igStringRef() { release(); }
    void ref() const {
        if (p != 0) {
            Gap::Core::igStringPoolItemId item = (Gap::Core::igStringPoolItemId)p - 1;
            item->_refCount = item->_refCount + 1;
        }
    }
    void release() const {
        if (p != 0) {
            Gap::Core::igStringPoolItemId item = (Gap::Core::igStringPoolItemId)p - 1;
            if (--item->_refCount == 0) {
                item->_pool->internalRelease(item);
            }
        }
    }
    igStringRef &operator=(const igStringRef &other) {
        retainString(other.p);
        releaseString(p);
        p = other.p;
        return *this;
    }
    igStringRef &operator=(const char *chars) {
        char *interned = (char *)Gap::Core::igInternalStringPool::getDefault()->setString(chars);
        releaseString(p);
        p = interned;
        return *this;
    }
    operator const char *() const { return p; }
    /* The order of the sorted string lists, by address. */
    bool operator<(const igStringRef &other) const { return getId() < other.getId(); }
    bool operator>(const igStringRef &other) const { return getId() > other.getId(); }
    Gap::Core::igStringPoolItemId getId() const { return (Gap::Core::igStringPoolItemId)p - 1; }
};

/* The list read that hands out an igStringRef with a reference taken for it. */

#endif
