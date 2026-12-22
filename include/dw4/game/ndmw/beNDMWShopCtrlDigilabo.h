#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRLDIGILABO_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRLDIGILABO_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igIntListList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* Shop: the Digi-Lab, where players digivolve and equip themselves. 108 bytes. */
class beNDMWShopCtrlDigilabo : public beNDMWWindowCtrl {
public:
    igSmartPointer<igIntList> _playerNoList;       /* +84 */
    igSmartPointer<igIntList> _digimonNoList;      /* +88 */
    igSmartPointer<igIntListList> _wpuNoListList;  /* +92 */
    bool _isDigimonChange;                         /* +96 */
    bool _isWeaponChange;                          /* +97 */
    char _pad98[2];
    int _topMenu;                                  /* +100 */
    bool _isDemoRun;                               /* +104 */
    char _pad105[3];
    IG_OBJECT_DEFINE(beNDMWShopCtrlDigilabo)
private:
    static igMetaField *k_playerNoList;
public:
    static igMetaField *k_digimonNoList;
    static igMetaField *k_wpuNoListList;
    static igMetaField *k_isDigimonChange;
    static igMetaField *k_isWeaponChange;
    static igMetaField *k_topMenu;
    static igMetaField *k_isDemoRun;
    virtual void update();
    void snapshotParty();
    void recalcPlayers();
    bool hasPartyChanged();
    void showPlayerTitle(int playerNo, int unused);
    void presentMessageWindow();
};
}
}

#endif
