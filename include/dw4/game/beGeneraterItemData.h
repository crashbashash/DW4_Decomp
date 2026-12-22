#ifndef DW4_GAME_BEGENERATERITEMDATA_H
#define DW4_GAME_BEGENERATERITEMDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beGeneraterItemDataOneList.h"

namespace Gap {
namespace Bec {
/* The loot of a group on one difficulty. 16 bytes. */
class beGeneraterItemData : public igNamedObject {
public:
    igSmartPointer<beGeneraterItemDataOneList> _dataList; /* +12 */
    IG_OBJECT_DEFINE(beGeneraterItemData)
private:
    static igMetaField *k_dataList;
};
}
}

#endif
