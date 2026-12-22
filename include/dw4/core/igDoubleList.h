#ifndef DW4_CORE_IGDOUBLELIST_H
#define DW4_CORE_IGDOUBLELIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igDoubleList : public Core::igTDataList<double> {
public:
    IG_OBJECT_DEFINE(igDoubleList)
private:
    static igMetaField *k_data;
};
}
}

#endif
