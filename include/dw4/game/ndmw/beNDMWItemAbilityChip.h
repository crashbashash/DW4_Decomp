#ifndef DW4_GAME_NDMW_BENDMWITEMABILITYCHIP_H
#define DW4_GAME_NDMW_BENDMWITEMABILITYCHIP_H

#include "dw4/game/ndmw/beNDMWItemBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* An ability chip, which goes into a pocket of a weapon or armour. 20 bytes. */
class beNDMWItemAbilityChip : public beNDMWItemBase {
public:
    IG_OBJECT_DEFINE(beNDMWItemAbilityChip)
    virtual beDataBase *getDataBase(beBaseInfoManager *manager);
    virtual int pack();
    virtual void unpack(int packed);
    void set(int recNo);
};
}
}

#endif
