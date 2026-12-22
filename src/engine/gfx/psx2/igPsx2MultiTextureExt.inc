/* The visual context's texture function each TEXTURE_STAGE_TYPE stands for; the enum has three values, the table five. */
static const IG_GFX_TEXTURE_FUNCTION g_textureStageFunctions[] = {
    IG_GFX_TEXTURE_FUNCTION_REPLACE, IG_GFX_TEXTURE_FUNCTION_REPLACE, IG_GFX_TEXTURE_FUNCTION_MODULATE,
    IG_GFX_TEXTURE_FUNCTION_ADD, (IG_GFX_TEXTURE_FUNCTION)3,
};

namespace Gap {
namespace Gfx {

void igPsx2MultiTextureExt::setContext(igContext *context)
{
    _context = (igPsx2VisualContext *)context;
}

void igPsx2MultiTextureExt::setTextureStageType(int stage, TEXTURE_FUNCTION_TYPE functionType, TEXTURE_STAGE_TYPE type)
{
    _context->setTextureStageFunc(stage, g_textureStageFunctions[type]);
}

void igPsx2MultiTextureExt::setTextureStageFunction(int stage, TEXTURE_FUNCTION_TYPE functionType, TEXTURE_FUNCTION function)
{
    _blendFunction = (TEXTURE_FUNCTION_PSX2)function;
    applyBlendFunction(stage, functionType, function);
}

void igPsx2MultiTextureExt::setTextureStageArgument(int stage, TEXTURE_FUNCTION_TYPE functionType, int argumentNumber, TEXTURE_ARGUMENT argument, unsigned int modifierFlags)
{
}

/* Sets the GS blend equation of the pass that draws `stage`: the one of the reflected selectors while _blendingState
 * is set, otherwise the one _blendFunction stands for. */
void igPsx2MultiTextureExt::applyBlendFunction(int stage, TEXTURE_FUNCTION_TYPE functionType, TEXTURE_FUNCTION function)
{

    p2SelectProgram(stage);
    if (_blendingState) {
        p2SetBlendEquation(_blendA, _blendB, _blendC, _blendD, _blendFIX);
    } else {
        switch (_blendFunction) {
        case IG_MULTITEXTURE_FUNCTION_REPLACE:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               IG_MULTITEXTURE_BLENDING_ALPHA_FIX, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_ADD:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               IG_MULTITEXTURE_BLENDING_ALPHA_FIX, IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_SUBTRACT:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION,
                               IG_MULTITEXTURE_BLENDING_ALPHA_FIX, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_DESTINATION_MINUS_SOURCE:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION, IG_MULTITEXTURE_BLENDING_COLOR_SOURCE,
                               IG_MULTITEXTURE_BLENDING_ALPHA_FIX, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               IG_MULTITEXTURE_BLENDING_ALPHA_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_ADD_COLOR:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               IG_MULTITEXTURE_BLENDING_ALPHA_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_SUBTRACT:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION,
                               IG_MULTITEXTURE_BLENDING_ALPHA_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA_DESTINATION_MINUS_SOURCE:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION, IG_MULTITEXTURE_BLENDING_COLOR_SOURCE,
                               IG_MULTITEXTURE_BLENDING_ALPHA_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               IG_MULTITEXTURE_BLENDING_ALPHA_DESTINATION, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_ADD_COLOR:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               IG_MULTITEXTURE_BLENDING_ALPHA_DESTINATION, IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_SUBTRACT:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_SOURCE, IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION,
                               IG_MULTITEXTURE_BLENDING_ALPHA_DESTINATION, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               BLEND_FIX_ONE);
            break;
        case IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_DESTINATION_MINUS_SOURCE:
            p2SetBlendEquation(IG_MULTITEXTURE_BLENDING_COLOR_DESTINATION, IG_MULTITEXTURE_BLENDING_COLOR_SOURCE,
                               IG_MULTITEXTURE_BLENDING_ALPHA_DESTINATION, IG_MULTITEXTURE_BLENDING_COLOR_ZERO,
                               BLEND_FIX_ONE);
            break;
        }
    }
    p2SelectProgram(0);
}
}
}
