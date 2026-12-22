#ifndef DW4_MATHS_IGVOLUMELIST_H
#define DW4_MATHS_IGVOLUMELIST_H

#include "dw4/core/igTObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVolume.h"

namespace Gap {
namespace Math {
/* 20 bytes */
class igVolumeList : public Core::igTObjectList<igVolume> {
public:
    IG_OBJECT_DEFINE(igVolumeList)
};
}
}

#endif
