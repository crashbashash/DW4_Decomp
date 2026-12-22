#ifndef DW4_GAME_NDMW_BENDMWITEMWAZA_H
#define DW4_GAME_NDMW_BENDMWITEMWAZA_H

#include "dw4/game/ndmw/beNDMWItemBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A technique in the list of what a player can use. 24 bytes. */
class beNDMWItemWaza : public beNDMWItemBase {
public:
    int _baseNo;                                   /* +20 */
    IG_OBJECT_DEFINE(beNDMWItemWaza)
private:
    static igMetaField *k_baseNo;
public:
    virtual beDataBase *getDataBase(beBaseInfoManager *manager);
    void set(int recNo, int baseNo);
};
}
}

#endif
