#ifndef DW4_GAME_BEMATCTRLINFORAM_H
#define DW4_GAME_BEMATCTRLINFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beMatCtrlInfoWork.h"

namespace Gap {
namespace Bec {
/* 48 bytes */
class beMatCtrlInfoRam : public beBaseInfoRam {
public:
    igSmartPointer<beMatCtrlInfoWork> _work;       /* +44 */
    IG_OBJECT_DEFINE(beMatCtrlInfoRam)
    static igMetaField *k_work;
};
}
}

#endif
