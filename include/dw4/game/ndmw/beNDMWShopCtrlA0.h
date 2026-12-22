#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLA0_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLA0_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWStatusTitle03.h"

namespace Gap {
namespace Bec {
/* Shop: digital cards. Asks which player, then opens his cards. 92 bytes. */
class beNDMWShopCtrlA0 : public beNDMWWindowCtrl {
public:
    igSmartPointer<beNDMWStatusTitle03> _account;  /* +84 */
    igSmartPointer<igIntList> _playerNoList;       /* +88 */
    IG_OBJECT_DEFINE(beNDMWShopCtrlA0)
private:
    static igMetaField *k_account;
public:
    static igMetaField *k_playerNoList;
    virtual void update();
};
}
}

#endif
