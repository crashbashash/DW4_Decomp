#ifndef DW4_GAME_NDMW_BENDMWITEMBASE_H
#define DW4_GAME_NDMW_BENDMWITEMBASE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/game/ndmw/itemKind.h"

class igVec3f;

namespace Gap {
namespace Bec {
/* The base of everything a player can carry: a record of a database and whether it is equipped. 20 bytes. */
class beNDMWItemBase : public igObject {
public:
    ItemKind _kindNo;                              /* +8 */
    int _recNo;                                    /* +12 */
    bool _isEquip;                                 /* +16 */
    char _pad17[3];
    IG_ABSTRACT_OBJECT_DEFINE(beNDMWItemBase)
private:
    static igMetaField *k_kindNo;
public:
    static igMetaField *k_recNo;
    static igMetaField *k_isEquip;
    virtual beDataBase *getDataBase(beBaseInfoManager *manager) = 0;
    inline virtual bool use(beBaseInfoManager *manager, int playerNo) { return 0; }
    inline virtual int pack() { return 0; }
    inline virtual void unpack(int packed) { }
    beDataBase *requestDataBase(beBaseInfoManager *manager, const char *name);
    int getRecordInt(beBaseInfoManager *manager, const char *key);
    bool getRecordBool(beBaseInfoManager *manager, const char *key);
    const char *getRecordString(beBaseInfoManager *manager, const char *key);
    static void getRevisionColor(igVec3f *color, beNDMWItemBase *item);
    static int indexOfRecNo(igObjectList *items, int recNo);
    int getPrice(beBaseInfoManager *manager, const char *priceKey);
};
}
}

#endif
