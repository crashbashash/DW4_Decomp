namespace Gap {
namespace Gfx {

void igPsx2BlendEquationExt::setContext(igContext *context)
{
    if (context != 0 && _context == 0) {
        _context = (igPsx2VisualContext *)context;
    }
}

void igPsx2BlendEquationExt::applyEquation()
{
    if (_equation == REVERSE_SUBTRACT) {
        IG_GFX_BLENDING_FUNCTION source = _context->getBlendingSource();
        IG_GFX_BLENDING_FUNCTION destination = _context->getBlendingDestination();

        if (source == IG_GFX_BLENDING_FUNCTION_DESTINATION_ALPHA && destination == IG_GFX_BLENDING_FUNCTION_ONE) {
            p2SetBlendEquation(2, 0, 1, 1, 0);
        } else {
            p2SetBlendEquation(1, 0, 2, 2, 128);
        }
    } else if (_equation == SUBTRACT) {
        p2SetBlendEquation(0, 1, 2, 2, 128);
    } else if (_equation == BLEND_CUSTOM_PSX2) {
        p2SetBlendEquation(_blendA, _blendB, _blendC, _blendD, _blendConstant);
    }
}

void igPsx2BlendEquationExt::setBlendFactors(int blendA, int blendB, int blendC, int blendD, char blendConstant) {
    _blendA = blendA;
    _blendB = blendB;
    _blendC = blendC;
    _blendD = blendD;
    _blendConstant = blendConstant;
}
}
}

