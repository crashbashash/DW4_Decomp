#ifndef DW4_MATHS_IGGETCENTERFUNCTIONLIST_H
#define DW4_MATHS_IGGETCENTERFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igGetCenterFunctionList : public Core::igTDataList<igGetCenterFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igGetCenterFunctionList)
};
}
}

#endif
