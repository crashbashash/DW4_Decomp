#ifndef DW4_BASE_IGLISTENERBASE_H
#define DW4_BASE_IGLISTENERBASE_H

#include "dw4/base/igBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 32 bytes */
class igListenerBase : public igBase {
public:
    IG_OBJECT_DEFINE(igListenerBase)
    virtual igObject *getListenedInstance();
    virtual igMetaObject *getListenedType();
    virtual void dispatch(igMessageBase *message);
};
}
}

#endif
