#ifndef DW4_GAME_NDMW_BENDMWWINDOWCTRL_H
#define DW4_GAME_NDMW_BENDMWWINDOWCTRL_H

#include "dw4/game/ndmw/beNDMWWindow.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A window that opens others and waits for them. 84 bytes. */
class beNDMWWindowCtrl : public beNDMWWindow {
public:
    int _nowProcKazu;                              /* +80 */
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWWindowCtrl)
private:
    static igMetaField *k_nowProcKazu;
};
}
}

#endif
