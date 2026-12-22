#ifndef DW4_GFX_IGPSX2DECALEXT_H
#define DW4_GFX_IGPSX2DECALEXT_H

#include "dw4/gfx/igDecalExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 32 bytes */
class igPsx2DecalExt : public igDecalExt {
public:
    igPsx2VisualContext *_context;                 /* +24 */
    unsigned int _offsetUnits;                     /* +28 */
    IG_OBJECT_DEFINE(igPsx2DecalExt)
protected:
    static igMetaField *k_context;
    static igMetaField *k_offsetUnits;
public:
    virtual void setContext(igContext *context);
    virtual void setDecalOffset(unsigned int offset);
};
}
}

#endif
