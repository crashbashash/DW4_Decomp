#ifndef DW4_INSIGHT_IGMESSAGEDISPATCHER_H
#define DW4_INSIGHT_IGMESSAGEDISPATCHER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Insight {
/* Passes messages on to their receivers. 8 bytes. */
class igMessageDispatcher : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igMessageDispatcher)
    virtual void addFiltering(igMessageReceiver *receiver, igMetaObject *msgType) = 0;
    virtual void addFiltering(igMessageReceiver *receiver, igMessageFilter *msgFilter) = 0;
    virtual void removeFiltering(igMessageReceiver *receiver) = 0;
    virtual void removeFiltering(igMessageReceiver *receiver, igMetaObject *msgType) = 0;
    virtual void removeFiltering(igMessageReceiver *receiver, igMessageFilter *msgFilter) = 0;
    virtual void postMessage(igMessage *msg) const = 0;
};
}
}

#endif
