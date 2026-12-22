namespace Gap {
namespace Sg {

/* Turns one stage's combine mode into the way its pass blends with the ones before it: the pass's texture replaces, and
 * the blend function multiplies, adds or blends by alpha. The result tells which stages can share a pass; 9 shares none. */
int igMultiTextureShader::processFunction(igTextureFunctionAttr *multitextureFunction, igTextureFunctionAttr *textureFunctionMultipass, igBlendFunctionAttr *blendFunction, bool testOnly)
{
    int result;
    textureFunctionMultipass->_mode = multitextureFunction->_mode;
    switch (multitextureFunction->_mode) {
    case 1:
        result = 2;
        if (!testOnly) {
            textureFunctionMultipass->_mode = 0;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_DESTINATION_COLOR);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ZERO);
        }
        break;
    case 2:
        result = 1;
        if (!testOnly) {
            textureFunctionMultipass->_mode = 0;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE);
        }
        break;
    case 3:
        textureFunctionMultipass->_mode = 0;
        result = 9;
        blendFunction->_eq = 1;
        break;
    case 4:
        textureFunctionMultipass->_mode = 0;
        result = 9;
        blendFunction->_eq = 2;
        break;
    case 11:
        result = 9;
        if (!testOnly) {
            textureFunctionMultipass->_mode = 0;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
        }
        break;
    default:
        textureFunctionMultipass->_mode = 0;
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
    /* matching construct: tools/dispatcher/regalloc.py — the counters, the result and the end are declared ahead of the
     * loops that use them, in this order; it settles their saved registers and the first spill slot */
    int index = 0;
    int stage;
    int result;
    int passStage;
    int end;
    int start = 0;
    igSmartPointer<igAttrList> attrs = igSmartPointer<igAttrList>(igAttrList::_instantiateFromPool(getMemoryPool()));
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
        if (((igTextureFunctionAttr *)getPassAttrs(i)->get(0))->getMode() == 0) {
            start = i;
        }
    }
    int first = start;
    for (; start < _numTotalPasses; start++) {
        attrs->concatenate(getPassAttrs(start));
    }
    _platformAttrLists->setCount(_numTotalPasses - first);
    for (int i = 0; i < _numTotalPasses - first; i++) {
        igSmartPointer<igAttrList> list = igSmartPointer<igAttrList>(igAttrList::_instantiateFromPool(getMemoryPool()));
        _platformAttrLists->set(i, list);
        list = 0;
    }
    end = (_numTotalPasses - first) * 4;
    igSmartPointer<igBlendFunctionAttr> blendFunction = igSmartPointer<igBlendFunctionAttr>(igBlendFunctionAttr::_instantiateFromPool(getMemoryPool()));
    igSmartPointer<igBlendStateAttr> blendState = igSmartPointer<igBlendStateAttr>(igBlendStateAttr::_instantiateFromPool(getMemoryPool()));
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
        igSmartPointer<igPixelPipelineModeAttr> pipelineMode = igSmartPointer<igPixelPipelineModeAttr>(igPixelPipelineModeAttr::_instantiateFromPool(getMemoryPool()));
        pipelineMode->setPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE);
        igSmartPointer<igMultiPassStateAttr> multiPass = igSmartPointer<igMultiPassStateAttr>(igMultiPassStateAttr::_instantiateFromPool(getMemoryPool()));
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
    igSmartPointer<igAlphaStateAttr> alphaState = igSmartPointer<igAlphaStateAttr>(igAlphaStateAttr::_instantiateFromPool(getMemoryPool()));
    alphaState->setState(false);
    appendPlatformAttr(0, alphaState);
    for (stage = 0; stage < _numTextureStages; stage++) {
        if (index >= end) {
            break;
        }
        int hasMipMap;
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
    igSmartPointer<igBlendStateAttr> passBlendState = igSmartPointer<igBlendStateAttr>(igBlendStateAttr::_instantiateFromPool(getMemoryPool()));
    passBlendState->setState(true);
    if (index < end) {
        igSmartPointer<igPixelPipelineModeAttr> pipelineMode = igSmartPointer<igPixelPipelineModeAttr>(igPixelPipelineModeAttr::_instantiateFromPool(getMemoryPool()));
        pipelineMode->setPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE_DEFAULT);
        appendPlatformAttr(1, pipelineMode);
    }
    while (index < end) {
        int hasMipMap;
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
        igSmartPointer<igBlendFunctionAttr> passBlend = igSmartPointer<igBlendFunctionAttr>(igBlendFunctionAttr::_instantiateFromPool(getMemoryPool()));
        igSmartPointer<igTextureFunctionAttr> passFunction = igSmartPointer<igTextureFunctionAttr>(igTextureFunctionAttr::_instantiateFromPool(getMemoryPool()));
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
