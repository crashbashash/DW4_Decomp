#ifndef DW4_MATHS_IGVEC4UCLIST_H
#define DW4_MATHS_IGVEC4UCLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec4uc.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igVec4ucList : public Core::igTDataList<igVec4uc> {
public:
    IG_OBJECT_DEFINE(igVec4ucList)
private:
    static igMetaField *k_data;
};
}
}

#endif
