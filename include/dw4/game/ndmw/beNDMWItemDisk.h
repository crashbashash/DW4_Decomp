#ifndef DW4_GAME_NDMW_BENDMWITEMDISK_H
#define DW4_GAME_NDMW_BENDMWITEMDISK_H

#include "dw4/game/ndmw/beNDMWItemBase.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A stack of disks, at most nine. A disk does something once: it heals, cures, raises or opens a gate. 24 bytes. */
class beNDMWItemDisk : public beNDMWItemBase {
public:
    int _kazu;                                     /* +20 */
    IG_OBJECT_DEFINE(beNDMWItemDisk)
private:
    static igMetaField *k_kazu;
public:
    virtual beDataBase *getDataBase(beBaseInfoManager *manager);
    virtual bool use(beBaseInfoManager *manager, int playerNo);
    virtual int pack();
    virtual void unpack(int packed);
    void set(int recNo);
};
}
}

#endif
