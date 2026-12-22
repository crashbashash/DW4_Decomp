#ifndef DW4_GAME_BEMODELCTRLINFORAMDATA_H
#define DW4_GAME_BEMODELCTRLINFORAMDATA_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beModelCtrlInfoWork.h"
#include "dw4/game/beModelCtrlNode2.h"

namespace Gap {
namespace Bec {
/* One model's node in the scene and, while it runs, its work. 24 bytes. */
class beModelCtrlInfoRamData : public beBaseInfoData {
public:
    igSmartPointer<beModelCtrlNode2> _node;        /* +16 */
    igSmartPointer<beModelCtrlInfoWork> _work;     /* +20 */
    IG_OBJECT_DEFINE(beModelCtrlInfoRamData)
private:
    static igMetaField *k_name;
public:
    static igMetaField *k_node;
    static igMetaField *k_work;
};
}
}

#endif
