#ifndef DW4_ATTRS_IGSETRENDERDESTINATIONATTR_H
#define DW4_ATTRS_IGSETRENDERDESTINATIONATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/attrs/igRenderDestinationAttr.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"

namespace Gap {
namespace Attrs {
/* Makes a buffer the one that is drawn into. 16 bytes. */
class igSetRenderDestinationAttr : public igVisualAttribute {
public:
    igSmartPointer<igRenderDestinationAttr> _pRDAttr; /* +12 */
    IG_OBJECT_DEFINE(igSetRenderDestinationAttr)
private:
    static igMetaField *k_pRDAttr;
public:
    virtual void releaseDefaults();
    virtual void reset();
    virtual void apply(igVisualContext *pVC);
    inline void setRenderDestinationAttr(igRenderDestinationAttr *pRDAttr) { _pRDAttr = pRDAttr; }
    inline igRenderDestinationAttr *getRenderDestinationAttr(void) { return _pRDAttr; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
