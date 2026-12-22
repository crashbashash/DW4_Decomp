#ifndef DW4_MATHS_IGEXTENDBYFUNCTIONLIST_H
#define DW4_MATHS_IGEXTENDBYFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igExtendByFunctionList : public Core::igTDataList<igExtendByFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igExtendByFunctionList)
};
}
}

#endif
