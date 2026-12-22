#ifndef DW4_MATHS_IGINTERSECTIONFUNCTIONLIST_H
#define DW4_MATHS_IGINTERSECTIONFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igIntersectionFunctionList : public Core::igTDataList<igIntersectionFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igIntersectionFunctionList)
};
}
}

#endif
