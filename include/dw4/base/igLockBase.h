#ifndef DW4_BASE_IGLOCKBASE_H
#define DW4_BASE_IGLOCKBASE_H

#include "dw4/base/igInterfaced.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* Says whether an object must not be changed. 32 bytes. */
class igLockBase : public igInterfaced {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igLockBase)
    virtual bool isLocked(igObject *instance) = 0;
};
}
}

#endif
