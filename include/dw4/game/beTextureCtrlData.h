#ifndef DW4_GAME_BETEXTURECTRLDATA_H
#define DW4_GAME_BETEXTURECTRLDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/attrs/igTextureAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* 16 bytes */
class beTextureCtrlData : public igNamedObject {
public:
    igSmartPointer<igTextureAttr> _tex;            /* +12 */
    IG_OBJECT_DEFINE(beTextureCtrlData)
private:
    static igMetaField *k_tex;
};
}
}

#endif
