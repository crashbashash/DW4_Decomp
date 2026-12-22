#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRL00_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRL00_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The status screen: equipment, folder or techniques. 88 bytes. */
class beNDMWStatusCtrl00 : public beNDMWWindowCtrl {
public:
    int _statusMenu;                               /* +84 */
    IG_OBJECT_DEFINE(beNDMWStatusCtrl00)
private:
    static igMetaField *k_statusMenu;
public:
    virtual void update();
};
}
}

#endif
