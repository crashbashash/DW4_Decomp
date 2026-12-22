#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLFOLDER_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLFOLDER_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Asks which folder to open: devices, key items, disks or BIT. 88 bytes. */
class beNDMWStatusCtrlFolder : public beNDMWWindowCtrl {
public:
    int _folderMenu;                               /* +84 */
    IG_OBJECT_DEFINE(beNDMWStatusCtrlFolder)
private:
    static igMetaField *k_folderMenu;
public:
    virtual void update();
};
}
}

#endif
