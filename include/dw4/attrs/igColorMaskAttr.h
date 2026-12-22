#ifndef DW4_ATTRS_IGCOLORMASKATTR_H
#define DW4_ATTRS_IGCOLORMASKATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Attrs {
/* 20 bytes */
class igColorMaskAttr : public igVisualAttribute {
public:
    bool _red;                                     /* +12 */
    bool _green;                                   /* +13 */
    bool _blue;                                    /* +14 */
    bool _alpha;                                   /* +15 */
    unsigned int _unused;                          /* +16 */
    IG_OBJECT_DEFINE(igColorMaskAttr)
private:
    static igMetaField *k_red;
    static igMetaField *k_green;
    static igMetaField *k_blue;
    static igMetaField *k_alpha;
    static igMetaField *k_unused;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setMask(bool r, bool g, bool b, bool a);
    inline void getMask(bool &r, bool &g, bool &b, bool &a) const { r = _red; g = _green; b = _blue; a = _alpha; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
