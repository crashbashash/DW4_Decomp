#ifndef DW4_GAME_BEBASEINFO_H
#define DW4_GAME_BEBASEINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/beBaseInfoRamList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The base of everything a stage's files bring for a manager: one kind of thing, such as a model, a sound list or
 * a map area. 28 bytes. */
class beBaseInfo : public igInfo {
public:
    igSmartPointer<beBaseInfoDataList> _dataList;  /* +20 */
    igSmartPointer<beBaseInfoRamList> _ramList;    /* +24 */
    IG_ABSTRACT_OBJECT_DEFINE(beBaseInfo)
    static igMetaField *k_dataList;
    static igMetaField *k_ramList;
    inline beBaseInfoData *getData(const char *name);
};
}
}

namespace Gap {
namespace Bec {
/* One part of the info's data by name, 0 when it has none. */
inline beBaseInfoData *beBaseInfo::getData(const char *name) {
    return _dataList->search((igStringMetaField *)igNamedObject::k_name, name);
}
}
}

#endif
