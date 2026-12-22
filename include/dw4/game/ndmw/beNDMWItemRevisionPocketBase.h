#ifndef DW4_GAME_NDMW_BENDMWITEMREVISIONPOCKETBASE_H
#define DW4_GAME_NDMW_BENDMWITEMREVISIONPOCKETBASE_H

#include "dw4/game/ndmw/beNDMWItemRevisionBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* An item with a revision and with pockets. 28 bytes. */
class beNDMWItemRevisionPocketBase : public beNDMWItemRevisionBase {
public:
    int _pocket;                                   /* +24 */
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWItemRevisionPocketBase)
private:
    static igMetaField *k_pocket;
public:
    void rollPocket(beBaseInfoManager *manager, int level);
};
}
}

#endif
