#ifndef DW4_GAME_BEPLAYSELIST_H
#define DW4_GAME_BEPLAYSELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/bePlaySE.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class bePlaySEList : public Core::igTObjectList<bePlaySE> {
public:
    IG_OBJECT_DEFINE(bePlaySEList)
};
}
}

#endif
