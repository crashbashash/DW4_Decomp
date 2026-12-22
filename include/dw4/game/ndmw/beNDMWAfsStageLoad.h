#ifndef DW4_GAME_NDMW_BENDMWAFSSTAGELOAD_H
#define DW4_GAME_NDMW_BENDMWAFSSTAGELOAD_H

#include "dw4/gui/igAction.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* 16 bytes */
class beNDMWAfsStageLoad : public igAction {
public:
    igInsightCore *_insight;                       /* +8 */
    igSmartPointer<igNamedObject> _stage;          /* +12 */
    IG_OBJECT_DEFINE(beNDMWAfsStageLoad)
    static igMetaField *k_insight;
    static igMetaField *k_stage;
    virtual void doIt();
};
}
}

#endif
