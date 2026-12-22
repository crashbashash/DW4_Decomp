#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLA1_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLA1_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Bec {
/* The cards of one player: his album and his booster packs. 92 bytes. */
class beNDMWShopCtrlA1 : public beNDMWWindowCtrl {
public:
    igSmartPointer<igStringRefList> _cardInfoList; /* +84 */
    igSmartPointer<igIntList> _cardRamNoList;      /* +88 */
    IG_OBJECT_DEFINE(beNDMWShopCtrlA1)
private:
    static igMetaField *k_cardInfoList;
public:
    static igMetaField *k_cardRamNoList;
    virtual void update();
    void showFirstAlbumPage();
    void showAlbumPage();
    void closeAlbumPage();
};
}
}

#endif
