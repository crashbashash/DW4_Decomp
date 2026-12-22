#ifndef DW4_GFX_IGPSX2BLENDEQUATIONEXT_H
#define DW4_GFX_IGPSX2BLENDEQUATIONEXT_H

#include "dw4/gfx/igBlendEquationExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 48 bytes */
class igPsx2BlendEquationExt : public igBlendEquationExt {
public:
    igPsx2VisualContext *_context;                 /* +24 */
    int _blendA;                                   /* +28 */
    int _blendB;                                   /* +32 */
    int _blendC;                                   /* +36 */
    int _blendD;                                   /* +40 */
    char _blendConstant;                           /* +44 */
    char _pad45[3];
    IG_OBJECT_DEFINE(igPsx2BlendEquationExt)
protected:
    static igMetaField *k_context;
    static igMetaField *k_blendA;
    static igMetaField *k_blendB;
    static igMetaField *k_blendC;
    static igMetaField *k_blendD;
    static igMetaField *k_blendConstant;
public:
    virtual void setContext(igContext *context);
    virtual void applyEquation();
    void setBlendFactors(int blendA, int blendB, int blendC, int blendD, char blendConstant);
};
}
}

#endif
