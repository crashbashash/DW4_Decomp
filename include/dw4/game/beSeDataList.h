#ifndef DW4_GAME_BESEDATALIST_H
#define DW4_GAME_BESEDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beSeData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beSeDataList : public Core::igTObjectList<beSeData> {
public:
    IG_OBJECT_DEFINE(beSeDataList)
};
}
}

#endif
