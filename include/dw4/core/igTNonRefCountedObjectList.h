#ifndef DW4_CORE_IGTNONREFCOUNTEDOBJECTLIST_H
#define DW4_CORE_IGTNONREFCOUNTEDOBJECTLIST_H

#include "dw4/core/igNonRefCountedObjectList.h"

namespace Gap {
namespace Core {

/* The kit's typed list of unretained objects (alchemy-kit_202309 igCore/igTNonRefCountedObjectList.h): the
 * element type T's meta (the kit's getElementType, DW4's slot getElementType). It adds no fields; its vtable is
 * the compiler's and referenced by nothing, since a derived class's constructor stamps only its own. */
template <class T> class igTNonRefCountedObjectList : public igNonRefCountedObjectList {
public:
    inline T *const *getArray() const { return (T *const *)igNonRefCountedObjectList::getArray(); }
    inline T *get(int index) const { return (T *)igNonRefCountedObjectList::get(index); }
    inline void set(int index, T *object) { igNonRefCountedObjectList::set(index, object); }
    inline void append(T *object) { igNonRefCountedObjectList::append(object); }
    inline void append(int numObjects, T *const *objects) {
        igNonRefCountedObjectList::append(numObjects, (igObject *const *)objects);
    }
    inline int find(const T *obj, int startIndex = 0) const {
        return igNonRefCountedObjectList::find((igObject *const &)obj, startIndex);
    }
    inline virtual igMetaObject *getElementType() const { return T::getClassMeta(); }
    inline int sortedFind(const T *obj) const {
        return igNonRefCountedObjectList::sortedFind((igObject *const &)obj);
    }
    inline int sortedAdd(T *obj) { return igNonRefCountedObjectList::sortedAdd((igObject *)obj); }
    inline igResult removeByValue(const T *obj, int startIndex = 0) {
        return igNonRefCountedObjectList::removeByValue((igObject *const &)obj, startIndex);
    }
};
}
}

#endif
