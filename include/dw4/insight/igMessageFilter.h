#ifndef DW4_INSIGHT_IGMESSAGEFILTER_H
#define DW4_INSIGHT_IGMESSAGEFILTER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/insight/igMessage.h"
#include "dw4/insight/igMessageReceiverList.h"

namespace Gap {
namespace Insight {
/* The receivers for one class of message. 16 bytes. */
class igMessageFilter : public igObject {
public:
    igSmartPointer<igMetaObject> _msgType;         /* +8 */
    igSmartPointer<igMessageReceiverList> _receivers; /* +12 */
    IG_OBJECT_DEFINE(igMessageFilter)
    static igMetaField *k_msgType;
    static igMetaField *k_receivers;
    virtual int acceptMessage(igMessage *msg) { return msg->isOfType(_msgType); }
};
}
}

#endif
