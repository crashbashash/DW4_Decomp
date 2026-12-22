#ifndef DW4_INSIGHT_IGSERIALSCHEDULER_H
#define DW4_INSIGHT_IGSERIALSCHEDULER_H

#include "dw4/insight/igInsightScheduler.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/insight/igInfoManagerList.h"
#include "dw4/insight/igInfoManagerOrderedList.h"

namespace Gap {
namespace Insight {
/* Updates the managers one after the other. 16 bytes. */
class igSerialScheduler : public igInsightScheduler {
public:
    igSmartPointer<igInfoManagerOrderedList> _managerList; /* +8 */
    igSmartPointer<igInfoManagerList> _cachedManagerList; /* +12 */
    IG_OBJECT_DEFINE(igSerialScheduler)
protected:
    static igMetaField *k_managerList;
public:
    static igMetaField *k_cachedManagerList;
    virtual void update();
    virtual void schedule(igInfoManager *manager);
    virtual void unschedule(igInfoManager *manager);
    virtual bool isScheduled(igInfoManager *manager);
    virtual void appendDependency(const void *before, const void *after);
    virtual void removeDependency(const void *before, const void *after);
    virtual void removeAllDependencies(const void *object);
};
}
}

#endif
