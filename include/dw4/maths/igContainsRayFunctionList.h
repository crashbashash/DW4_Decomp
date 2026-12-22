#ifndef DW4_MATHS_IGCONTAINSRAYFUNCTIONLIST_H
#define DW4_MATHS_IGCONTAINSRAYFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igContainsRayFunctionList : public Core::igTDataList<igContainsRayFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igContainsRayFunctionList)
};
}
}

#endif
