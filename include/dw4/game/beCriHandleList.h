#ifndef DW4_GAME_BECRIHANDLELIST_H
#define DW4_GAME_BECRIHANDLELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beCriHandle.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beCriHandleList : public Core::igTObjectList<beCriHandle> {
public:
    IG_OBJECT_DEFINE(beCriHandleList)
};
}
}

#endif
