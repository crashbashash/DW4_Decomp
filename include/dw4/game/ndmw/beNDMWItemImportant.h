#ifndef DW4_GAME_NDMW_BENDMWITEMIMPORTANT_H
#define DW4_GAME_NDMW_BENDMWITEMIMPORTANT_H

#include "dw4/game/ndmw/beNDMWItemBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A key item. The story keeps it as a flag. 20 bytes. */
class beNDMWItemImportant : public beNDMWItemBase {
public:
    IG_OBJECT_DEFINE(beNDMWItemImportant)
    virtual beDataBase *getDataBase(beBaseInfoManager *manager);
    void set(int recNo);
};
}
}

#endif
