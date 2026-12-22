#ifndef DW4_GAME_BELUADATALIST_H
#define DW4_GAME_BELUADATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beLuaData.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beLuaDataList : public Core::igTObjectList<beLuaData> {
public:
    IG_OBJECT_DEFINE(beLuaDataList)
};
}
}

#endif
