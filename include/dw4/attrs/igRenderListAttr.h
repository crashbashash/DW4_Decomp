#ifndef DW4_ATTRS_IGRENDERLISTATTR_H
#define DW4_ATTRS_IGRENDERLISTATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igVisualContext.h"

namespace Gap {
namespace Attrs {
/* Draws a render list that is there already. 20 bytes. */
class igRenderListAttr : public igVisualAttribute {
public:
    int _handle;                                   /* +12 */
    igSmartPointer<igVisualContext> _vc;           /* +16 */
    IG_OBJECT_DEFINE(igRenderListAttr)
private:
    static igMetaField *k_handle;
    static igMetaField *k_vc;
public:
    virtual void releaseDefaults();
    virtual void apply(igVisualContext *vc);
    virtual void synchronizeDefault(igVisualContext *vc);
    virtual void reset();
    inline virtual void setVisualContext(igVisualContext *vc) { _vc = vc; }
};
}
}

#endif
