#ifndef DW4_ATTRS_IGALPHAFUNCTIONATTR_H
#define DW4_ATTRS_IGALPHAFUNCTIONATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igCore.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Attrs {
/* The alpha test: which pixels are drawn, by their alpha. 20 bytes. */
class igAlphaFunctionAttr : public igVisualAttribute {
public:
    IG_GFX_ALPHA_FUNCTION _func;                   /* +12 */
    float _refValue;                               /* +16 */
    IG_OBJECT_DEFINE(igAlphaFunctionAttr)
private:
    static igMetaField *k_func;
    static igMetaField *k_refValue;
public:
    virtual void apply(igVisualContext *vc);
    virtual void setAlphaFunc(IG_GFX_ALPHA_FUNCTION afunc);
    inline IG_GFX_ALPHA_FUNCTION getAlphaFunc() const { return (IG_GFX_ALPHA_FUNCTION)(igEnum)_func; }
    virtual void setRefValue(float val);
    inline float getRefValue() const { return _refValue; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
