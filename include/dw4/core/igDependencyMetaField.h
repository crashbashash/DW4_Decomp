#ifndef DW4_CORE_IGDEPENDENCYMETAFIELD_H
#define DW4_CORE_IGDEPENDENCYMETAFIELD_H

#include "dw4/core/igCompoundMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Core {
/* 56 bytes */
class igDependencyMetaField : public igCompoundMetaField {
public:
    IG_OBJECT_DEFINE(igDependencyMetaField)
    IG_METAFIELD_SETUP(igDependencyMetaField)
    virtual unsigned short computeSize();
    virtual void initDefaults();
    static void arkRegisterCompoundFields(igMetaFieldList *fieldList);
};
}
}

#endif
