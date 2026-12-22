#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLEVOLVE_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLEVOLVE_H

#include "dw4/game/ndmw/beNDMWListCtrl.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWShinkaCtrl.h"

namespace Gap {
namespace Bec {
/* The list of Digimon a player can turn into at the Digi-Lab. 100 bytes. */
class beNDMWShopCtrlEvolve : public beNDMWListCtrl {
public:
    igSmartPointer<beNDMWShinkaCtrl> _shinkaCtrl;  /* +96 */
    IG_OBJECT_DEFINE(beNDMWShopCtrlEvolve)
private:
    static igMetaField *k_shinkaCtrl;
public:
    virtual void update();
    void refreshText(int refreshRows, int refreshDescription);
    void applyEvolution();
    void clearItemSlots(igObjectList *slots);
};
}
}

#endif
