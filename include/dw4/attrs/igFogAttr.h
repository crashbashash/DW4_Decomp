#ifndef DW4_ATTRS_IGFOGATTR_H
#define DW4_ATTRS_IGFOGATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Attrs {
/* 44 bytes */
class igFogAttr : public igVisualAttribute {
public:
    IG_GFX_FOG_MODE _mode;                         /* +12 */
    float _nearVal;                                /* +16 */
    float _farVal;                                 /* +20 */
    float _density;                                /* +24 */
    igVec4f _color;                                /* +28 */
    IG_OBJECT_DEFINE(igFogAttr)
private:
    static igMetaField *k_mode;
    static igMetaField *k_nearVal;
    static igMetaField *k_farVal;
    static igMetaField *k_density;
    static igMetaField *k_color;
public:
    virtual void apply(igVisualContext *rc);
    inline void setDensity(float fDensity) { _density = fDensity; }
    inline float getDensity() const { return _density; }
    inline void setMode(IG_GFX_FOG_MODE iMode) { _mode = iMode; }
    inline int getMode() const { return _mode; }
    inline void setColor(const igVec4f &color) { _color = color; }
    inline void setNearFar(float fNear, float fFar) { _nearVal = fNear; _farVal = fFar; }
    inline void getNearFar(float *pfNear, float *pfFar) const { *pfNear = _nearVal; *pfFar = _farVal; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
