#ifndef DW4_INSIGHT_IGINSIGHTSCHEDULER_H
#define DW4_INSIGHT_IGINSIGHTSCHEDULER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Insight {
/* Updates the managers each frame, in an order that keeps their dependencies. 8 bytes. */
class igInsightScheduler : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igInsightScheduler)
    virtual void update() = 0;
    virtual void schedule(igInfoManager *manager) = 0;
    virtual void unschedule(igInfoManager *manager) = 0;
    virtual bool isScheduled(igInfoManager *manager) = 0;
    virtual void appendDependency(const void *before, const void *after) = 0;
    virtual void removeDependency(const void *before, const void *after) = 0;
    virtual void removeAllDependencies(const void *object) = 0;
};
}
}

#endif
