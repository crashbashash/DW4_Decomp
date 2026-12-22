/* The data list of a manager's ram, by name. */
#ifndef DW4_BEINFODATA_H
#define DW4_BEINFODATA_H

#include "dw4/game/beMemoryPool.h"

/* A ram without a data list gets a fresh one. */
static inline void ensureDataList(Gap::Bec::beBaseInfoRam *ram) {
    if (ram->_dataList == 0) {
        igSmartPointer<Gap::Bec::beBaseInfoDataList> list(Gap::Bec::beBaseInfoDataList::_instantiateFromPool(userPool(ram)));
        ram->_dataList = list;
    }
}

/* The data of the given name in a list. */
static inline Gap::Bec::beBaseInfoData *searchData(Gap::Bec::beBaseInfoDataList *list, const char *name) {
    return list->search((Gap::Core::igStringMetaField *)Gap::Core::igNamedObject::k_name, name);
}

/* The ram's data of the given name. */
static inline Gap::Bec::beBaseInfoData *findData(Gap::Bec::beBaseInfoRam *ram, const char *name) {
    ensureDataList(ram);
    return searchData(ram->_dataList, name);
}

#endif
