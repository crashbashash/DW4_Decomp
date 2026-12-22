#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLSENDBIT_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLSENDBIT_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* Enters how much BIT to send to another player. 100 bytes. */
class beNDMWStatusCtrlSendBit : public beNDMWWindowCtrl {
public:
    int _editBit;                                  /* +84 */
    int _editMax;                                  /* +88 */
    igSmartPointer<igIntList> _playerNoList;       /* +92 */
    int _receipt;                                  /* +96 */
    IG_OBJECT_DEFINE(beNDMWStatusCtrlSendBit)
private:
    static igMetaField *k_editBit;
public:
    static igMetaField *k_editMax;
    static igMetaField *k_playerNoList;
    static igMetaField *k_receipt;
    virtual void update();
    inline void setPlayerNoList(igIntList *playerNoList) { _playerNoList = playerNoList; }
};
}
}

#endif
