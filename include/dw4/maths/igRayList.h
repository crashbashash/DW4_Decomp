#ifndef DW4_MATHS_IGRAYLIST_H
#define DW4_MATHS_IGRAYLIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igRay.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igRayList : public Core::igTObjectList<igRay> {
public:
    IG_OBJECT_DEFINE(igRayList)
};
}
}

#endif
