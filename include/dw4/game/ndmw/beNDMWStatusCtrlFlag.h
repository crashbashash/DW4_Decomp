#ifndef DW4_GAME_NDMW_BENDMWSTATUSCTRLFLAG_H
#define DW4_GAME_NDMW_BENDMWSTATUSCTRLFLAG_H

#include "dw4/game/ndmw/beNDMWWindowCtrl.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* The list of key items. 88 bytes. */
class beNDMWStatusCtrlFlag : public beNDMWWindowCtrl {
public:
    igSmartPointer<igIntList> _impItems;           /* +84 */
    IG_OBJECT_DEFINE(beNDMWStatusCtrlFlag)
private:
    static igMetaField *k_impItems;
public:
    virtual void update();
    void refreshText(int refreshRows, int refreshDescription);
};
}
}

#endif
