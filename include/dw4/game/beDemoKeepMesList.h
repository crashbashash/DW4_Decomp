#ifndef DW4_GAME_BEDEMOKEEPMESLIST_H
#define DW4_GAME_BEDEMOKEEPMESLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/beDemoKeepMes.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beDemoKeepMesList : public Core::igTObjectList<beDemoKeepMes> {
public:
    IG_OBJECT_DEFINE(beDemoKeepMesList)
};
}
}

#endif
