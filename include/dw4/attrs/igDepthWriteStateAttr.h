#ifndef DW4_ATTRS_IGDEPTHWRITESTATEATTR_H
#define DW4_ATTRS_IGDEPTHWRITESTATEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 16 bytes */
class igDepthWriteStateAttr : public igVisualAttribute {
public:
    bool _enabled;                                 /* +12 */
    char _pad13[3];
    IG_OBJECT_DEFINE(igDepthWriteStateAttr)
private:
    static igMetaField *k_enabled;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setState(bool enabled);
    inline bool getState() const { return _enabled; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
