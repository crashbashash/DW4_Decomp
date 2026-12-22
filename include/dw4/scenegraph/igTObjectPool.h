/* reflected.h comes first, outside the guard: it reads this header itself, just before the first converted class
 * deriving from the kit's template, so the template follows its parent igObjectPool there whichever header a
 * unit names first. */
#include "dw4/support/reflected.h"
#ifndef DW4_IGTOBJECTPOOL_H
#define DW4_IGTOBJECTPOOL_H

namespace Gap {
namespace Sg {

/* The kit's typed object pool (alchemy-kit_202309 igCore/igTObjectPool.h): the next free T, made when the pool has
 * none left. DW4's pool takes the class's create function where the kit's takes its meta object. */
template <class T> class igTObjectPool : public igObjectPool {
private:
    typedef igObject *(*CreateFunction)(igMemoryPoolView *pool);
public:
    inline T *allocate() {
        if (_freeIndex >= _count) {
            grow((CreateFunction)T::_instantiateFromPool);
        }
        return (T *)get(_freeIndex++);
    }
    inline void deallocate(T *obj) { igObjectPool::deallocate(obj); }
    inline bool isEmpty() const { return _freeIndex == 0; }
    inline int getAllocatedCount() const { return _freeIndex; }
};
}
}

#endif
