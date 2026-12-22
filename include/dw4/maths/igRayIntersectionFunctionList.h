#ifndef DW4_MATHS_IGRAYINTERSECTIONFUNCTIONLIST_H
#define DW4_MATHS_IGRAYINTERSECTIONFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igRayIntersectionFunctionList : public Core::igTDataList<igRayIntersectionFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igRayIntersectionFunctionList)
};
}
}

#endif
