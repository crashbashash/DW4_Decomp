long long g_redundantColorCount;
long long g_redundantVertexBlendingCount;
long long g_redundantShadeModeCount;
long long g_redundantClippingCount;
unsigned int g_redundantCounts[IG_GFX_STATISTIC_REDUNDANT_END + 1 - IG_GFX_STATISTIC_REDUNDANT_START];

namespace Gap {
namespace Gfx {

void igPsx2VisualContext::initializeState() {
    setStackSize(IG_GFX_MATRIX_STACK_PROJECTION, 4);
    setStackSize(IG_GFX_MATRIX_STACK_MODELVIEW, 4);
    setStackSize(IG_GFX_MATRIX_STACK_TEXTURE_0, 4);
    setViewport(0, 0, _iDisplayWidth, _iDisplayHeight, 0.0f, 1.0f);
    resetToDefault(IG_GFX_DEFAULT_STATE_ALL);
    setMatrixOptimizationState(1);
}

void igPsx2VisualContext::resetToDefault(IG_GFX_DEFAULT_STATE which) {
    igVisualContext::resetToDefault(which);
    if (which & IG_GFX_DEFAULT_STATE_TEXTURE) {
        setTextureFuncAndColorComponent(getTextureStageFunc(0), 1);
    }
    if (which & IG_GFX_DEFAULT_STATE_MODES) {
        igDecalExt *decalExt = (igDecalExt *)getExt("igDecalExt");
        if (decalExt != 0) {
            decalExt->setDecalOffset(0);
        }
    }
    if (which & IG_GFX_DEFAULT_STATE_MATERIAL) {
        setMaterialSlot(0);
    }
    if (which & IG_GFX_DEFAULT_STATE_RENDER_MODE) {
        setRenderSides(IG_GFX_RENDER_SIDE_FRONT_AND_BACK);
    }
    igMatrix44f identity;
    identity.makeIdentity();
    setMatrixPsx2(MATRIX_STACK_TEXGEN, identity.mat[0]);
    setRenderListMode(0);        /* P2_DISPLAY_LIST_COPIES */
    float colorScale[4];
    colorScale[3] = 1.0f;
    colorScale[0] = P2_NEUTRAL_COLOUR_SCALE;
    colorScale[1] = P2_NEUTRAL_COLOUR_SCALE;
    colorScale[2] = P2_NEUTRAL_COLOUR_SCALE;
    setColorScalerValue(colorScale);
    setColorScalerState(1);
    setColorClampState(1);
    setMultiPassCount(0);
    p2DisableCapability(P2_CAP_MULTIPASS);
    setAlphaBlendingControl(0);
    setAlphaBlendingCorrection(0);
    setTextureMatrixProjectiveState(0, 0);
    /* the GS's 4 x 4 matrix, four bits an element: what is added to a pixel by its place, -4 to 3 in three bits */
    setDitherMatrix(0x71603524 | (0x40712635LL << 32));
    setClippingType(IG_GFX_CLIPPING_TYPE_FULL_PSX2);
    setClearType(IG_GFX_CLEARRENDERDESTINATION_MULTIPLE_PSX2);
    endDraw();
}

void igPsx2VisualContext::setNormalizeNormalsState(bool bEnable) {
    int state = bEnable & 0xFF;
    if (_bNormalizeNormalsState == state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_NORMALIZE_NORMALS_STATE) += 1;
    }
    _bNormalizeNormalsState = bEnable;
    if (state == 1) {
        p2EnableCapability(P2_CAP_NORMALIZE_NORMALS);
        return;
    }
    p2DisableCapability(P2_CAP_NORMALIZE_NORMALS);
}

bool igPsx2VisualContext::getNormalizeNormalsState() const {
    return _bNormalizeNormalsState;
}

void igPsx2VisualContext::setVertexBlendingState(bool enable) {
    if (g_igPsx2DisableExt_vertexBlendingDisabled) {
        enable = false;
    }
    if (_bVertexBlendingEnabled == enable) {
        g_redundantVertexBlendingCount += 1;
    }
    _bVertexBlendingEnabled = enable;
}

bool igPsx2VisualContext::getVertexBlendingState() const {
    return _bVertexBlendingEnabled;
}

void igPsx2VisualContext::setBlendingState(bool enable) {
    if (g_igPsx2DisableExt_blendingDisabled) {
        enable = 0;
    }
    if (_bBlendingEnabled == (enable & 0xFF)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLENDING_ENABLE) += 1;
    }
    _bBlendingEnabled = enable;
    if (_bBlendingEnabled != 0) {
        p2EnableCapability(P2_CAP_ALPHA_BLEND);
        return;
    }
    p2DisableCapability(P2_CAP_ALPHA_BLEND);
}

