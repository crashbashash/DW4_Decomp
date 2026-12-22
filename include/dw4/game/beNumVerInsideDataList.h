#ifndef DW4_GAME_BENUMVERINSIDEDATALIST_H
#define DW4_GAME_BENUMVERINSIDEDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beNumVerInsideData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNumVerInsideDataList : public Core::igTObjectList<beNumVerInsideData> {
public:
    IG_OBJECT_DEFINE(beNumVerInsideDataList)
};
}
}

#endif
