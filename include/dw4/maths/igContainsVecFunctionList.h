#ifndef DW4_MATHS_IGCONTAINSVECFUNCTIONLIST_H
#define DW4_MATHS_IGCONTAINSVECFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igContainsVecFunctionList : public Core::igTDataList<igContainsVecFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igContainsVecFunctionList)
};
}
}

#endif
