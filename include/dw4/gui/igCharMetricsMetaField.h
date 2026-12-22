#ifndef DW4_GUI_IGCHARMETRICSMETAFIELD_H
#define DW4_GUI_IGCHARMETRICSMETAFIELD_H

#include "dw4/core/igCompoundMetaField.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gui {
/* 56 bytes */
class igCharMetricsMetaField : public igCompoundMetaField {
public:
    IG_OBJECT_DEFINE(igCharMetricsMetaField)
    IG_METAFIELD_SETUP(igCharMetricsMetaField)
    virtual unsigned short computeSize();
    virtual void initDefaults();
    static void arkRegisterCompoundFields(igMetaFieldList *fieldList);
};
}
}

#endif
