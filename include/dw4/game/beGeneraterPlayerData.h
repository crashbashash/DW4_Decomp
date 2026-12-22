#ifndef DW4_GAME_BEGENERATERPLAYERDATA_H
#define DW4_GAME_BEGENERATERPLAYERDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beGeneraterItemDataList.h"

namespace Gap {
namespace Bec {
/* A group's size and loot for one number of players. 24 bytes. */
class beGeneraterPlayerData : public igObject {
public:
    int _geneCount;                                /* +8 */
    int _geneMaxCount;                             /* +12 */
    igSmartPointer<beGeneraterItemDataList> _itemDataList; /* +16 */
    igSmartPointer<beGeneraterItemDataList> _itemLastDataList; /* +20 */
    IG_OBJECT_DEFINE(beGeneraterPlayerData)
private:
    static igMetaField *k_geneCount;
public:
    static igMetaField *k_geneMaxCount;
    static igMetaField *k_itemDataList;
    static igMetaField *k_itemLastDataList;
};
}
}

#endif
