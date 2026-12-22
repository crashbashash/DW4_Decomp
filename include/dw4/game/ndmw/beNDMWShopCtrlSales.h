#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLSALES_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLSALES_H

#include "dw4/game/ndmw/beNDMWListCtrl.h"
#include "dw4/core/igBoolList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"

namespace Gap {
namespace Bec {
/* What a shop has for sale, with a look at how an item would change the player's values. 104 bytes. */
class beNDMWShopCtrlSales : public beNDMWListCtrl {
public:
    igSmartPointer<beNDMWItemBaseList> _salesItemList; /* +96 */
    igSmartPointer<igBoolList> _decideList;        /* +100 */
    IG_OBJECT_DEFINE(beNDMWShopCtrlSales)
private:
    static igMetaField *k_salesItemList;
public:
    static igMetaField *k_decideList;
    virtual void update();
    void refreshText(int refreshRows, bool refreshDescription);
    int updatePageCount();
    bool canPlayerUse(beNDMWItemBase *item);
    void previewSelected(int preview);
    void stashEquipment(igObjectList *slots, igObjectList *stashedSlots, igObjectList *pockets, igObjectList *stashedPockets);
    void restoreEquipment(igObjectList *slots, igObjectList *stashedSlots, igObjectList *pockets, igObjectList *stashedPockets);
    void moveRowCursor(int row);
};
}
}

#endif
