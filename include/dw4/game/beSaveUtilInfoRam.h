#ifndef DW4_GAME_BESAVEUTILINFORAM_H
#define DW4_GAME_BESAVEUTILINFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beSvDeliver.h"

namespace Gap {
namespace Bec {
/* 52 bytes */
class beSaveUtilInfoRam : public beBaseInfoRam {
public:
    bool _isRdy;                                   /* +44 */
    char _pad45[3];
    igSmartPointer<beSvDeliver> _deliver;          /* +48 */
    IG_OBJECT_DEFINE(beSaveUtilInfoRam)
    static igMetaField *k_isRdy;
    static igMetaField *k_deliver;
    inline beSvDeliver *getDeliver() const { return _deliver; }
};
}
}

#endif
