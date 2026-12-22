#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLDISK_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLDISK_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/ndmw/beNDMWItemBaseList.h"
#include "dw4/game/ndmw/beNDMWItemDisk.h"

namespace Gap {
namespace Bec {
/* The disks a player carries. They can be put in order or sent to another player. 108 bytes. */
class beNDMWStatusCtrlDisk : public beNDMWWindowCtrl {
public:
    int _cursor;                                   /* +84 */
    igSmartPointer<igIntList> _playerNoList;       /* +88 */
    int _receipt;                                  /* +92 */
    igSmartPointer<beNDMWItemBaseList> _diskList;  /* +96 */
    igSmartPointer<beNDMWItemDisk> _sendDisk;      /* +100 */
    int _sendMax;                                  /* +104 */
    IG_OBJECT_DEFINE(beNDMWStatusCtrlDisk)
private:
    static igMetaField *k_cursor;
public:
    static igMetaField *k_playerNoList;
    static igMetaField *k_receipt;
    static igMetaField *k_diskList;
    static igMetaField *k_sendDisk;
    static igMetaField *k_sendMax;
    virtual void update();
    void refreshText(int refreshRows, int refreshDescription);
};
}
}

#endif
