#ifndef DW4_INSIGHT_IGMESSAGE_H
#define DW4_INSIGHT_IGMESSAGE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Insight {
/* 8 bytes */
class igMessage : public igObject {
public:
    IG_OBJECT_DEFINE(igMessage)
};
}
}

#endif
