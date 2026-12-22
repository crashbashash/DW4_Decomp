#ifndef DW4_ATTRS_IGNORMALIZENORMALSSTATEATTR_H
#define DW4_ATTRS_IGNORMALIZENORMALSSTATEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 16 bytes */
class igNormalizeNormalsStateAttr : public igVisualAttribute {
public:
    bool _enabled;                                 /* +12 */
    char _pad13[3];
    IG_OBJECT_DEFINE(igNormalizeNormalsStateAttr)
private:
    static igMetaField *k_enabled;
public:
    virtual void apply(igVisualContext *vc);
    inline void setState(bool enabled) { _enabled = enabled; }
    inline bool getState() const { return _enabled; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
