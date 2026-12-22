#ifndef DW4_GAME_NDMW_BENDMWSHOPDEVICE_H
#define DW4_GAME_NDMW_BENDMWSHOPDEVICE_H

#include "dw4/game/ndmw/beNDMWListCtrl.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"

namespace Gap {
namespace Bec {
/* Shop: weapons, armour or ability chips. 100 bytes. */
class beNDMWShopDevice : public beNDMWListCtrl {
public:
    igSmartPointer<beNDMWItemBaseList> _salesList; /* +96 */
    IG_OBJECT_DEFINE(beNDMWShopDevice)
private:
    static igMetaField *k_salesList;
public:
    virtual void update();
};
}
}

#endif
