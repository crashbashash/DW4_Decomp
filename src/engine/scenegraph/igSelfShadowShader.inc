/* by _depthIndex, the format the shadow is copied back in */
const int g_shadowTexFormats[3] = {
    IG_GFX_TEXTURE_FORMAT_RGBA_8888_32, IG_GFX_TEXTURE_FORMAT_RGBA_8888_32, IG_GFX_TEXTURE_FORMAT_RGBA_8888_32
};
int g_maxLightStateCount = -1;

namespace Gap {
namespace Sg {

/* Two triangles over the whole viewport. */
static int buildViewportQuad(igGeometryAttr **out) {
    float positions[18];
    igSmartPointer<igGeometryAttr> quad = igGeometryAttr::_instantiateRefFromPool(Memory_GetCurrentAllocator());
    igVertexFormat format;
    format.setHasPositions(true);
    quad->configureVertexArray(format, 6, 0, 0);
    quad->configurePrimitive(IG_GFX_DRAW_TRIANGLES, 2, 0);
    positions[2] = 0.0f;
    positions[0] = -1.0f;
    int i = 0;
    positions[1] = -1.0f;
    positions[3] = 1.0f;
    positions[4] = -1.0f;
    positions[5] = 0.0f;
    positions[6] = -1.0f;
    positions[7] = 1.0f;
    positions[8] = 0.0f;
    positions[9] = 1.0f;
    positions[10] = 1.0f;
    positions[11] = 0.0f;
    positions[12] = -1.0f;
    positions[16] = -1.0f;
    positions[13] = 1.0f;
    positions[14] = 0.0f;
    positions[15] = 1.0f;
    positions[17] = 0.0f;
    do {
        quad->_vertexArray->setPosition(i, *(const igVec3f *)&positions[i * 3]);
        i += 1;
    } while (i < 6);
    *out = quad;
    igObject::ref(*out);
    return 0;
}

igTraversalFunctionList *igSelfShadowShader::_casterFunctions;
igTraversalFunctionList *igSelfShadowShader::_receiverFunctions;
igRenderDestinationAttr *igSelfShadowShader::_frameBufferRD;
igLightingStateAttr *igSelfShadowShader::_lightingDisable;
igClearAttr *igSelfShadowShader::_depthClear;
igTextureStateAttr *igSelfShadowShader::_pTexStage0On;
igTextureStateAttr *igSelfShadowShader::_pTexStage0Off;
igTextureStateAttr *igSelfShadowShader::_pTexStage1On;
igTextureStateAttr *igSelfShadowShader::_pTexStage2On;
igTextureStateAttr *igSelfShadowShader::_pTexStage3On;
igTextureStateAttr *igSelfShadowShader::_pTexStage4On;
igTextureFunctionAttr *igSelfShadowShader::_textureFunction0;
igClearAttr *igSelfShadowShader::_pOneClear;
igTextureCoordSourceAttr *igSelfShadowShader::_texgenCameraXYZ0;
igTextureMatrixStateAttr *igSelfShadowShader::_texGenMatrixEnable0;
igTextureMatrixStateAttr *igSelfShadowShader::_texGenMatrixEnable1;
igTextureMatrixStateAttr *igSelfShadowShader::_texGenMatrixEnable2;
igTextureMatrixStateAttr *igSelfShadowShader::_textureMatrixEnable0;
igTextureMatrixStateAttr *igSelfShadowShader::_textureMatrixEnable1;
igTextureMatrixStateAttr *igSelfShadowShader::_textureMatrixEnable2;
igColorMaskAttr *igSelfShadowShader::_colorMaskNone;
igColorMaskAttr *igSelfShadowShader::_colorMaskAlpha;
igColorMaskAttr *igSelfShadowShader::_colorMaskRGB;
igFogStateAttr *igSelfShadowShader::_fogDisable;
igGeometry *igSelfShadowShader::_quadGeom;
igProjectionMatrixAttr *igSelfShadowShader::_quadProjAttr;
igModelViewMatrixAttr *igSelfShadowShader::_quadMVMAttr;
igDepthStateAttr *igSelfShadowShader::_pDepthOff;
igDepthWriteStateAttr *igSelfShadowShader::_pDepthWriteOff;
igColorAttr *igSelfShadowShader::_opaqueBlack;
igCullFaceAttr *igSelfShadowShader::_cullFrontFaces;
igStencilFunctionAttr *igSelfShadowShader::_stencilFunction;
igStencilStateAttr *igSelfShadowShader::_stencilOn;
igBlendStateAttr *igSelfShadowShader::_pBlendOn;
igBlendFunctionAttr *igSelfShadowShader::_pBlendFunc;

void igSelfShadowShader::initStaticAttrs()
{
    igGeometryAttr *quad;
    igVec3f eye;
    igVec3f origin;
    igVec3f up;
    igVec4f white;
    igVec4f black;
    _frameBufferRD->setCreateMode(igRenderDestinationAttr::RENDERDESTINATION_CREATE_MODE_USE_DEFAULT);
    _frameBufferRD->setState(true);
    _frameBufferRD->setHandle(-1);
    _frameBufferRD->setType(IG_GFX_RENDERDESTINATION_DOUBLE_BUFFERED_VISUAL);
    _pTexStage0On->setUnitID(0);
    _pTexStage0On->setState(true);
    _pTexStage1On->setUnitID(1);
    _pTexStage1On->setState(true);
    _pTexStage2On->setUnitID(2);
    _pTexStage2On->setState(true);
    _pTexStage3On->setUnitID(3);
    _pTexStage3On->setState(true);
    _pTexStage4On->setUnitID(4);
    _pTexStage4On->setState(true);
    _pTexStage0Off->setUnitID(0);
    _pTexStage0Off->setState(false);
    _lightingDisable->setState(false);
    _depthClear->setDepth(1.0f);
    _depthClear->setMode(IG_GFX_RENDER_BUFFER_BITS_DEPTH);
    white.set(1.0f, 1.0f, 1.0f, 1.0f);
    _pOneClear->setColor(white);
    _pOneClear->setMode(IG_GFX_RENDER_BUFFER_BITS_COLOR | IG_GFX_RENDER_BUFFER_BITS_DEPTH);
    _texgenCameraXYZ0->setMode(IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION_WITH_COLOR_PS2);
    _texgenCameraXYZ0->setUnitID(0);
    _texGenMatrixEnable0->setState(true);
    _texGenMatrixEnable0->setUnitID(0);
    _texGenMatrixEnable1->setState(true);
    _texGenMatrixEnable1->setUnitID(1);
    _texGenMatrixEnable2->setState(true);
    _texGenMatrixEnable2->setUnitID(2);
    _textureMatrixEnable0->setState(true);
    _textureMatrixEnable0->setUnitID(0);
    _textureMatrixEnable1->setState(true);
    _textureMatrixEnable1->setUnitID(1);
    _textureMatrixEnable2->setState(true);
    _textureMatrixEnable2->setUnitID(2);
    _colorMaskNone->setMask(false, false, false, false);
    _colorMaskAlpha->setMask(false, false, false, true);
    _colorMaskRGB->setMask(true, true, true, false);
    _fogDisable->setState(false);
    _pBlendOn->setState(true);
    _pBlendFunc->setSource(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
    _pBlendFunc->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
    _textureFunction0->setMode(igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_ADD);
    _textureFunction0->setUnitID(0);
    buildViewportQuad(&quad);
    _quadGeom->_attributes->removeAll();
    _quadGeom->_attributes->append(quad);
    _quadProjAttr->_m.makeOrthographicProjection(-1.0f, 1.0f, -1.0f, 1.0f, -5.0f, 5.0f);
    up.set(0.0f, 1.0f, 0.0f);
    origin.set(0.0f, 0.0f, 0.0f);
    eye.set(0.0f, 0.0f, 5.0f);
    _quadMVMAttr->_m.makeLookAt(eye, origin, up);
    igObject::release(quad);
    _pDepthWriteOff->setState(false);
    _pDepthOff->setState(false);
    black.set(0.0f, 0.0f, 0.0f, 1.0f);
    _opaqueBlack->set(black);
    _stencilOn->setState(true);
    _stencilFunction->setFunction(IG_GFX_STENCIL_FUNCTION_EQUAL);
    _stencilFunction->setRefVal(0);
    _cullFrontFaces->setMode(IG_GFX_CULL_FACE_MODE_FRONT);
    _cullFrontFaces->setState(true);
}

void igSelfShadowShader::initAttrs()
{
    bool missing = !(_depthIndex != 0);
    if (missing != false) {
        _depthIndex = 0;
    }
    _rampTexBind1->setUnitID(1);
    igSmartPointer<igTextureAttr> none(0);
    _rampTexBind1->setTexture(none);
    _pShadowTexBind0->setUnitID(0);
    _pShadowTexBind0->setTexture(_pShadowTex);
    _pShadowTexBind1->setUnitID(1);
    _pShadowTexBind1->setTexture(_pShadowTex);
    _pShadowTexBind2->setUnitID(2);
    _pShadowTexBind2->setTexture(_pShadowTex);
    _shadowCopyBack->setCopyType(igCopyRenderDestinationAttr::FROM_RENDERDESTINATION_DEPTH_TO_TEXTURE);
    _shadowCopyBack->setImage(_shadowCopyBackImage);
    _shadowCopyBack->setTexture(_pShadowTex);
    _shadowCopyBack->setSourceX(0);
    _shadowCopyBack->setSourceY(0);
    _shadowCopyBack->setDestinationX(0);
    _shadowCopyBack->setDestinationY(0);
    _shadowCopyBack->setRenderDestinationAttr(_frameBufferRD);
    _shadowCopyBack->_sizeW = _shadowTexW;
    _shadowCopyBack->_sizeH = _shadowTexH;
    _shadowCopyBackImage->setWidth(_shadowTexW);
    _shadowCopyBackImage->setHeight(_shadowTexH);
    _shadowCopyBackImage->setPixelFormat((IG_GFX_TEXTURE_FORMAT)g_shadowTexFormats[_depthIndex]);
    _pShadowTex->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    _pShadowTex->setMinificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    _pShadowTex->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    _pShadowTex->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    _pShadowTex->setImage(_shadowCopyBackImage, 0);
    _pShadowTex->setSource(IG_GFX_TEXTURE_SOURCE_BUFFER);
    if (igVisualContext::findFirst() != 0) {
        igTextureAttr *texture = _pShadowTex;
        texture->apply(igVisualContext::findFirst());
    }
    _pShadowTexRD->setState(true);
    _pShadowTexRD->setHandle(-1);
    _pShadowTexRD->setType(IG_GFX_RENDERDESTINATION_TEXTURE);
    _pShadowTexRD->setCreateMode(igRenderDestinationAttr::RENDERDESTINATION_CREATE_MODE_AUTONOMOUS);
    _pShadowTexRD->setTextureCreateMode(igRenderDestinationAttr::RENDERDESTINATION_TEXTURE_CREATE_MODE_AUTO_CREATE);
    _pShadowTexRD->setTexture(_pShadowTex);
    _pShadowTexRD->setSize(_shadowTexW, _shadowTexH);
    _pShadowTexRD->setStencilBitsPerPixel(0);
    _pShadowTexRD->setDepthBitsPerPixel(16);
    _pShadowTexRD->_iColorBitCount = 24;
    _pShadowTexRD->_iAlphaBitCount = 8;
    _pSetShadowTexRD->setRenderDestinationAttr(_pShadowTexRD);
    _shadowInnerViewport->setRegion(1, 1, _shadowTexW - 2, _shadowTexH - 2, 0.0f, 1.0f);
    _shadowViewport->setRegion(0, 0, _shadowTexW, _shadowTexH, 0.0f, 1.0f);
    _viewToProjectedLightTextureMatrix->setProjectiveState(true);
    _depthTextureMatrix->setProjectiveState(true);
    _viewToProjectedLightTextureMatrix->setUnitID(0);
    _depthTextureMatrix->setUnitID(0);
    setShadowColor(_shadowColor);
}

/* A depth as a colour runs from 0 to this, the GS's 1. */
static const float DEPTH_COLOR_ONE = 128.0f;

/* The light's matrices, the one from view space to the shadow map's texture coordinates, and the two that turn a depth
 * into a colour: the light's own when the map is drawn, 0 at the near plane and 1 at the far one, and the light's as seen
 * from the viewer, which runs the other way and has the bias added. */
void igSelfShadowShader::updateMatrices(const igMatrix44f &inverseViewMatrix)
{
    igMatrix44f lightView(0);
    igMatrix44f lightProj(0);
    igVec3f target;
    if (_light != 0) {
        _lightPosition = _light->_cachedPosition;
        _lightDirection = _light->_cachedDirection;
        _cutoffAngle = _light->_cutoff;
    }
    target[0] = _lightPosition[0] + _lightDirection[0];
    target[1] = _lightPosition[1] + _lightDirection[1];
    target[2] = _lightPosition[2] + _lightDirection[2];
    lightView.makeLookAt(_lightPosition, target, _upVector);
    if (_useOrthographic) {
        lightProj.makeOrthographicProjection(_left, _right, _bottom, _top, _zNear, _zFar);
    } else {
        const float fieldOfView = degToRad(2.0f * _cutoffAngle);
        lightProj.makePerspectiveProjectionRadians(fieldOfView, fieldOfView, 1.0f, _zNear, _zFar);
    }
    _lightMVMAttr->setMatrix(lightView);
    _lightProjAttr->setMatrix(lightProj);
    igMatrix44f *viewToLight = _viewToProjectedLightTextureMatrix->getMatrix();
    *viewToLight = inverseViewMatrix;
    viewToLight->multiply(*viewToLight, lightView);
    viewToLight->multiply(*viewToLight, lightProj);
    igMatrix44f toTexture;
    igVec3f scale(0.5f, -0.5f, 0.0f);
    toTexture.makeScale(scale);
    igVec3f offset(0.5f, 0.5f, 0.0f);
    toTexture.setTranslation(offset);
    viewToLight->multiply(*viewToLight, toTexture);
    igMatrix44f *lightDepth = _depthToAlphaMatrix->getMatrix();
    igMatrix44f *viewDepth = _depthToAlphaMatrixBiased->getMatrix();
    *viewDepth = inverseViewMatrix;
    viewDepth->multiply(*viewDepth, lightView);
    float range = _zFar - _zNear;
    igMatrix44f depthToColor(g_matrix44Zero);
    depthToColor.mat[2][3] = DEPTH_COLOR_ONE / range;
    depthToColor.mat[3][3] = DEPTH_COLOR_ONE + DEPTH_COLOR_ONE * (_zBias + _zNear) / range;
    viewDepth->multiply(*viewDepth, depthToColor);
    depthToColor.mat[2][3] = -DEPTH_COLOR_ONE / range;
    depthToColor.mat[3][3] = DEPTH_COLOR_ONE * -_zNear / range;
    *lightDepth = depthToColor;
}

void igSelfShadowShader::initTraversalFunctions()
{
    int count;
    int child;
    _casterFunctions->copy(igCommonTraversal::_getTraversalFunctions(), kDeepCopy);
    _receiverFunctions->copy(igCommonTraversal::_getTraversalFunctions(), kDeepCopy);
    enum { SKIPPED_CLASSES = 7 };
    igMetaObject *skipped[SKIPPED_CLASSES] = {
        igLightStateSet::getClassMeta(),
        igEnvironmentMapShader2::getClassMeta(),
        igMultiTextureShader::getClassMeta(),
        igCartoonShader::getClassMeta(),
        igBumpMapShader::getClassMeta(),
        igShader::getClassMeta(),
        igShader2::getClassMeta(),
    };
    for (int i = 0; i < SKIPPED_CLASSES; i++) {
        igMetaObject **meta = &skipped[i];
        count = (*meta)->getDerivedTypeCount();
        for (child = 0; child < count; child++) {
            igTraversal::_setFunction(_casterFunctions, (*meta)->getDerivedType(child), igTraverseGroup);
        }
    }
    struct TraversalEntry {
        igMetaObject *meta;
        igTraversalFunction *function;
    } functions[] = {
        { igMultiTextureShader::getClassMeta(), igTraverseGroup },
        { igCartoonShader::getClassMeta(), igTraverseGroup },
        { igBumpMapShader::getClassMeta(), igTraverseGroup },
        { igEnvironmentMapShader2::getClassMeta(), igSelfShadowTraverseEnvironmentMapShader2 },
    };
    for (int i = 0; i < 4; i++) {
        const TraversalEntry &entry = functions[i];
        const int n = entry.meta->getDerivedTypeCount();
        for (int j = 0; j < n; j++) {
            igTraversal::_setFunction(_receiverFunctions, entry.meta->getDerivedType(j), entry.function);
        }
    }
}

/* The colour's alpha is how dark the shadow is drawn over the scene. */
void igSelfShadowShader::setShadowColor(const igVec4f &color)
{
    igVec4f darkness;
    _shadowColor = color;
    darkness.set(0.0f, 0.0f, 0.0f, color[3]);
    _shadowColorAttr->set(darkness);
}

/* Draws the casters' depth into the shadow map, the scene, then into its alpha what lies behind the map's depth, and
 * last the shadow colour over that. */
void igSelfShadowShader::shade(igCommonTraversal *ct)
{
    if (!_inited) {
        initStaticAttrs();
        initAttrs();
        initTraversalFunctions();
        _inited = true;
    }
    updateMatrices(ct->_viewMatInv);
    igTraversalFunctionList *functions = igCommonTraversal::_getTraversalFunctions();
    igCommonTraversal::_setTraversalFunctions(_casterFunctions);
    if (_updateDepthMap) {
        igAttrStackManager *casterManager = ct->_attrStack;
        ct->_sorter->beginCompoundRenderPackage(false, true);
        casterManager->pushOverride(_pSetShadowTexRD);
        casterManager->pushOverride(_shadowViewport);
        ct->_sorter->flushAttr(_pOneClear, casterManager);
        casterManager->popOverride(_shadowViewport);
        casterManager->pushOverride(_cullFrontFaces);
        casterManager->pushOverride(_lightingDisable);
        casterManager->pushOverride(_pTexStage0Off);
        casterManager->pushOverride(_texgenCameraXYZ0);
        casterManager->pushOverride(_depthToAlphaMatrix);
        casterManager->pushOverride(_fogDisable);
        casterManager->pushAttr(_lightMVMAttr);
        casterManager->pushAttr(_lightProjAttr);
        casterManager->pushAttr(_shadowInnerViewport);
        const int casterCount = _shadowCasters->getCount();
        for (int caster = 0; caster < casterCount; caster++) {
            ct->dispatch(_shadowCasters->get(caster));
        }
        casterManager->popAttr(_shadowInnerViewport);
        casterManager->popAttr(_lightProjAttr);
        casterManager->popAttr(_lightMVMAttr);
        casterManager->popOverride(_fogDisable);
        casterManager->popOverride(_depthToAlphaMatrix);
        casterManager->popOverride(_texgenCameraXYZ0);
        casterManager->popOverride(_pTexStage0Off);
        casterManager->popOverride(_lightingDisable);
        casterManager->popOverride(_cullFrontFaces);
        casterManager->popOverride(_pSetShadowTexRD);
        ct->_sorter->endCompoundRenderPackage();
    }
    igCommonTraversal::_setTraversalFunctions(_receiverFunctions);
    igAttrStackManager *manager = ct->_attrStack;
    ct->_sorter->beginCompoundRenderPackage(false);
    int count = getChildCount();
    for (int i = 0; i < count; i++) {
        ct->dispatch(getChild(i));
    }
    manager->pushOverride(_fogDisable);
    manager->pushOverride(_pDepthWriteOff);
    manager->pushOverride(_lightingDisable);
    manager->pushOverride(_colorMaskAlpha);
    manager->pushOverride(_opaqueBlack);
    {
        igAttrStackManager *quadManager = ct->_attrStack;
        quadManager->pushOverride(_quadProjAttr);
        quadManager->pushOverride(_quadMVMAttr);
        quadManager->pushOverride(_pDepthOff);
        quadManager->pushOverride(_pTexStage0Off);
        ct->_sorter->addGeometry(_quadGeom, quadManager);
        quadManager->popOverride(_pTexStage0Off);
        quadManager->popOverride(_pDepthOff);
        quadManager->popOverride(_quadMVMAttr);
        quadManager->popOverride(_quadProjAttr);
    }
    manager->popOverride(_opaqueBlack);
    igTraversalFunctionList *receiverFunctions = igCommonTraversal::_getTraversalFunctions();
    igCommonTraversal::_setTraversalFunctions(_casterFunctions);
    manager->pushOverride(_pTexStage0On);
    manager->pushOverride(_textureFunction0);
    manager->pushOverride(_pShadowTexBind0);
    manager->pushOverride(_texgenCameraXYZ0);
    manager->pushOverride(_viewToProjectedLightTextureMatrix);
    manager->pushOverride(_textureMatrixEnable0);
    manager->pushOverride(_depthToAlphaMatrixBiased);
    int drawnCount = getChildCount();
    for (int drawn = 0; drawn < drawnCount; drawn++) {
        ct->dispatch(getChild(drawn));
    }
    manager->popOverride(_depthToAlphaMatrixBiased);
    manager->popOverride(_textureMatrixEnable0);
    manager->popOverride(_viewToProjectedLightTextureMatrix);
    manager->popOverride(_texgenCameraXYZ0);
    manager->popOverride(_pShadowTexBind0);
    manager->popOverride(_textureFunction0);
    manager->popOverride(_pTexStage0On);
    manager->popOverride(_colorMaskAlpha);
    manager->pushOverride(_colorMaskRGB);
    manager->pushOverride(_stencilOn);
    manager->pushOverride(_stencilFunction);
    manager->pushOverride(_shadowColorAttr);
    manager->pushOverride(_pBlendOn);
    manager->pushOverride(_pBlendFunc);
    {
        igAttrStackManager *quadManager = ct->_attrStack;
        quadManager->pushOverride(_quadProjAttr);
        quadManager->pushOverride(_quadMVMAttr);
        quadManager->pushOverride(_pDepthOff);
        quadManager->pushOverride(_pTexStage0Off);
        ct->_sorter->addGeometry(_quadGeom, quadManager);
        quadManager->popOverride(_pTexStage0Off);
        quadManager->popOverride(_pDepthOff);
        quadManager->popOverride(_quadMVMAttr);
        quadManager->popOverride(_quadProjAttr);
    }
    manager->popOverride(_pBlendFunc);
    manager->popOverride(_pBlendOn);
    manager->popOverride(_shadowColorAttr);
    manager->popOverride(_stencilFunction);
    manager->popOverride(_stencilOn);
    manager->popOverride(_colorMaskRGB);
    manager->popOverride(_lightingDisable);
    manager->popOverride(_fogDisable);
    manager->popOverride(_pDepthWriteOff);
    igCommonTraversal::_setTraversalFunctions(receiverFunctions);
    ct->_sorter->endCompoundRenderPackage();
    igCommonTraversal::_setTraversalFunctions(functions);
}
}
}

bool g_disableBumpDotProduct;

namespace Gap {
namespace Sg {

/* The registry's limit of lights, read once. */
int getMaxLightStateCount() {
    if (g_maxLightStateCount == -1) {
        igRegistry *registry = ArkCore->getRegistry();
        registry->getValue(igRegistry::SECTION_SG, "maxLightStateCount", g_maxLightStateCount, 0x100, true);
        registry->getValue(igRegistry::SECTION_SG, "disableBumpDotProduct", g_disableBumpDotProduct, false, true);
    }
    return g_maxLightStateCount;
}

/* The stacks the attribute stack manager keeps for a light class, or 0 for another one, which has one per unit. */
int getLightStackCount(igMetaObject *meta) {
    if (meta == igLightAttr::getClassMeta()) {
        return 1;
    }
    if (meta == igLightStateAttr::getClassMeta()) {
        return getMaxLightStateCount();
    }
    return 0;
}
}
}
