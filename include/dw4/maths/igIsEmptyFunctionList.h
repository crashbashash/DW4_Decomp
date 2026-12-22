#ifndef DW4_MATHS_IGISEMPTYFUNCTIONLIST_H
#define DW4_MATHS_IGISEMPTYFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igIsEmptyFunctionList : public Core::igTDataList<igIsEmptyFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igIsEmptyFunctionList)
};
}
}

#endif
