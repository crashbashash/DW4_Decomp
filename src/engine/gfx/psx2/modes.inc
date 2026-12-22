namespace Gap {
namespace Gfx {

void igPsx2VisualContext::initializeState() {
    setStackSize(IG_GFX_MATRIX_STACK_PROJECTION, 4);
    setStackSize(IG_GFX_MATRIX_STACK_MODELVIEW, 4);
    setStackSize(IG_GFX_MATRIX_STACK_TEXTURE_0, 4);
    setViewport(0, 0, _iDisplayWidth, _iDisplayHeight, 0.0f, 1.0f);
    resetToDefault(-1);
    setMatrixOptimizationState(1);
}

void igPsx2VisualContext::resetToDefault(int which) {
    igDecalExt *decalExt;
    igVisualContext::resetToDefault(which);
    if (which & 4) {
        setTextureFuncAndColorComponent(getTextureStageFunc(0), 1);
    }
    if (which & 0x40) {
        decalExt = (igDecalExt *)getExt("igDecalExt");
        if (decalExt != 0) {
            decalExt->setDecalOffset(0);
        }
    }
    if (which & 2) {
        setMaterialSlot(0);
    }
    if (which & 0x20) {
        setRenderSides(2);
    }
    igMatrix44f identity;
    identity.makeIdentity();
    setMatrixPsx2(14, identity.m);
    setRenderListMode(0);
    float colorScale[4];
    colorScale[3] = 1.0f;
    colorScale[0] = 0.501960754f;
    colorScale[1] = 0.501960754f;
    colorScale[2] = 0.501960754f;
    setColorScalerValue(colorScale);
    setColorScalerState(1);
    setColorClampState(1);
    setMultiPassCount(0);
    p2DisableCapability(P2_CAP_MULTIPASS);
    setAlphaBlendingControl(0);
    setAlphaBlendingCorrection(0);
    setTextureMatrixProjectiveState(0, 0);
    setDitherMatrix(0x71603524 | (0x40712635LL << 32));
    setClippingType(IG_GFX_CLIPPING_TYPE_FULL_PSX2);
    setClearType(IG_GFX_CLEARRENDERDESTINATION_MULTIPLE_PSX2);
    endDraw();
}

void igPsx2VisualContext::setNormalizeNormalsState(bool bEnable) {
    int state;

    state = bEnable & 0xFF;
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
    if (g_igPsx2DisableExt_vertexBlendingDisabled != 0) {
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
    if (g_igPsx2DisableExt_blendingDisabled != 0) {
        enable = 0;
    }
    if (_bBlendingEnabled == (enable & 0xFF)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLENDING_ENABLE) += 1;
    }
    _bBlendingEnabled = enable;
    if (_bBlendingEnabled != 0) {
        p2EnableCapability(2);
        return;
    }
    p2DisableCapability(2);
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
    int n;
    int j;
    if (stage < 15) {
        n = stage;
    } else {
        n = 15;
    }
    if (n < 8) {
        if (_blendSrcMode[n] == source) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_SOURCE_MODE_0 + n) += 1;
        }
        if (_blendDestMode[n] == destination) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_DESTINATION_MODE_0 + n) += 1;
        }
        if (_blendConst[n] == (blendConstant & 0xFF)) {
            redundantCount(IG_GFX_STATISTIC_REDUNDANT_BLEND_CONSTANT_0 + n) += 1;
        }
    }
    _blendSrcMode[n] = source;
    _blendDestMode[n] = destination;
    _blendConst[n] = blendConstant & 0xFF;
    if (n > 1) {
        j = n - 1;
    } else {
        j = 0;
    }
    p2CurrentProgram = n;
    p2CurrentGsRegisters = p2GsRegisterSets + j;
    applyBlendEquation(n);
    p2CurrentProgram = 0;
    p2CurrentGsRegisters = p2GsRegisterSets;
}

/* Sets the GS blend equation of a stage from the stage's blend functions and constant. */
void igPsx2VisualContext::applyBlendEquation(int stage) {
    Psx2BlendEquation *table;
    int a = 2, b = 2, c = 2, d = 0, fix = -1;
    Psx2BlendEquation *equation;

    table = g_blendEquationTables[_blendSrcMode[stage]];
    if (table != 0) {
        equation = table + _blendDestMode[stage];
        fix = equation->fix;
        a = equation->a;
        b = equation->b;
        c = equation->c;
        d = equation->d;
        if (fix == -2) {
            fix = _blendConst[stage];
        }
    }
    if (fix == -1) {
        a = 2;
        d = 0;
        b = 2;
        c = 2;
        fix = 0x80;
    }
    p2SetBlendEquation(a, b, c, d, fix);
}