bool igPsx2VisualContext::getBlendingState() const {
    return _bBlendingEnabled;
}

void igPsx2VisualContext::setBlendingSource(IG_GFX_BLENDING_FUNCTION srcMode) {
    if (_blendSrcMode[0] == srcMode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_0) += 1;
    }
    _blendSrcMode[0] = srcMode;
    applyBlendEquation(0);
}

void igPsx2VisualContext::setBlendingDestination(IG_GFX_BLENDING_FUNCTION destMode) {
    if (_blendDestMode[0] == destMode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_0) += 1;
    }
    _blendDestMode[0] = destMode;
    applyBlendEquation(0);
}

IG_GFX_BLENDING_FUNCTION igPsx2VisualContext::getBlendingSource() const {
    return _blendSrcMode[0];
}

IG_GFX_BLENDING_FUNCTION igPsx2VisualContext::getBlendingDestination() const {
    return _blendDestMode[0];
}

void igPsx2VisualContext::setBlendingSourceDestination(IG_GFX_BLENDING_FUNCTION srcMode, IG_GFX_BLENDING_FUNCTION destMode) {
    if (_blendSrcMode[0] == srcMode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_0) += 1;
    }
    if (_blendDestMode[0] == destMode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_0) += 1;
    }
    _blendSrcMode[0] = srcMode;
    _blendDestMode[0] = destMode;
    applyBlendEquation(0);
}

void igPsx2VisualContext::setBlendingStageFunc(IG_GFX_BLENDING_FUNCTION source, IG_GFX_BLENDING_FUNCTION destination, unsigned char blendConstant, int stage) {
    int index;
    if (stage < LAST_TEXTURE_STAGE) {
        index = stage;
    } else {
        index = LAST_TEXTURE_STAGE;
    }
    if (index < COUNTED_TEXTURE_STAGES) {
        if (_blendSrcMode[index] == source) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_0 + index) += 1;
        }
        if (_blendDestMode[index] == destination) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_0 + index) += 1;
        }
        if (_blendConst[index] == (blendConstant & 0xFF)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_0 + index) += 1;
        }
    }
    _blendSrcMode[index] = source;
    _blendDestMode[index] = destination;
    _blendConst[index] = blendConstant & 0xFF;
    p2SelectProgram(index);
    applyBlendEquation(index);
    p2SelectProgram(0);
}

/* Sets the GS blend equation of a stage from the stage's blend functions and constant. The GS blends as (a - b) * c + d, the
 * letters its manual has; `fix` is the constant that c can be. */
void igPsx2VisualContext::applyBlendEquation(int stage) {
    int a = BLEND_ZERO, b = BLEND_ZERO, c = BLEND_FIX, d = BLEND_CS, fix = NO_EQUATION;

    Psx2BlendEquation *table = g_blendEquationTables[_blendSrcMode[stage]];
    if (table != 0) {
        Psx2BlendEquation *equation = table + _blendDestMode[stage];
        fix = equation->fix;
        a = equation->a;
        b = equation->b;
        c = equation->c;
        d = equation->d;
        if (fix == FIX_IS_CONSTANT) {
            fix = _blendConst[stage];
        }
    }
    /* a pair of functions the GS has no equation for: the source alone */
    if (fix == NO_EQUATION) {
        a = BLEND_ZERO;
        d = BLEND_CS;
        b = BLEND_ZERO;
        c = BLEND_FIX;
        fix = BLEND_FIX_ONE;
    }
    p2SetBlendEquation(a, b, c, d, fix);
}

