#ifndef DW4_BASE_IGITERATEFIELD_H
#define DW4_BASE_IGITERATEFIELD_H

#include "dw4/base/igIterator.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Opt {
/* Goes through the fields of a class. 16 bytes. */
class igIterateField : public igIterator {
public:
    igSmartPointer< ::igMetaObject> _iterated;     /* +8 */
    int _current;                                  /* +12 */
    IG_OBJECT_DEFINE(igIterateField)
private:
    static igMetaField *k_iterated;
public:
    static igMetaField *k_current;
    igMetaField *begin(igMetaObject *meta);
    igMetaField *getCurrent();
    igMetaField *getNext();
};
}
}

#endif
