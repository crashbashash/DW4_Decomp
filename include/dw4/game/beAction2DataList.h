#ifndef DW4_GAME_BEACTION2DATALIST_H
#define DW4_GAME_BEACTION2DATALIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beAction2Data.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beAction2DataList : public Core::igTObjectList<beAction2Data> {
public:
    IG_OBJECT_DEFINE(beAction2DataList)
};
}
}

#endif
