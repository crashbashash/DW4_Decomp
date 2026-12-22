#ifndef DW4_GAME_BEDEMOMANAGERWORKLIST_H
#define DW4_GAME_BEDEMOMANAGERWORKLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beDemoManagerWork.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beDemoManagerWorkList : public Core::igTObjectList<beDemoManagerWork> {
public:
    IG_OBJECT_DEFINE(beDemoManagerWorkList)
};
}
}

#endif
