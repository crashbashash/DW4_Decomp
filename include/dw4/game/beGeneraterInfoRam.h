#ifndef DW4_GAME_BEGENERATERINFORAM_H
#define DW4_GAME_BEGENERATERINFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beGeneraterInfoWork.h"

namespace Gap {
namespace Bec {
/* 48 bytes */
class beGeneraterInfoRam : public beBaseInfoRam {
public:
    igSmartPointer<beGeneraterInfoWork> _work;     /* +44 */
    IG_OBJECT_DEFINE(beGeneraterInfoRam)
    static igMetaField *k_work;
};
}
}

#endif
