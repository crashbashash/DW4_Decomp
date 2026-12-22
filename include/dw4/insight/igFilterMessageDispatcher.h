#ifndef DW4_INSIGHT_IGFILTERMESSAGEDISPATCHER_H
#define DW4_INSIGHT_IGFILTERMESSAGEDISPATCHER_H

#include "dw4/insight/igMessageDispatcher.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/insight/igMessageFilterList.h"

namespace Gap {
namespace Insight {
/* Passes a message to the receivers registered for its class. 16 bytes. */
class igFilterMessageDispatcher : public igMessageDispatcher {
public:
    igSmartPointer<igMessageFilterList> _defaultFilters; /* +8 */
    igSmartPointer<igMessageFilterList> _filters;  /* +12 */
    IG_OBJECT_DEFINE(igFilterMessageDispatcher)
private:
    static igMetaField *k_defaultFilters;
public:
    static igMetaField *k_filters;
    virtual void addFiltering(igMessageReceiver *receiver, igMetaObject *msgType);
    virtual void addFiltering(igMessageReceiver *receiver, igMessageFilter *msgFilter);
    virtual void removeFiltering(igMessageReceiver *receiver);
    virtual void removeFiltering(igMessageReceiver *receiver, igMetaObject *msgType);
    virtual void removeFiltering(igMessageReceiver *receiver, igMessageFilter *msgFilter);
    virtual void postMessage(igMessage *msg) const;
    igMessageFilter *getFilter(igMetaObject *msgType) const;
private:
    igSmartPointer<igMessageFilter> getFilterOrCreate(igMetaObject *msgType);
};
}
}

#endif
