#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRL50_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRL50_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Shop: buys and sells disks. 104 bytes. */
class beNDMWShopCtrl50 : public beNDMWWindowCtrl {
public:
    int _cursor;                                   /* +84 */
    int _conItemNo;                                /* +88 */
    int _diskCnt;                                  /* +92 */
    int _kazu;                                     /* +96 */
    int _tanka;                                    /* +100 */
    IG_OBJECT_DEFINE(beNDMWShopCtrl50)
private:
    static igMetaField *k_cursor;
public:
    static igMetaField *k_conItemNo;
    static igMetaField *k_diskCnt;
    static igMetaField *k_kazu;
    static igMetaField *k_tanka;
    virtual void update();
    void showQuantity();
    void hideQuantity();
    void moveRowCursor(int row);
};
}
}

#endif
