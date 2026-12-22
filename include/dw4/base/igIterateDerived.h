#ifndef DW4_BASE_IGITERATEDERIVED_H
#define DW4_BASE_IGITERATEDERIVED_H

#include "dw4/base/igIterator.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Opt {
/* Goes through a class and the ones derived from it. 16 bytes. */
class igIterateDerived : public igIterator {
public:
    igSmartPointer< ::igMetaObject> _iterated;     /* +8 */
    int _current;                                  /* +12 */
    IG_OBJECT_DEFINE(igIterateDerived)
private:
    static igMetaField *k_iterated;
public:
    static igMetaField *k_current;
    igMetaObject *begin(igMetaObject *meta);
    igMetaObject *getCurrent();
    bool next();
    igMetaObject *getNext();
};
}
}

#endif
