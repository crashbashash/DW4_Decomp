namespace Gap {
namespace Sg {

/* Turns one stage's combine mode into the way its pass blends with the ones before it: the pass's texture replaces, and
 * the blend function multiplies, adds or blends by alpha. The result tells which stages can share a pass; 9 shares none. */
int igMultiTextureShader::processFunction(igTextureFunctionAttr *multitextureFunction, igTextureFunctionAttr *textureFunctionMultipass, igBlendFunctionAttr *blendFunction, bool testOnly)
{
    int result;
    textureFunctionMultipass->_mode = multitextureFunction->_mode;
    switch (multitextureFunction->_mode) {
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA:
        result = 2;
        if (!testOnly) {
            textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_DESTINATION_COLOR);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ZERO);
        }
        break;
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_ADD:
        result = 1;
        if (!testOnly) {
            textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE);
        }
        break;
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_SUBTRACT:
        textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
        result = 9;
        blendFunction->_eq = igBlendEquationExt::SUBTRACT;
        break;
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_DESTINATION_MINUS_SOURCE:
        textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
        result = 9;
        blendFunction->_eq = igBlendEquationExt::REVERSE_SUBTRACT;
        break;
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_DESTINATION_MINUS_SOURCE:
        result = 9;
        if (!testOnly) {
            textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
        }
        break;
    default:
        textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
        result = 9;
        blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
        blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
        break;
    }
    return result;
}

/* Folds the shader's passes into platform passes. The passes before the last one that replaces are covered by it and
 * dropped; the first platform pass then takes as many of the others as the hardware has texture stages, and each later
 * one blends over it and takes the stages that follow while they blend the same way. Each pass's list holds its texture
 * function, coordinate source, texture and texture state, with an optional mipmap attribute after them. */
