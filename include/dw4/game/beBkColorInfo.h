#ifndef DW4_GAME_BEBKCOLORINFO_H
#define DW4_GAME_BEBKCOLORINFO_H

#include "dw4/game/beBaseInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Bec {
/* 44 bytes */
class beBkColorInfo : public beBaseInfo {
public:
    igVec4f _rgba;                                 /* +28 */
    IG_OBJECT_DEFINE(beBkColorInfo)
    static igMetaField *k_rgba;
};
}
}

#endif
