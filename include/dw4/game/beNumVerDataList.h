#ifndef DW4_GAME_BENUMVERDATALIST_H
#define DW4_GAME_BENUMVERDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beNumVerData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNumVerDataList : public Core::igTObjectList<beNumVerData> {
public:
    IG_OBJECT_DEFINE(beNumVerDataList)
};
}
}

#endif
