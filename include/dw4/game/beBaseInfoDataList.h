#ifndef DW4_BEBASEINFODATALIST_H
#define DW4_BEBASEINFODATALIST_H

struct beBaseInfoDataList;

#ifdef __cplusplus
extern "C" {
#endif

struct beBaseInfoDataList *beBaseInfoDataList_Create(int allocator);

#ifdef __cplusplus
}

#include "dw4/game/beMemoryPool.h"

/* Gives the RAM row a data list of its own. */
static inline void createDataList(Gap::Bec::beBaseInfoRam *ram) {
    igSmartPointer<Gap::Bec::beBaseInfoDataList> list(Gap::Bec::beBaseInfoDataList::_instantiateFromPool(userPool(ram)));
    ram->_dataList = list.p;
}

namespace Gap {
namespace Bec {

/* One part of the row's data by name, 0 when it has none; the row gets its data list on first use. */
inline beBaseInfoData *beBaseInfoRam::getData(const char *name) {
    if (_dataList == 0) {
        createDataList(this);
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
