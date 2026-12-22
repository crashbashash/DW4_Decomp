#ifndef DW4_GFX_IGDISABLEEXT_H
#define DW4_GFX_IGDISABLEEXT_H

#include "dw4/core/igContextExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* Switches off capabilities of the hardware, as if it did not have them. 20 bytes. */
class igDisableExt : public igContextExt {
public:
    enum IG_GFX_DISABLE_STATE { IG_GFX_DISABLE_TEXTURE = 0, IG_GFX_DISABLE_LIGHTING, IG_GFX_DISABLE_BLENDING, IG_GFX_DISABLE_TEXTUREMATRIX, IG_GFX_DISABLE_FOG, IG_GFX_DISABLE_DEPTHTEST, IG_GFX_DISABLE_VERTEXBLENDING, IG_GFX_DISABLE_ALPHATEST, IG_GFX_DISABLE_CLIPPING, IG_GFX_DISABLE_CULLFACE, IG_GFX_DISABLE_VERTEXBLENDING_VU1, IG_GFX_DISABLE_MATRIX_OPTIMIZATION, IG_GFX_DISABLE_PARTICLERENDER_VU1, IG_GFX_DISABLE_STENCIL };
    IG_ABSTRACT_OBJECT_DEFINE(igDisableExt)
    inline virtual int getDisableCapability(IG_GFX_DISABLE_STATE state) { return -1; }
    virtual void setDisableCapability(IG_GFX_DISABLE_STATE state, bool force) = 0;
};
}
}

#endif
