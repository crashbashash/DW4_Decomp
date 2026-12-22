#ifndef DW4_GAME_BETEXTURECTRLWORK_H
#define DW4_GAME_BETEXTURECTRLWORK_H

#include "dw4/core/igObject.h"
#include "dw4/core/igNamedObjectList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Bec {
/* 16 bytes */
class beTextureCtrlWork : public igObject {
public:
    igSmartPointer<igNamedObjectList> _textureList; /* +8 */
    igSmartPointer<igNamedObjectList> _attributeList; /* +12 */
    IG_OBJECT_DEFINE(beTextureCtrlWork)
private:
    static igMetaField *k_textureList;
public:
    static igMetaField *k_attributeList;
};
}
}

#endif
