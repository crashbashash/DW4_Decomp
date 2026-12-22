#ifndef DW4_GAME_NDMW_BENDMWITEMBLUEARMOR_H
#define DW4_GAME_NDMW_BENDMWITEMBLUEARMOR_H

#include "dw4/game/ndmw/beNDMWItemRevisionPocketBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A blue armour, with pockets for ability chips. 28 bytes. */
class beNDMWItemBlueArmor : public beNDMWItemRevisionPocketBase {
public:
    IG_OBJECT_DEFINE(beNDMWItemBlueArmor)
    virtual beDataBase *getDataBase(beBaseInfoManager *manager);
    virtual int pack();
    virtual void unpack(int packed);
    void set(int recNo, int pocket, int revision);
    void setRandom(int recNo, beBaseInfoManager *manager, int level);
};
}
}

#endif
