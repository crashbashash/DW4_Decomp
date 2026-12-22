#ifndef DW4_ATTRS_IGCOLORATTR_H
#define DW4_ATTRS_IGCOLORATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/maths/igVec4f.h"

namespace Gap {
namespace Attrs {
/* The colour of geometry that has none in its vertices. 32 bytes. */
class igColorAttr : public igVisualAttribute {
public:
    igVec4f _color;                                /* +12 */
    unsigned int _colorPacked;                     /* +28 */
    IG_OBJECT_DEFINE(igColorAttr)
private:
    static igMetaField *k_color;
    static igMetaField *k_colorPacked;
    static void colorChanged(igObject *obj);
public:
    virtual void initDefaults();
    virtual void postFileRead();
    virtual void apply(igVisualContext *vc);
    inline virtual void set(const igVec4f &color) { _color = color; colorChanged(this); }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
