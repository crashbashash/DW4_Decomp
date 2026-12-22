#ifndef DW4_GFX_IGMULTITEXTUREEXT_H
#define DW4_GFX_IGMULTITEXTUREEXT_H

#include "dw4/core/igContextExt.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Gfx {
/* Several textures on one surface: what each texture stage does with the one before. 20 bytes. */
class igMultiTextureExt : public igContextExt {
public:
    enum TEXTURE_FUNCTION_TYPE { IG_MULTITEXTURE_FUNCTION_TYPE_COLOR = 0, IG_MULTITEXTURE_FUNCTION_TYPE_ALPHA = 1, IG_MULTITEXTURE_FUNCTION_TYPE_COLOR_AND_ALPHA = 2 };
    enum TEXTURE_STAGE_TYPE { IG_MULTITEXTURE_STAGE_DISABLE = 0, IG_MULTITEXTURE_STAGE_COMBINE1 = 1, IG_MULTITEXTURE_STAGE_COMBINE2 = 2 };
    enum TEXTURE_FUNCTION { IG_MULTITEXTURE_FUNCTION_REPLACE = 0, IG_MULTITEXTURE_FUNCTION_MODULATE = 1, IG_MULTITEXTURE_FUNCTION_ADD = 2 };
    enum TEXTURE_ARGUMENT { IG_MULTITEXTURE_ARGUMENT_PREV_STAGE_OUTPUT = 0, IG_MULTITEXTURE_ARGUMENT_DIFFUSE = 1, IG_MULTITEXTURE_ARGUMENT_SPECULAR = 2, IG_MULTITEXTURE_ARGUMENT_TEXTURE = 3 };
    IG_ABSTRACT_OBJECT_DEFINE(igMultiTextureExt)
    virtual void setTextureStageType(int stage, TEXTURE_FUNCTION_TYPE functionType, TEXTURE_STAGE_TYPE type) = 0;
    virtual void setTextureStageFunction(int stage, TEXTURE_FUNCTION_TYPE functionType, TEXTURE_FUNCTION function) = 0;
    virtual void setTextureStageArgument(int stage, TEXTURE_FUNCTION_TYPE functionType, int argumentNumber, TEXTURE_ARGUMENT argument, unsigned int modifierFlags) = 0;
};
}
}

#endif
