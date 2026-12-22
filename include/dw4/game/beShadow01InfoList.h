#ifndef DW4_GAME_BESHADOW01INFOLIST_H
#define DW4_GAME_BESHADOW01INFOLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beShadow01Info.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beShadow01InfoList : public Core::igTObjectList<beShadow01Info> {
public:
    IG_OBJECT_DEFINE(beShadow01InfoList)
};
}
}

#endif