void igMultiTextureShader::optimizePasses()
{
    int start = 0;
    int index = 0;
    int stage;
    int result;
    int passStage;
    igSmartPointer<igAttrList> attrs = igAttrList::_instantiateRefFromPool(getMemoryPool());
    bool blending = false;
    _numTotalPasses = getPassCount();
    for (int i = 0; i < _numTotalPasses; i++) {
        igTextureBindAttr *bind = (igTextureBindAttr *)getAttr(i, 2);
        if (bind->getTexture() != 0) {
            igImage *image = bind->getTexture()->getImage(0);
            if (image != 0 && (int)image->_pz > 3) {
                blending = true;
                break;
            }
        }
    }
    for (int i = 1; i < _numTotalPasses; i++) {
        if (((igTextureFunctionAttr *)getPassAttrs(i)->get(0))->getMode() == igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE) {
            start = i;
        }
    }
    int first = start;
    for (; start < _numTotalPasses; start++) {
        attrs->concatenate(getPassAttrs(start));
    }
    _platformAttrLists->setCount(_numTotalPasses - first);
    for (int i = 0; i < _numTotalPasses - first; i++) {
        igSmartPointer<igAttrList> list = igAttrList::_instantiateRefFromPool(getMemoryPool());
        _platformAttrLists->set(i, list);
        list = 0;
    }
    int end = (_numTotalPasses - first) * 4;
    igSmartPointer<igBlendFunctionAttr> blendFunction = igBlendFunctionAttr::_instantiateRefFromPool(getMemoryPool());
    igSmartPointer<igBlendStateAttr> blendState = igBlendStateAttr::_instantiateRefFromPool(getMemoryPool());
    if (blending == true) {
        blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
        blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
    }
    igTextureBindAttr *texture = 0;
    igTextureStateAttr *textureState = 0;
    igTextureCoordSourceAttr *coordSource = 0;
    igTextureFunctionAttr *function = 0;
    igAttr *mipMap = 0;
    if (_numTextureStages > 1) {
        igSmartPointer<igPixelPipelineModeAttr> pipelineMode = igPixelPipelineModeAttr::_instantiateRefFromPool(getMemoryPool());
        pipelineMode->setPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE);
        igSmartPointer<igMultiPassStateAttr> multiPass = igMultiPassStateAttr::_instantiateRefFromPool(getMemoryPool());
        multiPass->setNumPasses(_numTotalPasses - first);
        appendPlatformAttr(0, pipelineMode);
        appendPlatformAttr(0, multiPass);
        blendState->setState(true);
        if (!blending) {
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ZERO);
            blendFunction->setUnitID(0);
            blending = true;
        }
    }
    blendState->setState(blending);
    appendPlatformAttr(0, blendState);
    if (blending == true) {
        appendPlatformAttr(0, blendFunction);
    }
    igSmartPointer<igAlphaStateAttr> alphaState = igAlphaStateAttr::_instantiateRefFromPool(getMemoryPool());
    alphaState->setState(false);
    appendPlatformAttr(0, alphaState);
    for (stage = 0; stage < _numTextureStages; stage++) {
        if (index >= end) {
            break;
        }
        function = (igTextureFunctionAttr *)attrs->get(index++);
        coordSource = (igTextureCoordSourceAttr *)attrs->get(index++);
        texture = (igTextureBindAttr *)attrs->get(index++);
        textureState = (igTextureStateAttr *)attrs->get(index++);
        int hasMipMap = 0;
        if (index < attrs->getCount() && attrs->get(index)->isOfType(igMipMapAttr::getClassMeta())) {
            hasMipMap = 1;
            mipMap = attrs->get(index);
            index++;
            end++;
        }
        function->setUnitID(stage);
        appendPlatformAttr(0, function);
        coordSource->setUnitID(stage);
        appendPlatformAttr(0, coordSource);
        texture->setUnitID(stage);
        appendPlatformAttr(0, texture);
        textureState->setUnitID(stage);
        appendPlatformAttr(0, textureState);
        if (hasMipMap) {
            appendPlatformAttr(0, mipMap);
        }
    }
    int pass = 1;
    igSmartPointer<igBlendStateAttr> passBlendState = igBlendStateAttr::_instantiateRefFromPool(getMemoryPool());
    passBlendState->setState(true);
    if (index < end) {
        igSmartPointer<igPixelPipelineModeAttr> pipelineMode = igPixelPipelineModeAttr::_instantiateRefFromPool(getMemoryPool());
        pipelineMode->setPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE_DEFAULT);
        appendPlatformAttr(1, pipelineMode);
    }
    while (index < end) {
        function = (igTextureFunctionAttr *)attrs->get(index++);
        coordSource = (igTextureCoordSourceAttr *)attrs->get(index++);
        texture = (igTextureBindAttr *)attrs->get(index++);
        textureState = (igTextureStateAttr *)attrs->get(index++);
        int hasMipMap = 0;
        if (index < attrs->getCount() && attrs->get(index)->isOfType(igMipMapAttr::getClassMeta())) {
            hasMipMap = 1;
            mipMap = attrs->get(index);
            index++;
            end++;
        }
        igSmartPointer<igBlendFunctionAttr> passBlend = igBlendFunctionAttr::_instantiateRefFromPool(getMemoryPool());
        igSmartPointer<igTextureFunctionAttr> passFunction = igTextureFunctionAttr::_instantiateRefFromPool(getMemoryPool());
        result = processFunction(function, passFunction, passBlend);
        appendPlatformAttr(pass, passBlendState);
        appendPlatformAttr(pass, passBlend);
        appendPlatformAttr(pass, alphaState);
        passFunction->setUnitID(0);
        appendPlatformAttr(pass, passFunction);
        coordSource->setUnitID(0);
        appendPlatformAttr(pass, coordSource);
        texture->setUnitID(0);
        appendPlatformAttr(pass, texture);
        textureState->setUnitID(0);
        appendPlatformAttr(pass, textureState);
        if (hasMipMap == 1) {
            appendPlatformAttr(pass, mipMap);
        }
        passStage = 1;
        if (index < end && result != 9) {
            function = (igTextureFunctionAttr *)attrs->get(index);
            while (passStage < _numTextureStages && index < end && processFunction(function, 0, 0, true) == result) {
                function = (igTextureFunctionAttr *)attrs->get(index++);
                coordSource = (igTextureCoordSourceAttr *)attrs->get(index++);
                texture = (igTextureBindAttr *)attrs->get(index++);
                textureState = (igTextureStateAttr *)attrs->get(index++);
                hasMipMap = 0;
                if (index < attrs->getCount() && attrs->get(index)->isOfType(igMipMapAttr::getClassMeta())) {
                    hasMipMap = 1;
                    mipMap = attrs->get(index);
                    index++;
                    end++;
                }
                function->setUnitID(passStage);
                appendPlatformAttr(pass, function);
                coordSource->setUnitID(passStage);
                appendPlatformAttr(pass, coordSource);
                texture->setUnitID(passStage);
                appendPlatformAttr(pass, texture);
                textureState->setUnitID(passStage);
                appendPlatformAttr(pass, textureState);
                if (hasMipMap == 1) {
                    appendPlatformAttr(pass, mipMap);
                }
                if (index < end) {
                    function = (igTextureFunctionAttr *)attrs->get(index);
                }
                passStage++;
            }
        }
        pass++;
    }
    _platformAttrLists->setCount(pass);
    _isOptimized = true;
}
}
}
