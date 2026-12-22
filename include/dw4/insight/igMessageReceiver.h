#ifndef DW4_INSIGHT_IGMESSAGERECEIVER_H
#define DW4_INSIGHT_IGMESSAGERECEIVER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Insight {
/* 8 bytes */
class igMessageReceiver : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igMessageReceiver)
    virtual void messageHandler(igMessage *msg) = 0;
};
}
}

#endif
