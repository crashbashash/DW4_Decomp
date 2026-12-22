#ifndef DW4_BEBASEINFODATALIST_H
#define DW4_BEBASEINFODATALIST_H

#include "dw4/support/gap_classes.h"

#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
}

#include "dw4/game/beMemoryPool.h"

namespace Gap {
namespace Bec {

/* One part of the row's data by name, 0 when it has none; the row gets its data list on first use. */
inline beBaseInfoData *beBaseInfoRam::getData(const char *name) {
    if (_dataList == 0) {
        igSmartPointer<beBaseInfoDataList> list(beBaseInfoDataList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser1, getMemoryPool())));
        _dataList = list;
    }
    return _dataList->search((igStringMetaField *)igNamedObject::k_name, name);
}

/* One part of the info's data by name, 0 when it has none. */
inline beBaseInfoData *beBaseInfo::getData(const char *name) {
    return _dataList->search((igStringMetaField *)igNamedObject::k_name, name);
}
}
}
#endif

#endif
