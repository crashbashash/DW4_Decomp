#ifndef DW4_GAME_NDMW_BENDMWSTATUSSUBMENU_H
#define DW4_GAME_NDMW_BENDMWSTATUSSUBMENU_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* What to do with a device: break it, sort the folder, or give it to another player. 104 bytes. */
class beNDMWStatusSubMenu : public beNDMWWindowCtrl {
public:
    int _selectDevice;                             /* +84 */
    igSmartPointer<beNDMWWindowCtrl> _deviceFolderList; /* +88 */
    int _receipt;                                  /* +92 */
    igSmartPointer<igIntList> _playerNoList;       /* +96 */
    igSmartPointer<igIntList> _playerDeviceCnt;    /* +100 */
    IG_OBJECT_DEFINE(beNDMWStatusSubMenu)
private:
    static igMetaField *k_selectDevice;
public:
    static igMetaField *k_deviceFolderList;
    static igMetaField *k_receipt;
    static igMetaField *k_playerNoList;
    static igMetaField *k_playerDeviceCnt;
    virtual void update();
    inline void setDeviceFolderList(beNDMWWindowCtrl *deviceFolderList) { _deviceFolderList = deviceFolderList; }
    void sortByRevision(igSmartPointer<beNDMWItemBaseList> items);
    void sortByRecordNo(igSmartPointer<beNDMWItemBaseList> items);
};
}
}

#endif
