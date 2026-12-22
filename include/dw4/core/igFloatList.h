#ifndef DW4_CORE_IGFLOATLIST_H
#define DW4_CORE_IGFLOATLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 20 bytes */
class igFloatList : public Core::igTDataList<float> {
public:
    IG_OBJECT_DEFINE(igFloatList)
private:
    static igMetaField *k_data;
};
}
}

#endif
