#ifndef DW4_GAME_BEPADDATALIST_H
#define DW4_GAME_BEPADDATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/bePadData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class bePadDataList : public Core::igTObjectList<bePadData> {
public:
    IG_OBJECT_DEFINE(bePadDataList)
};
}
}

#endif
