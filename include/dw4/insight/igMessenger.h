#ifndef DW4_INSIGHT_IGMESSENGER_H
#define DW4_INSIGHT_IGMESSENGER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/insight/igMessageDispatcher.h"

namespace Gap {
namespace Insight {
/* Where messages are posted and receivers registered. 12 bytes. */
class igMessenger : public igObject {
public:
    igSmartPointer<igMessageDispatcher> _dispatcher; /* +8 */
    IG_OBJECT_DEFINE(igMessenger)
private:
    static igMetaField *k_dispatcher;
public:
    void registerReceiver(igMessageReceiver *receiver, igMetaObject *msgType) const;
    void postMessage(igMessage *msg) const;
};
}
}

#endif
