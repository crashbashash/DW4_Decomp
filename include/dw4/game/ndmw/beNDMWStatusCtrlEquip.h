#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLEQUIP_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLEQUIP_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Asks which equipment to change. 88 bytes. */
class beNDMWStatusCtrlEquip : public beNDMWWindowCtrl {
public:
    int _equipMenu;                                /* +84 */
    IG_OBJECT_DEFINE(beNDMWStatusCtrlEquip)
private:
    static igMetaField *k_equipMenu;
public:
    virtual void update();
};
}
}

#endif
