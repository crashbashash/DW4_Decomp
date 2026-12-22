#ifndef DW4_INSIGHT_IGMESSAGERECEIVERLIST_H
#define DW4_INSIGHT_IGMESSAGERECEIVERLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/insight/igMessageReceiver.h"

namespace Gap {
namespace Insight {
/* 20 bytes */
class igMessageReceiverList : public Core::igTObjectList<igMessageReceiver> {
public:
    IG_OBJECT_DEFINE(igMessageReceiverList)
};
}
}

#endif
