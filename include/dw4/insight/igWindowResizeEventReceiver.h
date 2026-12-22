#ifndef DW4_INSIGHT_IGWINDOWRESIZEEVENTRECEIVER_H
#define DW4_INSIGHT_IGWINDOWRESIZEEVENTRECEIVER_H

#include "dw4/gui/igEventReceiver.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Insight {
/* Tells the core that the window has another size. 12 bytes. */
class igWindowResizeEventReceiver : public igEventReceiver {
public:
    igInsightCore *_insightCore;                   /* +8 */
    IG_OBJECT_DEFINE(igWindowResizeEventReceiver)
private:
    static igMetaField *k_insightCore;
public:
    inline void setInsightCore(igInsightCore *insightCoreParam) { _insightCore = insightCoreParam; }
    virtual bool windowResizeEvent(int width, int height);
};
}
}

#endif