void igPsx2VisualContext::setAlphaTestState(bool enb)
{
    if (g_igPsx2DisableExt_alphaTestDisabled != 0)
        enb = 0;
    if (_alphaEnable == enb)
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_ENABLE) += 1;
    _alphaEnable = enb;
    if (enb) {
        p2EnableCapability(3);
        updateAlphaTest();
    } else {
        p2DisableCapability(3);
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

void igPsx2VisualContext::updateAlphaTest() {
    if (_alphaEnable == 1) {
        int reference = (int)(128.0f * (float)_alphaVal);
        p2SetAlphaTest(g_p2AlphaTests[_alphaFunc], reference, 0);
    }
}

void igPsx2VisualContext::setMatrixOptimizationState(bool enable) {
    int state;
    if (g_igPsx2DisableExt_matrixOptimizationDisabled != 0) {
        enable = 0;
    }
    state = enable & 0xFF;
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
    if (g_igPsx2DisableExt_clippingDisabled != 0) enable = 0;
    if (_clippingEnable == enable) g_redundantClippingCount += 1;
    _clippingEnable = enable;
    if (enable == 1) p2EnableCapability(P2_CAP_VIEWPORT_CLIPPING);
    else p2DisableCapability(P2_CAP_VIEWPORT_CLIPPING);
}

bool igPsx2VisualContext::getViewportClippingState() const {
    return _clippingEnable;
}

void igPsx2VisualContext::setClippingType(int type) {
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
        p2DisableCapability(0x11);
        return;
    }
    p2EnableCapability(0x11);
}

IG_GFX_SHADING_MODE igPsx2VisualContext::getShadingMode() const {
    return _shadingMode;
}

void igPsx2VisualContext::setCullFaceState(bool enable) {

    if (g_igPsx2DisableExt_cullFaceDisabled != 0) {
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
    int previousMode;

    previousMode = _cullFaceMode;
    if ((previousMode != m) && (_cullFaceEnable != 0)) {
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
    if (g_igPsx2DisableExt_depthTestDisabled != 0) {
        enable = false;
    }
    if (_depthTestEnable == enable) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_ENABLE) += 1;
    }
    if (_depthTestEnable != enable) {
        _depthTestEnable = enable;
        if (enable) {
            p2EnableCapability(0);
            updateDepthFunction();
            return;
        }
        p2DisableCapability(0);
    }
}

bool igPsx2VisualContext::getDepthTestState() const {
    return _depthTestEnable;
}

void igPsx2VisualContext::setDepthTestFunction(int func) {
    if (_depthTestFunc == func) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_DEPTH_TEST_FUNCTION) += 1;
    }
    _depthTestFunc = func;
    updateDepthFunction();
    if (_depthTestFunc & 4) {
        _uiClearDepth = (unsigned)(2147483648.0f * _clearDepth);
    } else {
        _uiClearDepth = (unsigned)(2147483648.0f * (1.0f - _clearDepth));
    }
}

int igPsx2VisualContext::getDepthTestFunction() const {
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
    if (enable && (_stencilFunc != 7)) {
        p2EnableCapability(4);
    } else {
        p2DisableCapability(4);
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
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        if ((_stencilState != 0) && (p2IsCapabilityEnabled(4) == 0)) {
            p2EnableCapability(4);
        }
        break;
    case 7:
        p2DisableCapability(4);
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
    if (mode == 0) {
        p2SetPolygonMode(2);
    } else if (mode == 1) {
        p2SetPolygonMode(1);
    } else if (mode == 2) {
        p2SetPolygonMode(0);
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
    if (g_igPsx2DisableExt_fogDisabled != 0) {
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
    int mode;
    if (_fogDensity == density) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_DENSITY) += 1;
    }
    _fogDensity = density;
    mode = _fogMode;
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
    p2SetFogColour((color)[0], (color)[1], (color)[2]);
}

void igPsx2VisualContext::getFogColor(igVec4f &color) const {
    color.vec[0] = (float) _fogColor[0];
    color.vec[1] = (float) _fogColor[1];
    color.vec[2] = (float) _fogColor[2];
    color.vec[3] = (float) _fogColor[3];
}

void igPsx2VisualContext::setFogNear(float fogNear) {
    int mode;

    if (_fogNear == fogNear) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_NEAR) += 1;
    }
    _fogNear = fogNear;
    mode = _fogMode;
    p2SetFog(g_p2FogModes[mode], mode, _fogNear, _fogFar, _fogDensity, 1.0f, 0.0f, 0.0f);
}

float igPsx2VisualContext::getFogNear() const {
    return _fogNear;
}

void igPsx2VisualContext::setFogFar(float fogFar) {
    int mode;

    if (_fogFar == fogFar) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_FOG_FAR) += 1;
    }
    _fogFar = fogFar;
    mode = _fogMode;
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

void igPsx2VisualContext::setColorClampState(int state) {
    if (_colorClampState == (state & 0xFF)) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_COLOR_CLAMP_STATE) += 1;
    }
    _colorClampState = state;
    if (state != 0) {
        p2SetColourClamp(1);
        return;
    }
    p2SetColourClamp(0);
}

void igPsx2VisualContext::setAlphaBlendingControl(int state) {
    if (_alphaBlendingControl == (unsigned char)state) {
        redundantCount(IG_GFX_STATISTIC_REDUNDANT_ALPHA_BLENDING_CONTROL) += 1;
    }
    _alphaBlendingControl = state;
    p2SetPixelAlphaBlend(state);
}

void igPsx2VisualContext::setAlphaBlendingCorrection(int state) {
    if (_alphaBlendingCorrection == (unsigned char)state) {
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
        p2EnableCapability(0xB);
    } else {
        p2DisableCapability(0xB);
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
