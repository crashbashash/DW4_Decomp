#ifndef DW4_CORE_IGINTLIST_H
#define DW4_CORE_IGINTLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igIntList : public Core::igTDataList<int> {
public:
    IG_OBJECT_DEFINE(igIntList)
private:
    static igMetaField *k_data;
};
}
}

#endif
