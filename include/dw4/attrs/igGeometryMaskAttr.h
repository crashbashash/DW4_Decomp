#ifndef DW4_ATTRS_IGGEOMETRYMASKATTR_H
#define DW4_ATTRS_IGGEOMETRYMASKATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igVertexComponentFilter.h"

namespace Gap {
namespace Attrs {
/* Which vertex components the next geometry uses. 16 bytes. */
class igGeometryMaskAttr : public igVisualAttribute {
public:
    unsigned int _mask;                            /* +12 */
    IG_OBJECT_DEFINE(igGeometryMaskAttr)
private:
    static igMetaField *k_mask;
public:
    virtual void apply(igVisualContext *vc);
    inline igVertexComponentFilter getMask() const { return igVertexComponentFilter(_mask); }
    inline void setMask(igVertexComponentFilter vertexMask) { _mask = vertexMask; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
