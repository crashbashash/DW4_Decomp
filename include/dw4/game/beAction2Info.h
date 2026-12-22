#ifndef DW4_GAME_BEACTION2INFO_H
#define DW4_GAME_BEACTION2INFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beAction2DataList.h"
#include "dw4/scenegraph/igAnimationDatabase.h"
#include "dw4/scenegraph/igSwitch.h"

namespace Gap {
namespace Bec {
/* A kind of model as its actions see it: the animations it has and the actions made of them. 40 bytes. */
class beAction2Info : public beBaseInfo {
public:
    igSmartPointer<igSwitch> _switch;              /* +28 */
    igSmartPointer<igAnimationDatabase> _animationDatabase; /* +32 */
    igSmartPointer<beAction2DataList> _dataList_;  /* +36 */
    IG_OBJECT_DEFINE(beAction2Info)
    static igMetaField *k_switch;
    static igMetaField *k_animationDatabase;
    static igMetaField *k_dataList;
};
}
}

#endif