void igPsx2VisualContext::setAlphaTestState(bool enb)
{
    if (g_igPsx2DisableExt_alphaTestDisabled)
        enb = 0;
    if (_alphaEnable == enb)
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_ENABLE) += 1;
    _alphaEnable = enb;
    if (enb) {
        p2EnableCapability(P2_CAP_ALPHA_TEST);
        updateAlphaTest();
    } else {
        p2DisableCapability(P2_CAP_ALPHA_TEST);
    }
}

bool igPsx2VisualContext::getAlphaTestState() const {
    return _alphaEnable;
}

void igPsx2VisualContext::setAlphaFunc(IG_GFX_ALPHA_FUNCTION afunc) {
    if (_alphaFunc == afunc) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_FUNCTION) += 1;
    }
    _alphaFunc = afunc;
    updateAlphaTest();
}

IG_GFX_ALPHA_FUNCTION igPsx2VisualContext::getAlphaFunc() const {
    return _alphaFunc;
}

void igPsx2VisualContext::setAlphaRefValue(float val) {
    if (_alphaVal == val) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_VALUE) += 1;
    }
    _alphaVal = val;
    updateAlphaTest();
}

float igPsx2VisualContext::getAlphaRefValue() const {
    return _alphaVal;
}

/* Hands the alpha test to the renderer while it is on. The GS counts an alpha of 1 as 128. A pixel that fails is not drawn at all
 * (the last argument, TEST.AFAIL 0). */
void igPsx2VisualContext::updateAlphaTest() {
    if (_alphaEnable == 1) {
        int reference = (int)(P2_ALPHA_ONE * (float)_alphaVal);
        p2SetAlphaTest(g_p2AlphaTests[_alphaFunc], reference, 0);
    }
}

void igPsx2VisualContext::setMatrixOptimizationState(bool enable) {
    if (g_igPsx2DisableExt_matrixOptimizationDisabled) {
        enable = 0;
    }
    int state = enable & 0xFF;
    if (_matrixOptimizationEnable == state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MATRIX_OPTIMIZATION_ENABLE) += 1;
    }
    _matrixOptimizationEnable = enable;
    if (state == 1) {
        p2DisableCapability(P2_CAP_SEPARATE_PROGRAMS);
        return;
    }
    p2EnableCapability(P2_CAP_SEPARATE_PROGRAMS);
}

bool igPsx2VisualContext::getMatrixOptimizationState()
{
    return _matrixOptimizationEnable;
}

void igPsx2VisualContext::setViewportClippingState(bool enable) {
    if (g_igPsx2DisableExt_clippingDisabled) enable = 0;
    if (_clippingEnable == enable) g_redundantClippingCount += 1;
    _clippingEnable = enable;
    if (enable == 1) p2EnableCapability(P2_CAP_VIEWPORT_CLIPPING);
    else p2DisableCapability(P2_CAP_VIEWPORT_CLIPPING);
}

bool igPsx2VisualContext::getViewportClippingState() const {
    return _clippingEnable;
}

void igPsx2VisualContext::setClippingType(IG_GFX_CLIPPING_TYPE_PSX2 type) {
    if (type == IG_GFX_CLIPPING_TYPE_GUARDBAND_PSX2) {
        p2EnableCapability(P2_CAP_GUARD_BAND_CLIPPING);
        return;
    }
    p2DisableCapability(P2_CAP_GUARD_BAND_CLIPPING);
}

void igPsx2VisualContext::setColorMask(bool r, bool g, bool b, bool a) {
    _colorMaskR = r;
    _colorMaskG = g;
    _colorMaskB = b;
    _colorMaskA = a;
    p2SetColourMask(r, g, b, a);
}

