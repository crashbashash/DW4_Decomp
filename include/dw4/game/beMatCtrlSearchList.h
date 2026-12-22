#ifndef DW4_GAME_BEMATCTRLSEARCHLIST_H
#define DW4_GAME_BEMATCTRLSEARCHLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beMatCtrlSearchList : public Core::igTObjectList<beMatCtrlSearch> {
public:
    IG_OBJECT_DEFINE(beMatCtrlSearchList)
};
}
}

#endif
