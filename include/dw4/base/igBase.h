#ifndef DW4_BASE_IGBASE_H
#define DW4_BASE_IGBASE_H

#include "dw4/base/igInterfaced.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 32 bytes */
class igBase : public igInterfaced {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igBase)
};
}
}

#endif
