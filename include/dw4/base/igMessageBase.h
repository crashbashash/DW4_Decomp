#ifndef DW4_BASE_IGMESSAGEBASE_H
#define DW4_BASE_IGMESSAGEBASE_H

#include "dw4/base/igBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* A message for listeners. 32 bytes. */
class igMessageBase : public igBase {
public:
    IG_OBJECT_DEFINE(igMessageBase)
};
}
}

#endif