void igPsx2VisualContext::getColorMask(bool &r, bool &g, bool &b, bool &a) const {
    r = _colorMaskR;
    g = _colorMaskG;
    b = _colorMaskB;
    a = _colorMaskA;
}

void igPsx2VisualContext::setShadingMode(IG_GFX_SHADING_MODE mode) {
    if (_shadingMode == mode) {
        g_redundantShadeModeCount += 1;
    }
    _shadingMode = mode;
    if (g_p2ShadingModes[mode] == 1) {
        p2DisableCapability(P2_CAP_SMOOTH_SHADING);
        return;
    }
    p2EnableCapability(P2_CAP_SMOOTH_SHADING);
}

IG_GFX_SHADING_MODE igPsx2VisualContext::getShadingMode() const {
    return _shadingMode;
}

void igPsx2VisualContext::setCullFaceState(bool enable) {
    if (g_igPsx2DisableExt_cullFaceDisabled) {
        enable = false;
    }
    if (_cullFaceEnable == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_CULL_FACE_ENABLE) += 1;
    }
    _cullFaceEnable = enable;
    if (enable) {
        p2EnableCapability(g_p2CullFaceCapabilities[_cullFaceMode]);
        return;
    }
    p2DisableCapability(g_p2CullFaceCapabilities[_cullFaceMode]);
}

bool igPsx2VisualContext::getCullFaceState() const {
    return _cullFaceEnable;
}

void igPsx2VisualContext::setCullFaceMode(IG_GFX_CULL_FACE_MODE m) {
    IG_GFX_CULL_FACE_MODE previousMode = _cullFaceMode;
    if (previousMode != m && _cullFaceEnable) {
        p2DisableCapability(g_p2CullFaceCapabilities[previousMode]);
        p2EnableCapability(g_p2CullFaceCapabilities[m]);
    }
    if (_cullFaceMode == m) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_CULL_FACE_MODE) += 1;
    }
    _cullFaceMode = m;
}

IG_GFX_CULL_FACE_MODE igPsx2VisualContext::getCullFaceMode() const {
    return _cullFaceMode;
}

void igPsx2VisualContext::setDepthTestState(bool enable) {
    if (g_igPsx2DisableExt_depthTestDisabled) {
        enable = false;
    }
    if (_depthTestEnable == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_ENABLE) += 1;
    }
    if (_depthTestEnable != enable) {
        _depthTestEnable = enable;
        if (enable) {
            p2EnableCapability(P2_CAP_DEPTH_TEST);
            updateDepthFunction();
            return;
        }
        p2DisableCapability(P2_CAP_DEPTH_TEST);
    }
}

bool igPsx2VisualContext::getDepthTestState() const {
    return _depthTestEnable;
}

/* Sets the depth test. The depth buffer is cleared to another value with some tests than with others, so the clear
 * depth is worked out again. */
void igPsx2VisualContext::setDepthTestFunction(IG_GFX_DEPTH_TEST_FUNCTION func) {
    if (_depthTestFunc == func) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_FUNCTION) += 1;
    }
    _depthTestFunc = func;
    updateDepthFunction();
    /* depths are turned round, unless the test is for greater ones (setClearDepth) */
    if (_depthTestFunc & DEPTH_TEST_FROM_GREATER) {
        _uiClearDepth = (unsigned)(GREATEST_CLEAR_DEPTH * _clearDepth);
    } else {
        _uiClearDepth = (unsigned)(GREATEST_CLEAR_DEPTH * (1.0f - _clearDepth));
    }
}

IG_GFX_DEPTH_TEST_FUNCTION igPsx2VisualContext::getDepthTestFunction() const {
    return _depthTestFunc;
}

void igPsx2VisualContext::setDepthWriteState(bool enable) {
    if (_bDepthWrite == (enable & 0xFF)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DEPTH_WRITE) += 1;
    }
    _bDepthWrite = enable;
    updateDepthFunction();
}

