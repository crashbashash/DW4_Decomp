#ifndef DW4_BASE_IGITEMDATABASEFIELD_H
#define DW4_BASE_IGITEMDATABASEFIELD_H

#include "dw4/core/igCompoundMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Opt {
/* 56 bytes */
class igItemDataBaseField : public igCompoundMetaField {
public:
    IG_OBJECT_DEFINE(igItemDataBaseField)
    IG_METAFIELD_SETUP(igItemDataBaseField)
    virtual void initDefaults();
    virtual unsigned short computeSize();
    static void arkRegisterCompoundFields(igMetaFieldList *fieldList);
};
}
}

#endif
