#ifndef DW4_CORE_IGBOOLLIST_H
#define DW4_CORE_IGBOOLLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igBoolList : public Core::igTDataList<bool> {
public:
    IG_OBJECT_DEFINE(igBoolList)
private:
    static igMetaField *k_data;
};
}
}

#endif
