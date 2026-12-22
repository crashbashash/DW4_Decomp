#ifndef DW4_GAME_BEACTION2INFOLIST_H
#define DW4_GAME_BEACTION2INFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beAction2Info.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beAction2InfoList : public Core::igTObjectList<beAction2Info> {
public:
    IG_OBJECT_DEFINE(beAction2InfoList)
};
}
}

#endif
