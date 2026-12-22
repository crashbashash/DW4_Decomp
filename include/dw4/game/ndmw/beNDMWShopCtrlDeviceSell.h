#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLDEVICESELL_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLDEVICESELL_H

#include "dw4/game/ndmw/beNDMWListCtrl.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* Sells a player's devices: lists them and pays for the one he chooses. 100 bytes. */
class beNDMWShopCtrlDeviceSell : public beNDMWListCtrl {
public:
    igSmartPointer<igBoolList> _decideList;        /* +96 */
    IG_OBJECT_DEFINE(beNDMWShopCtrlDeviceSell)
private:
    static igMetaField *k_decideList;
public:
    virtual void update();
    void refreshText(int refreshRows, bool refreshDescription);
    int updatePageCount();
    void resetRowColors();
};
}
}

#endif
