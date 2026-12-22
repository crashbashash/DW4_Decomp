#ifndef DW4_ATTRS_IGSTENCILSTATEATTR_H
#define DW4_ATTRS_IGSTENCILSTATEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 16 bytes */
class igStencilStateAttr : public igVisualAttribute {
public:
    bool _enabled;                                 /* +12 */
    char _pad13[3];
    IG_OBJECT_DEFINE(igStencilStateAttr)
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
