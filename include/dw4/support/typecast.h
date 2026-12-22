/* Checked casts from igObject to a class derived from it. They must stay inlined static helpers in a header: the
 * retail code has the test expanded inline (a `b` over the null arm). */
#ifndef DW4_SUPPORT_TYPECAST_H
#define DW4_SUPPORT_TYPECAST_H

#include "dw4/support/gap_classes.h"
#include "dw4/core/igObject.h"
/* `object`, or 0 when it is not of the class whose metaobject the variable holds. */
static inline char *dw4_cast_or_null(char *object, igMetaObject **meta) {
    if (object != 0 && ((igObject *)object)->isOfType(*meta) != 0) {
        return object;
    }
    return 0;
}
/* The same for a class with a getClassMeta(): `object` as a T, or 0. */
template <class T> static inline T *dw4_cast_or_null(igObject *object) {
    if (object != 0 && object->isOfType(T::getClassMeta()) != 0) {
        return (T *)object;
    }
    return 0;
}
#endif
