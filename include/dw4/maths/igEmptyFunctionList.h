#ifndef DW4_MATHS_IGEMPTYFUNCTIONLIST_H
#define DW4_MATHS_IGEMPTYFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igEmptyFunctionList : public Core::igTDataList<igEmptyFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igEmptyFunctionList)
};
}
}

#endif
