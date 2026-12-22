#ifndef DW4_GAME_NDMW_BENDMWSHOPJUNK_H
#define DW4_GAME_NDMW_BENDMWSHOPJUNK_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"

namespace Gap {
namespace Bec {
/* Shop: the junk shop, which gets better things the more BIT is donated. 96 bytes. */
class beNDMWShopJunk : public beNDMWWindowCtrl {
public:
    int _junkMenu;                                 /* +84 */
    int _totalGift;                                /* +88 */
    igSmartPointer<beNDMWItemBaseList> _junkItemList; /* +92 */
    IG_OBJECT_DEFINE(beNDMWShopJunk)
private:
    static igMetaField *k_junkMenu;
public:
    static igMetaField *k_totalGift;
    static igMetaField *k_junkItemList;
    virtual void update();
};
}
}

#endif
