#ifndef DW4_MATHS_IGCONTAINSFUNCTIONLIST_H
#define DW4_MATHS_IGCONTAINSFUNCTIONLIST_H

#include "dw4/core/igTDataList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igMath.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igContainsFunctionList : public Core::igTDataList<igContainsFunctionPtr> {
public:
    IG_OBJECT_DEFINE(igContainsFunctionList)
};
}
}

#endif
