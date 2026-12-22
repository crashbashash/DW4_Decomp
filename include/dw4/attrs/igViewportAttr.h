#ifndef DW4_ATTRS_IGVIEWPORTATTR_H
#define DW4_ATTRS_IGVIEWPORTATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igScissorExt.h"

namespace Gap {
namespace Attrs {
/* 40 bytes */
class igViewportAttr : public igVisualAttribute {
public:
    int _x;                                        /* +12 */
    int _y;                                        /* +16 */
    int _w;                                        /* +20 */
    int _h;                                        /* +24 */
    igSmartPointer<igScissorExt> _scissorExt;      /* +28 */
    float _nearZ;                                  /* +32 */
    float _farZ;                                   /* +36 */
    IG_OBJECT_DEFINE(igViewportAttr)
private:
    static igMetaField *k_x;
    static igMetaField *k_y;
    static igMetaField *k_w;
    static igMetaField *k_h;
    static igMetaField *k_scissorExt;
    static igMetaField *k_nearZ;
    static igMetaField *k_farZ;
public:
    virtual void apply(igVisualContext *vc);
    inline virtual void setRegion(int x, int y, int w, int h, float nearZ = 0.f, float farZ = 1.f) {
        _x = x;
        _y = y;
        _w = w;
        _h = h;
        _nearZ = nearZ;
        _farZ = farZ;
    }
    inline void getRegion(int &x, int &y, int &w, int &h) const { x = _x; y = _y; w = _w; h = _h; }
    virtual void synchronizeDefault(igVisualContext *vc);
};
}
}

#endif