bool igPsx2VisualContext::getDepthWriteState() const {
    return _bDepthWrite;
}

void igPsx2VisualContext::updateDepthFunction() {
    if (_bDepthWrite == 1) {
        p2SetDepthFunction(g_p2DepthFunctions[_depthTestFunc], 0);
        return;
    }
    p2SetDepthFunction(g_p2DepthFunctions[_depthTestFunc], 1);
}

void igPsx2VisualContext::setStencilState(bool enable) {
    if (_stencilState == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_STENCIL_STATE) += 1;
    }
    _stencilState = enable;
    if (enable && (_stencilFunc != IG_GFX_STENCIL_FUNCTION_ALWAYS)) {
        p2EnableCapability(P2_CAP_DESTINATION_ALPHA_TEST);
    } else {
        p2DisableCapability(P2_CAP_DESTINATION_ALPHA_TEST);
    }
}

bool igPsx2VisualContext::getStencilState() const {
    return _stencilState != 0;
}

void igPsx2VisualContext::setStencilRefVal(unsigned int stenRef) {
    if (_stencilRefVal == stenRef) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_STENCIL_REFERENCE_VALUE) += 1;
    }
    _stencilRefVal = stenRef;
    p2SetDestinationAlphaMode(_stencilRefVal & 1);
}

unsigned igPsx2VisualContext::getStencilRefVal() const {
    return _stencilRefVal;
}

void igPsx2VisualContext::setStencilFunc(IG_GFX_STENCIL_FUNCTION stenFunc) {
    switch (stenFunc) {
    case IG_GFX_STENCIL_FUNCTION_NEVER:
    case IG_GFX_STENCIL_FUNCTION_LESS:
    case IG_GFX_STENCIL_FUNCTION_EQUAL:
    case IG_GFX_STENCIL_FUNCTION_LEQUAL:
    case IG_GFX_STENCIL_FUNCTION_GREATER:
    case IG_GFX_STENCIL_FUNCTION_NOTEQUAL:
    case IG_GFX_STENCIL_FUNCTION_GEQUAL:
        if (_stencilState && !p2IsCapabilityEnabled(P2_CAP_DESTINATION_ALPHA_TEST)) {
            p2EnableCapability(P2_CAP_DESTINATION_ALPHA_TEST);
        }
        break;
    case IG_GFX_STENCIL_FUNCTION_ALWAYS:
        p2DisableCapability(P2_CAP_DESTINATION_ALPHA_TEST);
        break;
    }
    if (_stencilFunc == stenFunc) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_STENCIL_FUNCTION) += 1;
    }
    _stencilFunc = stenFunc;
}

IG_GFX_STENCIL_FUNCTION igPsx2VisualContext::getStencilFunc() const {
    return _stencilFunc;
}

void igPsx2VisualContext::setStencilOps(IG_GFX_STENCIL_OPERATION sfail, IG_GFX_STENCIL_OPERATION zpass, IG_GFX_STENCIL_OPERATION zfail) {
}

void igPsx2VisualContext::getStencilOps(IG_GFX_STENCIL_OPERATION &sfail, IG_GFX_STENCIL_OPERATION &zpass, IG_GFX_STENCIL_OPERATION &zfail) const {

}

void igPsx2VisualContext::setStencilReadMask(unsigned int stenRef) {
}

unsigned igPsx2VisualContext::getStencilReadMask() const {
    return -1;
}

void igPsx2VisualContext::setStencilWriteMask(unsigned int stenRef) {
}

unsigned igPsx2VisualContext::getStencilWriteMask() const {
    return -1;
}

void igPsx2VisualContext::setRenderMode(IG_GFX_RENDER_MODE mode) {
    if (_renderMode == mode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_RENDER_MODE) += 1;
    }
    _renderMode = mode;
    if (mode == IG_GFX_RENDER_MODE_FILL) {
        p2SetPolygonMode(P2_POLYGON_FILL);
    } else if (mode == IG_GFX_RENDER_MODE_LINES) {
        p2SetPolygonMode(P2_POLYGON_LINES);
    } else if (mode == IG_GFX_RENDER_MODE_POINTS) {
        p2SetPolygonMode(P2_POLYGON_POINTS);
    }
}

