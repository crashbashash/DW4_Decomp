#ifndef DW4_ATTRS_IGGENERICATTRDEFAULTMANAGER_H
#define DW4_ATTRS_IGGENERICATTRDEFAULTMANAGER_H

#include "dw4/attrs/igAttrDefaultManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Attrs {
/* Defaults as the attribute's own class has them, for a traversal without a visual context. 8 bytes. */
class igGenericAttrDefaultManager : public igAttrDefaultManager {
public:
    IG_OBJECT_DEFINE(igGenericAttrDefaultManager)
    virtual igSmartPointer<igAttr> createDefaultAttr(igMetaObject *meta, int unitID) const;
};
}
}

#endif
