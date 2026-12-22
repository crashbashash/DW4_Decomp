#ifndef DW4_GAME_BEMATCTRLINFO_H
#define DW4_GAME_BEMATCTRLINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beMatCtrlDataList.h"
#include "dw4/game/beMatCtrlSearchList.h"
#include "dw4/scenegraph/igSwitch.h"

namespace Gap {
namespace Bec {
/* A set of areas, sorted so that few boxes have to be tested. 40 bytes. */
class beMatCtrlInfo : public beBaseInfo {
public:
    igSmartPointer<igSwitch> _switchgraph;         /* +28 */
    igSmartPointer<beMatCtrlDataList> _dataList_;  /* +32 */
    igSmartPointer<beMatCtrlSearchList> _search;   /* +36 */
    IG_OBJECT_DEFINE(beMatCtrlInfo)
    static igMetaField *k_switchgraph;
    static igMetaField *k_dataList;
    static igMetaField *k_search;
};
}
}

#endif
