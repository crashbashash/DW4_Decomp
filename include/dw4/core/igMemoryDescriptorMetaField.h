#ifndef DW4_CORE_IGMEMORYDESCRIPTORMETAFIELD_H
#define DW4_CORE_IGMEMORYDESCRIPTORMETAFIELD_H

#include "dw4/core/igCompoundMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igMemoryDescriptorMetaField : public igCompoundMetaField {
public:
    IG_OBJECT_DEFINE(igMemoryDescriptorMetaField)
    IG_METAFIELD_SETUP(igMemoryDescriptorMetaField)
    virtual unsigned short computeSize();
    virtual void initDefaults();
    static void arkRegisterCompoundFields(igMetaFieldList *fieldList);
};
}
}

#endif
