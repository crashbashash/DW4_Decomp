#ifndef DW4_GFX_IGPSX2MULTITEXTUREEXT_H
#define DW4_GFX_IGPSX2MULTITEXTUREEXT_H

#include "dw4/gfx/igMultiTextureExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* 52 bytes */
class igPsx2MultiTextureExt : public igMultiTextureExt {
public:
    enum BLENDING_FUNCTION_ALPHA_PSX2 { IG_MULTITEXTURE_BLENDING_ALPHA_SOURCE, IG_MULTITEXTURE_BLENDING_ALPHA_DESTINATION, IG_MULTITEXTURE_BLENDING_ALPHA_FIX };
    enum BLENDING_FUNCTION_COLOR_PSX2 { IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION, IG_MULTITEXTURE_BLENDING_COLOR_ZERO };
    enum TEXTURE_FUNCTION_PSX2 { IG_MULTITEXTURE_FUNCTION_REPLACE, IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA, IG_MULTITEXTURE_FUNCTION_ADD, IG_MULTITEXTURE_FUNCTION_SUBTRACT, IG_MULTITEXTURE_FUNCTION_DESTINATION_MINUS_SOURCE, IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_ADD_COLOR, IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_SUBTRACT, IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_DESTINATION_MINUS_SOURCE, IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA, IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_ADD_COLOR, IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_SUBTRACT, IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_DESTINATION_MINUS_SOURCE };
    igPsx2VisualContext *_context;                 /* +20 */
    TEXTURE_FUNCTION_PSX2 _blendFunction;          /* +24 */
    bool _blendingState;                           /* +28 */
    char _pad29[3];
    BLENDING_FUNCTION_COLOR_PSX2 _blendA;          /* +32 */
    BLENDING_FUNCTION_COLOR_PSX2 _blendB;          /* +36 */
    BLENDING_FUNCTION_ALPHA_PSX2 _blendC;          /* +40 */
    BLENDING_FUNCTION_COLOR_PSX2 _blendD;          /* +44 */
    unsigned char _blendFIX;                       /* +48 */
    char _pad49[3];
    IG_OBJECT_DEFINE(igPsx2MultiTextureExt)
protected:
    static igMetaField *k_context;
    static igMetaField *k_blendFunction;
    static igMetaField *k_blendingState;
    static igMetaField *k_blendA;
    static igMetaField *k_blendB;
    static igMetaField *k_blendC;
    static igMetaField *k_blendD;
    static igMetaField *k_blendFIX;
public:
    virtual void setContext(igContext *context);
    virtual void setTextureStageType(int stage, TEXTURE_FUNCTION_TYPE functionType, TEXTURE_STAGE_TYPE type);
    virtual void setTextureStageFunction(int stage, TEXTURE_FUNCTION_TYPE functionType, TEXTURE_FUNCTION function);
    virtual void setTextureStageArgument(int stage, TEXTURE_FUNCTION_TYPE functionType, int argumentNumber, TEXTURE_ARGUMENT argument, unsigned int modifierFlags);
    void applyBlendFunction(int stage, TEXTURE_FUNCTION_TYPE functionType, TEXTURE_FUNCTION function);
    static igMetaEnum *getBLENDING_FUNCTION_ALPHA_PSX2MetaEnum();
    static igMetaEnum *getBLENDING_FUNCTION_COLOR_PSX2MetaEnum();
    static igMetaEnum *getTEXTURE_FUNCTION_PSX2MetaEnum();
private:
    static igMetaEnum *BLENDING_FUNCTION_ALPHA_PSX2_Meta;
    static igMetaEnum *BLENDING_FUNCTION_COLOR_PSX2_Meta;
    static igMetaEnum *TEXTURE_FUNCTION_PSX2_Meta;
};
}
}

#endif
