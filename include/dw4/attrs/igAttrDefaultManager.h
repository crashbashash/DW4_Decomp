#ifndef DW4_ATTRS_IGATTRDEFAULTMANAGER_H
#define DW4_ATTRS_IGATTRDEFAULTMANAGER_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Attrs {
/* 8 bytes */
class igAttrDefaultManager : public igObject {
public:
    IG_ABSTRACT_OBJECT_DEFINE(igAttrDefaultManager)
    virtual igSmartPointer<igAttr> getSharedDefaultAttr(igMetaObject *meta, int unitID) const;
    virtual igSmartPointer<igAttr> createDefaultAttr(igMetaObject *meta, int unitID) const = 0;
};
}
}

#endif
