/* reflected.h comes first, outside the guard: it reads this header itself, just before the first converted class
 * deriving from the kit's template, so the template follows its parent igDataList there whichever header a
 * unit names first. */
#include "dw4/support/reflected.h"
#ifndef DW4_IGTDATANOOPERATORLIST_H
#define DW4_IGTDATANOOPERATORLIST_H
#include <string.h>

namespace Gap {
namespace Core {

/* The kit's list of a T without comparison operators (alchemy-kit_202309 igCore/igTDataList.h): igTDataList without
 * the members that compare items, which take a comparison function here. */
template <class T> class igTDataNoOperatorList : public igDataList {
private:
    typedef igDataList Parent;
    inline T *getArrayInternal() const { return (T *)_data; }
public:
    inline void setCount(int newCount) {
        if (!(newCount >= 0)) {
            return;
        }
        if (newCount <= _capacity) {
            _count = newCount;
            return;
        }
        Parent::resizeAndSetCount(newCount, sizeof(T));
    }
    inline void setCapacity(int newCapacity) {
        if (!(newCapacity >= _count)) {
            return;
        }
        Parent::setCapacity(newCapacity, sizeof(T));
    }
    inline void setCapacityToCount() {
        if (_capacity > _count) {
            Parent::setCapacity(_count, sizeof(T));
        }
    }
    inline const T *getArray() const { return (const T *)_data; }
    inline T &get(int index) const { return getArrayInternal()[index]; }
    inline void clearAll() {
        if (_count != 0) {
            memset(_data, 0, _count * sizeof(T));
        }
    }
    inline int sortedFind(const T &value, igCompareFunction *compare) const {
        if (sizeof(T) == 4) {
            return Parent::sortedFind4((const unsigned char *)&value, compare);
        } else {
            return Parent::sortedFind((const unsigned char *)&value, compare, sizeof(T));
        }
    }
    inline virtual void trimCapacity() { setCapacityToCount(); }
    inline virtual int getElementSize() const { return sizeof(T); }
};
}
}

#endif
