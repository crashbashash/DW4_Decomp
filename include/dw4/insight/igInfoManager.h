#ifndef DW4_INSIGHT_IGINFOMANAGER_H
#define DW4_INSIGHT_IGINFOMANAGER_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Insight {
/* A part of the program that takes the infos it understands from a loaded file and is updated each frame. 16 bytes. */
class igInfoManager : public igNamedObject {
public:
    igInsightCore *_insight;                       /* +12 */
    IG_ABSTRACT_OBJECT_DEFINE(igInfoManager)
protected:
    static igMetaField *k_insight;
public:
    inline void setInsight(igInsightCore *insight) { _insight = insight; }
    inline igInsightCore *getInsight() const { return _insight; }
    virtual void registerToInsight() = 0;
    virtual void unRegisterFromInsight() = 0;
    virtual void begin() = 0;
    virtual void end() = 0;
    virtual bool appendInfo(igInfo *info) = 0;
    virtual void removeAllInfos() = 0;
    virtual void update() = 0;
};
}
}

extern "C" {
extern int g_igInfoManager_vtable[4];

}

#endif
