#ifndef DW4_MATHS_IGQUATERNIONFLIST_H
#define DW4_MATHS_IGQUATERNIONFLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igQuaternionfList : public Core::igTDataList<igVec4f> {
public:
    IG_OBJECT_DEFINE(igQuaternionfList)
private:
    static igMetaField *k_data;
};
}
}

#endif
