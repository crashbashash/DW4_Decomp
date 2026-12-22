#ifndef DW4_GAME_NDMW_BENDMWITEMREVISIONBASE_H
#define DW4_GAME_NDMW_BENDMWITEMREVISIONBASE_H

#include "dw4/game/ndmw/beNDMWItemBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* An item with a revision: how much better it is than the plain one. 24 bytes. */
class beNDMWItemRevisionBase : public beNDMWItemBase {
public:
    int _revision;                                 /* +20 */
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWItemRevisionBase)
private:
    static igMetaField *k_revision;
public:
    inline int getRevision() const { return _revision; }
    void rollRevision(beBaseInfoManager *manager, unsigned int level);
};
}
}

#endif
