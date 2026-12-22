#ifndef DW4_GAME_NDMW_BENDMWSHOPCTRL40_H
#define DW4_GAME_NDMW_BENDMWSHOPCTRL40_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Shop: appraisal, which rolls a device anew for 300 BIT. 88 bytes. */
class beNDMWShopCtrl40 : public beNDMWWindowCtrl {
public:
    int _selectCursor;                             /* +84 */
    IG_OBJECT_DEFINE(beNDMWShopCtrl40)
private:
    static igMetaField *k_selectCursor;
public:
    virtual void update();
};
}
}

#endif
