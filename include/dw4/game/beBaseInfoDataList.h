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
#endif

#endif
