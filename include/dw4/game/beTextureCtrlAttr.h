#ifndef DW4_GAME_BETEXTURECTRLATTR_H
#define DW4_GAME_BETEXTURECTRLATTR_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igAttrSet.h"

namespace Gap {
namespace Bec {
/* A part of a model that waits for the texture of a name. 16 bytes. */
class beTextureCtrlAttr : public igNamedObject {
public:
    igSmartPointer<igAttrSet> _attrSet;            /* +12 */
    IG_OBJECT_DEFINE(beTextureCtrlAttr)
private:
    static igMetaField *k_attrSet;
};
}
}

#endif
