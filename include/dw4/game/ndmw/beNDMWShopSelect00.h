#ifndef DW4_GAME_NDMW_BENDMWSHOPSELECT00_H
#define DW4_GAME_NDMW_BENDMWSHOPSELECT00_H

#include "dw4/game/ndmw/beNDMWWindowSelect.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* A message to be closed with a button. 116 bytes. */
class beNDMWShopSelect00 : public beNDMWWindowSelect {
public:
    igStringRef _panelName;                        /* +112 */
    IG_OBJECT_DEFINE(beNDMWShopSelect00)
private:
    static igMetaField *k_panelName;
public:
    virtual void setup();
    inline void setPanelName(const char *panelName) { _panelName = panelName; }
};
}
}

#endif
