#ifndef DW4_BASE_IGLISTENERBASE_H
#define DW4_BASE_IGLISTENERBASE_H

#include "dw4/base/igBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* Gets the messages about an object or about a class. 32 bytes. */
class igListenerBase : public igBase {
public:
    IG_OBJECT_DEFINE(igListenerBase)
    inline virtual igObject *getListenedInstance() { return 0; }
    inline virtual igMetaObject *getListenedType() { return 0; }
    inline virtual void dispatch(igMessageBase *message) {}
};
}
}

#endif
