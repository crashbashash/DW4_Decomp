#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLXDATACHIP_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLXDATACHIP_H

#include "dw4/game/ndmw/beNDMWListCtrl.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"

namespace Gap {
namespace Bec {
/* The list of ability chips to raise for X-Data. 100 bytes. */
class beNDMWShopCtrlXdataChip : public beNDMWListCtrl {
public:
    igSmartPointer<beNDMWItemBaseList> _itemBaseList; /* +96 */
    IG_OBJECT_DEFINE(beNDMWShopCtrlXdataChip)
private:
    static igMetaField *k_itemBaseList;
public:
    virtual void update();
    void refreshText(int refreshRows, int refreshDescription);
    int updatePageCount();
};
}
}

#endif
