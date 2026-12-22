#ifndef DW4_CORE_IGMEMORYPOOLLIST_H
#define DW4_CORE_IGMEMORYPOOLLIST_H

#include <stddef.h>
#include "dw4/support/gap_classes.h"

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
    void append(igMemoryPool *pool);
    inline void set(int index, igMemoryPool *pool) { _data[index] = pool; }
    int find(igMemoryPool *pool) const;
    inline igMemoryPool *get(int index) const { return _data[index]; }
    inline int getCount() const { return _count; }

private:
    igMemoryPool **_data;
    int _count;
    int _size;
};
}
}

#endif
