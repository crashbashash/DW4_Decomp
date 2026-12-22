#ifndef DW4_GAME_NDMW_BENDMWITEMYELLOWARMOR_H
#define DW4_GAME_NDMW_BENDMWITEMYELLOWARMOR_H

#include "dw4/game/ndmw/beNDMWItemRevisionBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A yellow armour. 24 bytes. */
class beNDMWItemYellowArmor : public beNDMWItemRevisionBase {
public:
    IG_OBJECT_DEFINE(beNDMWItemYellowArmor)
    virtual beDataBase *getDataBase(beBaseInfoManager *manager);
    virtual int pack();
    virtual void unpack(int packed);
    void set(int recNo, int revision);
    void setRandom(int recNo, beBaseInfoManager *manager, int level);
};
}
}

#endif
