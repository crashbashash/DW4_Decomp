#ifndef DW4_GAME_NDMW_BENDMWPANELWAZAINFORAM_H
#define DW4_GAME_NDMW_BENDMWPANELWAZAINFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWPanelWazaInfoWork.h"

namespace Gap {
namespace Bec {
/* 48 bytes */
class beNDMWPanelWazaInfoRam : public beBaseInfoRam {
public:
    igSmartPointer<beNDMWPanelWazaInfoWork> _work; /* +44 */
    IG_OBJECT_DEFINE(beNDMWPanelWazaInfoRam)
private:
    static igMetaField *k_work;
};
}
}

#endif
