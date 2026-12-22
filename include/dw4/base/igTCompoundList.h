/* reflected.h comes first, outside the guard: it reads this header itself, just before the first converted class
 * deriving from the kit's template, so the template follows its parent igCompoundList there whichever header a
 * unit names first. */
#include "dw4/support/reflected.h"
#ifndef DW4_IGTCOMPOUNDLIST_H
#define DW4_IGTCOMPOUNDLIST_H
#include "dw4/base/igItemDataBase.h"

namespace Gap {
namespace Opt {

inline int GetCompoundListMaxDoubleCapacity() { return 1024; }
inline int GetCompoundListInitialCapacity() { return 1024; }

/* The kit's list of structures held by value (igOpt/igTCompoundList.h), which constructs and destroys its items as the
 * count changes. */
template <class T> class igTCompoundList : public igCompoundList {
public:
    inline T *getArrayInternal() const { return (T *)_data; }
    inline virtual void userDeallocateFields() {
        setCount(0);
        igObject::userDeallocateFields();
    }
private:
    inline void setArrayInternal(unsigned char *data) { _data = data; }
    inline int computeNewCapacity(int newCount) {
        const int count = getCount();
        if (count == 0) {
            return GetCompoundListInitialCapacity();
        }
        const int increment = (newCount - count) / GetCompoundListMaxDoubleCapacity();
        const int newCapacity = increment ? count + (increment + 1) * GetCompoundListMaxDoubleCapacity() : count * 2;
        return newCapacity;
    }
    inline void resizeAndSetCount(int newCount) {
        if (newCount <= _capacity) {
            _count = newCount;
            return;
        }
        const int newCapacity = computeNewCapacity(newCount);
        setCapacity(newCapacity);
        _count = newCount;
    }
public:
    inline int getCount() const { return _count; }
    inline void setCount(int newCount) {
        const int oldCount = _count;
        resizeAndSetCount(newCount);
        T *first = &getArrayInternal()[oldCount];
        T *last = &getArrayInternal()[newCount];
        {
            for (T *i = first; i < last; i++) {
                new (i) T();
            }
        }
        {
            for (T *i = last; i < first; i++) {
                i->~T();
            }
        }
    }
    inline void setCapacity(int newCapacity) {
        setArrayInternal((unsigned char *)realloc(getArrayInternal(), newCapacity * sizeof(T)));
        _capacity = newCapacity;
    }
    inline void setCapacityToCount() {
        if (_capacity > _count) {
            if (_count != 0) {
                setCapacity(_count);
            } else {
                free(getArrayInternal());
                setArrayInternal(0);
                _capacity = _count;
            }
        }
    }
    inline virtual void clean() { setCapacityToCount(); }
};
}
}

#endif
