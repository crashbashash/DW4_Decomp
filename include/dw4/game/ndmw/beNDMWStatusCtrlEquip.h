#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLEQUIP_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLEQUIP_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The equipment menu: asks which equipment to change and opens its panel. 88 bytes. */
class beNDMWStatusCtrlEquip : public beNDMWWindowCtrl {
public:
    /* Who opens it (_entCode). In the status window the weapons in hand only change places; in the Digilabo they can be
     * exchanged for others from the folder or taken off. */
    enum Place { IN_STATUS_WINDOW, IN_DIGILABO };
    /* What it leaves in its owner's _retCode when a weapon was exchanged or taken off. */
    enum { WEAPON_CHANGED = 100 };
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
