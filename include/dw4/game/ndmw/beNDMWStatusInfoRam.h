#ifndef DW4_GAME_NDMW_BENDMWSTATUSINFORAM_H
#define DW4_GAME_NDMW_BENDMWSTATUSINFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWStatusInfoWork.h"

namespace Gap {
namespace Bec {
/* 48 bytes */
class beNDMWStatusInfoRam : public beBaseInfoRam {
public:
    igSmartPointer<beNDMWStatusInfoWork> _work;    /* +44 */
    IG_OBJECT_DEFINE(beNDMWStatusInfoRam)
private:
    static igMetaField *k_work;
};
}
}

#endif
