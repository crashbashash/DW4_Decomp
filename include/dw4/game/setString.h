#ifndef DW4_SETSTRING_H
#define DW4_SETSTRING_H

#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"

/* `object->*field = text` for a string field.
 * matching construct: retail keeps the object, not the field's address, across the calls; igStringRef's own assignment
 * keeps the address */
template <class T> static inline void setString(T *object, igStringRef T::*field, const char *text) {
    char *interned = (char *)Gap::Core::igInternalStringPool::getDefault()->setString(text);
    releaseString((object->*field).p);
    (object->*field).p = interned;
}

/* The same for an object held by a smart pointer.
 * matching construct: the object's pointer, numbered after the string, takes the first register */
template <class T> static inline void setString(const igSmartPointer<T> &object, igStringRef T::*field, const char *text) {
    char *interned;
    T *target = object.p;
    interned = (char *)Gap::Core::igInternalStringPool::getDefault()->setString(text);
    releaseString((target->*field).p);
    (target->*field).p = interned;
}

#endif
