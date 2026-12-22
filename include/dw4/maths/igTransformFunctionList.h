#ifndef DW4_MATHS_IGTRANSFORMFUNCTIONLIST_H
#define DW4_MATHS_IGTRANSFORMFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igTransformFunctionList : public Core::igTDataList<igTransformFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igTransformFunctionList)
};
}
}

#endif
