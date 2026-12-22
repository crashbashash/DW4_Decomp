namespace Gap {
namespace Sg {

/* How a pass blends with the ones before it. */
enum { PASS_ADDS = 1, PASS_MODULATES = 2, PASS_ALONE = 9 };

/* red, green and blue */
enum { COLOR_COMPONENTS = 3 };

/* The attributes of a pass, in the order of its list. */
enum { PASS_FUNCTION, PASS_COORD_SOURCE, PASS_TEXTURE, PASS_TEXTURE_STATE, PASS_ATTR_COUNT };

/* Turns one stage's combine mode into the way its pass blends with the ones before it: the pass's texture replaces,
 * and the blend function multiplies, adds or blends by alpha. The result tells which stages can share a pass;
 * PASS_ALONE shares none. A bug of the original: the mode is stored even with {testOnly}, when optimizePasses passes
 * no function to store it in. */
int igMultiTextureShader::processFunction(igTextureFunctionAttr *multitextureFunction, igTextureFunctionAttr *textureFunctionMultipass, igBlendFunctionAttr *blendFunction, bool testOnly)
{
    int result;
    textureFunctionMultipass->_mode = multitextureFunction->_mode;
    switch (multitextureFunction->_mode) {
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA:
        result = PASS_MODULATES;
        if (!testOnly) {
            textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_DESTINATION_COLOR);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ZERO);
        }
        break;
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_ADD:
        result = PASS_ADDS;
        if (!testOnly) {
            textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE);
        }
        break;
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_SUBTRACT:
        textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
        result = PASS_ALONE;
        blendFunction->_eq = igBlendEquationExt::SUBTRACT;
        break;
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_DESTINATION_MINUS_SOURCE:
        textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
        result = PASS_ALONE;
        blendFunction->_eq = igBlendEquationExt::REVERSE_SUBTRACT;
        break;
    case igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_DESTINATION_ALPHA_DESTINATION_MINUS_SOURCE:
        result = PASS_ALONE;
        if (!testOnly) {
            textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
            blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
            blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
        }
        break;
    default:
        textureFunctionMultipass->_mode = igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE;
        result = PASS_ALONE;
        blendFunction->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
        blendFunction->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
        break;
    }
    return result;
}

/* Adds an attribute of a texture stage to a platform pass. */
template <class T> static inline void appendForStage(igMultiTextureShader *shader, int pass, T *attr, int stage)
{
    attr->setUnitID(stage);
    shader->appendPlatformAttr(pass, attr);
}

/* Takes the four attributes every pass has. */
static inline void takePass(const igSmartPointer<igAttrList> &attrs, int &index, igTextureFunctionAttr *&function, igTextureCoordSourceAttr *&coordSource, igTextureBindAttr *&texture, igTextureStateAttr *&textureState)
{
    function = (igTextureFunctionAttr *)attrs->get(index++);
    coordSource = (igTextureCoordSourceAttr *)attrs->get(index++);
    texture = (igTextureBindAttr *)attrs->get(index++);
    textureState = (igTextureStateAttr *)attrs->get(index++);
}

/* Takes the mipmap attribute a pass can have after its four, which makes the list one longer. */
static inline void takeMipMap(const igSmartPointer<igAttrList> &attrs, int &index, int &end, igAttr *&mipMap, int &hasMipMap)
{
    if (index < attrs->getCount() && attrs->get(index)->isOfType(igMipMapAttr::getClassMeta())) {
        hasMipMap = 1;
        mipMap = attrs->get(index);
        index++;
        end++;
    }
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
    /* does a texture have a fourth component, alpha? Then the first pass blends with what is behind it. */
    for (int i = 0; i < _numTotalPasses; i++) {
        igTextureBindAttr *bind = (igTextureBindAttr *)getAttr(i, PASS_TEXTURE);
        if (bind->getTexture() != 0) {
            igImage *image = bind->getTexture()->getImage(0);
            if (image != 0 && (int)image->_pz > COLOR_COMPONENTS) {
                blending = true;
                break;
            }
        }
    }
    /* the last pass that replaces; the attributes of the passes from there on, one after the other in `attrs` */
    for (int i = 1; i < _numTotalPasses; i++) {
        if (((igTextureFunctionAttr *)getPassAttrs(i)->get(PASS_FUNCTION))->getMode() == igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE) {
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
    int end = (_numTotalPasses - first) * PASS_ATTR_COUNT;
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
    /* the first platform pass: state for all its stages, then as many of the shader's passes as there are stages */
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
        takePass(attrs, index, function, coordSource, texture, textureState);
        int hasMipMap = 0;
        takeMipMap(attrs, index, end, mipMap, hasMipMap);
        appendForStage(this, 0, function, stage);
        appendForStage(this, 0, coordSource, stage);
        appendForStage(this, 0, texture, stage);
        appendForStage(this, 0, textureState, stage);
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
    /* each further platform pass: one of the shader's as its first stage, then those that blend the same way */
    while (index < end) {
        takePass(attrs, index, function, coordSource, texture, textureState);
        int hasMipMap = 0;
        takeMipMap(attrs, index, end, mipMap, hasMipMap);
        igSmartPointer<igBlendFunctionAttr> passBlend = igBlendFunctionAttr::_instantiateRefFromPool(getMemoryPool());
        igSmartPointer<igTextureFunctionAttr> passFunction = igTextureFunctionAttr::_instantiateRefFromPool(getMemoryPool());
        result = processFunction(function, passFunction, passBlend);
        appendPlatformAttr(pass, passBlendState);
        appendPlatformAttr(pass, passBlend);
        appendPlatformAttr(pass, alphaState);
        passFunction->setUnitID(0);
        appendPlatformAttr(pass, passFunction);
        appendForStage(this, pass, coordSource, 0);
        appendForStage(this, pass, texture, 0);
        appendForStage(this, pass, textureState, 0);
        if (hasMipMap == 1) {
            appendPlatformAttr(pass, mipMap);
        }
        passStage = 1;
        if (index < end && result != PASS_ALONE) {
            function = (igTextureFunctionAttr *)attrs->get(index);
            while (passStage < _numTextureStages && index < end && processFunction(function, 0, 0, true) == result) {
                takePass(attrs, index, function, coordSource, texture, textureState);
                hasMipMap = 0;
                takeMipMap(attrs, index, end, mipMap, hasMipMap);
                appendForStage(this, pass, function, passStage);
                appendForStage(this, pass, coordSource, passStage);
                appendForStage(this, pass, texture, passStage);
                appendForStage(this, pass, textureState, passStage);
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
