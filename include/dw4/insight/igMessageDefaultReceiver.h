#ifndef DW4_INSIGHT_IGMESSAGEDEFAULTRECEIVER_H
#define DW4_INSIGHT_IGMESSAGEDEFAULTRECEIVER_H

#include "dw4/insight/igMessageReceiver.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Insight {
/* Passes messages on to a member function of an object. 24 bytes. */
class igMessageDefaultReceiver : public igMessageReceiver {
public:
    igSmartPointer<igObject> _msgHandler;          /* +8 */
    igMessageHandlerFunction _msgHandlerFunc;      /* +12 */
    IG_OBJECT_DEFINE(igMessageDefaultReceiver)
    static igMetaField *k_msgHandler;
    static igMetaField *k_msgHandlerFunc;
    inline void setMessageHandling(igObject *msgHandler, igMessageHandlerFunction msgHandlerFunc) {
        _msgHandler = msgHandler;
        _msgHandlerFunc = msgHandlerFunc;
    }
    virtual void messageHandler(igMessage *msg);
};
}
}

#endif
