#ifndef DW4_GAME_NDMW_BENDMWSHOPSELECT02_H
#define DW4_GAME_NDMW_BENDMWSHOPSELECT02_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* The menus in the talk window, such as the question which player. 116 bytes. */
class beNDMWShopSelect02 : public beNDMWWindowSelect {
public:
    igSmartPointer<igIntList> _playerNoList;       /* +112 */
    IG_OBJECT_DEFINE(beNDMWShopSelect02)
private:
    static igMetaField *k_playerNoList;
public:
    virtual void setup();
};
}
}

#endif
