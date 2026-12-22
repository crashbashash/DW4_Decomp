#ifndef DW4_GFX_IGTRACKEDELEMENTMETAFIELD_H
#define DW4_GFX_IGTRACKEDELEMENTMETAFIELD_H

#include "dw4/core/igCompoundMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 56 bytes */
class igTrackedElementMetaField : public igCompoundMetaField {
public:
    IG_OBJECT_DEFINE(igTrackedElementMetaField)
    IG_METAFIELD_SETUP(igTrackedElementMetaField)
    virtual unsigned short computeSize();
    virtual void initDefaults();
    static void arkRegisterCompoundFields(igMetaFieldList *fieldList);
};
}
}

#endif
