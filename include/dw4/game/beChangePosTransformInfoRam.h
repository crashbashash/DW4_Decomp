#ifndef DW4_GAME_BECHANGEPOSTRANSFORMINFORAM_H
#define DW4_GAME_BECHANGEPOSTRANSFORMINFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igTransform.h"

namespace Gap {
namespace Bec {
/* 48 bytes */
class beChangePosTransformInfoRam : public beBaseInfoRam {
public:
    igSmartPointer<igTransform> _transform;        /* +44 */
    IG_OBJECT_DEFINE(beChangePosTransformInfoRam)
    static igMetaField *k_transform;
};
}
}

#endif
