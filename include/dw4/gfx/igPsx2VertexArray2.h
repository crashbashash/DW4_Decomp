#ifndef DW4_GFX_IGPSX2VERTEXARRAY2_H
#define DW4_GFX_IGPSX2VERTEXARRAY2_H

#include "dw4/gfx/igVertexArray2.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

namespace Gap {
namespace Gfx {
/* 24 bytes */
class igPsx2VertexArray2 : public igVertexArray2 {
public:
    IG_OBJECT_DEFINE(igPsx2VertexArray2)
    virtual void releaseDefaults();
    virtual bool configure(IG_GFX_DRAW primitive, igIndexArray *indexArray = 0, igPrimLengthArray *primLengthArray = 0, igVisualContext *vc = 0);
    virtual void reset();
};
}
}

#endif
