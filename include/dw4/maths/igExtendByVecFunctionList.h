#ifndef DW4_MATHS_IGEXTENDBYVECFUNCTIONLIST_H
#define DW4_MATHS_IGEXTENDBYVECFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igExtendByVecFunctionList : public Core::igTDataList<igExtendByVecFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igExtendByVecFunctionList)
};
}
}

#endif
