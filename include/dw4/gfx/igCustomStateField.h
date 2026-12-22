#ifndef DW4_GFX_IGCUSTOMSTATEFIELD_H
#define DW4_GFX_IGCUSTOMSTATEFIELD_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igMetaField.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Gfx {
/* One value of a custom state that a shader can name. 20 bytes. */
class igCustomStateField : public igNamedObject {
public:
    unsigned int _stateCollectionHandle;           /* +12 */
    igSmartPointer<igMetaField> _stateField;       /* +16 */
    IG_OBJECT_DEFINE(igCustomStateField)
protected:
    static igMetaField *k_stateCollectionHandle;
    static igMetaField *k_stateField;
};
}
}

#endif
