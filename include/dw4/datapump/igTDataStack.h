/* reflected.h comes first, outside the guard: it reads this header itself, just before the first converted class
 * deriving from the kit's template, so the template follows its parent igDataList there whichever header a
 * unit names first. */
#include "dw4/support/reflected.h"
#ifndef DW4_IGTDATASTACK_H
#define DW4_IGTDATASTACK_H

namespace Gap {
namespace Utils {

/* The kit's typed stack (igUtils/igTDataStack.h): igDataList's storage read as an array of T whose last item is the
 * top. */
template <class T> class igTDataStack : public Gap::Core::igDataList {
private:
    typedef Gap::Core::igDataList Parent;
public:
    inline void setCapacityToCount() {
        if (_capacity > _count) {
            Parent::setCapacity(_count, sizeof(T));
        }
    }
    inline bool isEmpty() const { return _count == 0; }
    inline T &getTop() const { return ((T *)_data)[_count - 1]; }
    inline T &get(unsigned int index) const { return ((T *)_data)[index]; }
    inline int push(const T &item) {
        const int count = _count;
        if (count < _capacity) {
            _count = getCount() + 1; /* the kit writes _count++; retail reads the count again */
        } else {
            Parent::resizeAndSetCount(count + 1, sizeof(T));
        }
        ((T *)_data)[count] = item;
        return count;
    }
    inline void setTop(const T &item) { ((T *)_data)[_count - 1] = item; }
    inline T pop() {
        _count--;
        return ((T *)_data)[_count];
    }
    inline void drop() { _count--; }
    inline void reset() { _count = 0; }
    inline virtual void trimCapacity() { setCapacityToCount(); }
};
}
}

#endif
