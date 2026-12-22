#ifndef DW4_MATHS_IGEXTENDBYRAYFUNCTIONLIST_H
#define DW4_MATHS_IGEXTENDBYRAYFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igExtendByRayFunctionList : public Core::igTDataList<igExtendByRayFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igExtendByRayFunctionList)
};
}
}

#endif
