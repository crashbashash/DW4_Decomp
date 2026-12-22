#ifndef DW4_BASE_IGINTERFACE_H
#define DW4_BASE_IGINTERFACE_H

#include "dw4/base/igInterfaced.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 32 bytes */
class igInterface : public igInterfaced {
public:
    IG_OBJECT_DEFINE(igInterface)
};
}
}

#endif
