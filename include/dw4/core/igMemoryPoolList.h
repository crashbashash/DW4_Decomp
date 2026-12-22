#ifndef DW4_IGMEMORYPOOLLIST_H
#define DW4_IGMEMORYPOOLLIST_H

#include "dw4/core/igMemoryPoolType.h"

/* The list the memory system keeps its pools in (alchemy-kit_202309 igCore/igMemoryPoolList.h): allocated, storage
 * included, from the bootstrap pool, since it is there before the reflected lists are. */
namespace Gap {
namespace Core {
class igInternalMemoryPoolList {
public:
    igInternalMemoryPoolList();
    ~igInternalMemoryPoolList();
    static void *operator new(size_t size);
    static void operator delete(void *ptr);
    void append(igMemoryPoolView *pool);
    inline void set(int index, igMemoryPoolView *pool) { _data[index] = pool; }
    int find(igMemoryPoolView *pool) const;
    inline igMemoryPoolView *get(int index) const { return _data[index]; }
    inline int getCount() const { return _count; }

private:
    igMemoryPoolView **_data;
    int _count;
    int _size;
};
}
}

#endif
