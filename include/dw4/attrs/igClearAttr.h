#ifndef DW4_ATTRS_IGCLEARATTR_H
#define DW4_ATTRS_IGCLEARATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Attrs {
/* Clears the colour, the depth and the stencil, as its mode says. 72 bytes. */
class igClearAttr : public igVisualAttribute {
public:
    unsigned int _clearMode;                       /* +12 */
    igVec4f _color;                                /* +16 */
    igVec4f _accum;                                /* +32 */
    double _depth;                                 /* +48 */
    unsigned int _stencil;                         /* +56 */
    unsigned int _colorPacked;                     /* +60 */
    float _depthF;                                 /* +64 */
    char _pad68[4];
    IG_OBJECT_DEFINE(igClearAttr)
private:
    static igMetaField *k_clearMode;
    static igMetaField *k_color;
    static igMetaField *k_accum;
    static igMetaField *k_depth;
    static igMetaField *k_stencil;
    static igMetaField *k_colorPacked;
    static igMetaField *k_depthF;
public:
    virtual void initDefaults();
    virtual void postFileRead();
    virtual void apply(igVisualContext *vc);
    inline void setMode(unsigned int cmode) { _clearMode = cmode; }
    inline unsigned int getMode() { return _clearMode; }
    inline void setColor(const igVec4f &color) { _color = color; _colorPacked = color.packColor(); }
    inline void setDepth(float depth) { _depth = depth; _depthF = depth; }
    inline float getDepth() { return _depthF; }
    inline void setStencil(unsigned int stencil) { _stencil = stencil; }
    inline unsigned int getStencil() { return _stencil; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
