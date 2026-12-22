#ifndef DW4_GAME_NDMW_BENDMWITEMINSTANT_H
#define DW4_GAME_NDMW_BENDMWITEMINSTANT_H

#include "dw4/game/ndmw/beNDMWItemBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A thing that works at once when somebody walks over it: BIT, X-Data or a plug. 24 bytes. */
class beNDMWItemInstant : public beNDMWItemBase {
public:
    int _value;                                    /* +20 */
    IG_OBJECT_DEFINE(beNDMWItemInstant)
private:
    static igMetaField *k_value;
public:
    virtual beDataBase *getDataBase(beBaseInfoManager *manager);
    virtual bool use(beBaseInfoManager *manager, int playerNo);
    void set(int recNo);
};
}
}

#endif
