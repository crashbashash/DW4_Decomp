#ifndef DW4_GAME_NDMW_BENDMWITEMWEAPON_H
#define DW4_GAME_NDMW_BENDMWITEMWEAPON_H

#include "dw4/game/ndmw/beNDMWItemRevisionPocketBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A weapon, with its revision and its pockets. 28 bytes. */
class beNDMWItemWeapon : public beNDMWItemRevisionPocketBase {
public:
    IG_OBJECT_DEFINE(beNDMWItemWeapon)
    virtual beDataBase *getDataBase(beBaseInfoManager *manager);
    virtual int pack();
    virtual void unpack(int packed);
    void set(int recNo, int pocket, int revision);
    void setRandom(int recNo, beBaseInfoManager *manager, int level);
};
}
}

#endif
