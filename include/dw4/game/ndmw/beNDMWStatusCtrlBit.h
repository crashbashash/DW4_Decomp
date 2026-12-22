#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLBIT_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLBIT_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* Asks to whom to send BIT. 88 bytes. */
class beNDMWStatusCtrlBit : public beNDMWWindowCtrl {
public:
    igSmartPointer<igIntList> _playerNoList;       /* +84 */
    IG_OBJECT_DEFINE(beNDMWStatusCtrlBit)
private:
    static igMetaField *k_playerNoList;
public:
    virtual void update();
};
}
}

#endif