IG_GFX_RENDER_MODE igPsx2VisualContext::getRenderMode() const {
    return _renderMode;
}

void igPsx2VisualContext::setRenderSides(int renderSides) {
    if (_renderSides == renderSides) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_RENDER_SIDES) += 1;
    }
    _renderSides = renderSides;
}

void igPsx2VisualContext::setFogState(bool enable) {
    if (g_igPsx2DisableExt_fogDisabled) {
        enable = false;
    }
    if (_fogEnable == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_ENABLE) += 1;
    }
    _fogEnable = enable;
    if (enable) {
        p2EnableCapability(P2_CAP_FOG);
        return;
    }
    p2DisableCapability(P2_CAP_FOG);
}

bool igPsx2VisualContext::getFogState() const {
    return _fogEnable;
}

void igPsx2VisualContext::setFogDensity(float density) {
    if (_fogDensity == density) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_DENSITY) += 1;
    }
    _fogDensity = density;
    IG_GFX_FOG_MODE mode = _fogMode;
    p2SetFog(g_p2FogModes[mode], mode, _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

float igPsx2VisualContext::getFogDensity() const {
    return _fogDensity;
}

void igPsx2VisualContext::setFogMode(IG_GFX_FOG_MODE mode) {
    if (_fogMode == mode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_MODE) += 1;
    }
    _fogMode = mode;
    p2SetFog(g_p2FogModes[_fogMode], _fogMode, _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

IG_GFX_FOG_MODE igPsx2VisualContext::getFogMode() const {
    return _fogMode;
}

void igPsx2VisualContext::setFogColor(const igVec4f &color) {
    if (_fogColor == color) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_COLOR) += 1;
    }
    _fogColor = color;
    p2SetFogColour(color[0], color[1], color[2]);
}

void igPsx2VisualContext::getFogColor(igVec4f &color) const {
    color.vec[0] = _fogColor[0];
    color.vec[1] = _fogColor[1];
    color.vec[2] = _fogColor[2];
    color.vec[3] = _fogColor[3];
}

void igPsx2VisualContext::setFogNear(float fogNear) {
    if (_fogNear == fogNear) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_NEAR) += 1;
    }
    _fogNear = fogNear;
    IG_GFX_FOG_MODE mode = _fogMode;
    p2SetFog(g_p2FogModes[mode], mode, _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

float igPsx2VisualContext::getFogNear() const {
    return _fogNear;
}

void igPsx2VisualContext::setFogFar(float fogFar) {
    if (_fogFar == fogFar) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_FAR) += 1;
    }
    _fogFar = fogFar;
    IG_GFX_FOG_MODE mode = _fogMode;
    p2SetFog(g_p2FogModes[mode], mode, _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

float igPsx2VisualContext::getFogFar() const {
    return _fogFar;
}

igResult igPsx2VisualContext::setVideoMode(igVideoFormat &pFormat) {
    if (_iContextOpen == 1) {
        return g_resultFailure;
    } else if (&pFormat == 0) {
        return g_resultFailure;
    } else {
        _videoMode._bFullScreen = pFormat._bFullScreen;
        _videoMode._bInterlaced = pFormat._bInterlaced;
        _videoMode._iFieldCount = pFormat._iFieldCount;
        _videoMode._iFieldSize = pFormat._iFieldSize;
        _videoMode._fRefreshRate = pFormat._fRefreshRate;
        _videoMode._iSwapInterval = pFormat._iSwapInterval;
        _videoMode._iVideoType = pFormat._iVideoType;
        return g_resultSuccess;
    }
}

void igPsx2VisualContext::getVideoMode(igVideoFormat &pMode) {
    igVideoFormat *videoMode = &_videoMode;
    pMode._bFullScreen = videoMode->_bFullScreen;
    pMode._bInterlaced = videoMode->_bInterlaced;
    pMode._iFieldCount = videoMode->_iFieldCount;
    pMode._iFieldSize = videoMode->_iFieldSize;
    pMode._fRefreshRate = videoMode->_fRefreshRate;
    pMode._iSwapInterval = videoMode->_iSwapInterval;
    pMode._iVideoType = videoMode->_iVideoType;
}

int igPsx2VisualContext::setColorScalerState(int state) {
    if (_colorScalerState == state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_COLOR_SCALER_STATE) += 1;
    }
    _colorScalerState = state;
    return p2SetColorScaler(g_p2ColorScalerStates[state], _colorScalerValue.vec) != 0;
}

