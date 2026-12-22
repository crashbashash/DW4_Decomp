#ifndef DW4_GAME_NDMW_BENDMWWINDOWLIST_H
#define DW4_GAME_NDMW_BENDMWWINDOWLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 20 bytes */
class beNDMWWindowList : public Core::igTObjectList<beNDMWWindow> {
public:
    IG_OBJECT_DEFINE(beNDMWWindowList)
};
}
}

#endif
