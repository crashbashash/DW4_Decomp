#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLDISKSELL_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLDISKSELL_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* Sells a player's disks: lists them with number and price, asks how many, and pays for them. 104 bytes. */
class beNDMWShopCtrlDiskSell : public beNDMWWindowCtrl {
public:
    igSmartPointer<igIntList> _diskIdList;         /* +84 */
    int _cursor;                                   /* +88 */
    int _maxSell;                                  /* +92 */
    int _kazu;                                     /* +96 */
    int _tanka;                                    /* +100 */
    IG_OBJECT_DEFINE(beNDMWShopCtrlDiskSell)
private:
    static igMetaField *k_diskIdList;
public:
    static igMetaField *k_cursor;
    static igMetaField *k_maxSell;
    static igMetaField *k_kazu;
    static igMetaField *k_tanka;
    virtual void update();
    void refreshText(int refreshRows, int refreshDescription);
    void showQuantity();
    void hideQuantity();
};
}
}

#endif