void igPsx2VisualContext::setColorScalerValue(const float *value) {
    if (colorEqual(_colorScalerValue.vec, value)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_COLOR_SCALER_VALUE) += 1;
    }
    _colorScalerValue.vec[0] = value[0];
    _colorScalerValue.vec[1] = value[1];
    _colorScalerValue.vec[2] = value[2];
    _colorScalerValue.vec[3] = value[3];
    p2SetColorScaler(g_p2ColorScalerStates[_colorScalerState], _colorScalerValue.vec);
}

void igPsx2VisualContext::setColorClampState(bool state) {
    if (_colorClampState == state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_COLOR_CLAMP_STATE) += 1;
    }
    _colorClampState = state;
    if (state) {
        p2SetColourClamp(1);
        return;
    }
    p2SetColourClamp(0);
}

void igPsx2VisualContext::setAlphaBlendingControl(bool state) {
    if (_alphaBlendingControl == state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_BLENDING_CONTROL) += 1;
    }
    _alphaBlendingControl = state;
    p2SetPixelAlphaBlend(state);
}

void igPsx2VisualContext::setAlphaBlendingCorrection(bool state) {
    if (_alphaBlendingCorrection == state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_BLENDING_CORRECTION) += 1;
    }
    _alphaBlendingCorrection = state;
    p2SetFrameBufferAlpha(state);
}

void igPsx2VisualContext::setPixelPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE mode) {
    if (_pixelPipelineMode == mode) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_PIXEL_PIPELINE_MODE)++;
    }
    _pixelPipelineMode = mode;
    if (_bMultiPassNum > 1 && _pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
        if (p2IsCapabilityEnabled(P2_CAP_MULTIPASS) == 0) {
            p2EnableCapability(P2_CAP_MULTIPASS);
        }
    } else {
        if (p2IsCapabilityEnabled(P2_CAP_MULTIPASS) != 0) {
            p2DisableCapability(P2_CAP_MULTIPASS);
        }
    }
}

void igPsx2VisualContext::setDitherState(bool enable) {
    if (_ditherState == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DITHER_STATE) += 1;
    }
    _ditherState = enable;
    if (enable) {
        p2EnableCapability(P2_CAP_DITHER);
    } else {
        p2DisableCapability(P2_CAP_DITHER);
    }
}

void igPsx2VisualContext::setDitherMatrix(long long matrix) {
    if (_ditherMatrix == matrix) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DITHER_MATRIX) += 1;
    }
    _ditherMatrix = matrix;
    p2SetDitherMatrix(matrix);
}

void igPsx2VisualContext::setMultiPassCount(int passCount) {
    if (_bMultiPassNum == passCount) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_MULTI_PASS_COUNT) += 1;
    }
    _bMultiPassNum = passCount;
    p2SetPassCount(_bMultiPassNum);
    if (_bMultiPassNum > 1 && _pixelPipelineMode == IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE) {
        if (p2IsCapabilityEnabled(P2_CAP_MULTIPASS) == 0) {
            p2EnableCapability(P2_CAP_MULTIPASS);
        }
    } else if (p2IsCapabilityEnabled(P2_CAP_MULTIPASS) != 0) {
        p2DisableCapability(P2_CAP_MULTIPASS);
    }
}
}
}
