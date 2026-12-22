namespace Gap {
namespace Sg {

/* Name lookup: the info's own name resolves to its scene graph; any other name falls through to
 * igObject_GetFieldValueByName, which finds the reflected field of that name
 * (igMetaObject_FindFieldByName) and returns its value in this object. */
void *igSceneInfo::resolve(const char *key)
{
    if (strcmp(key, (const char *)_name.p) == 0) {
        return _sceneGraph;
    }
    return igObject_GetFieldValueByName((::igInfo *)this, key);
}
}
}

/* Appends the path of every camera under `node` to the scene's camera list. */
void igSceneInfo_AppendCameraPaths(Gap::Sg::igSceneInfo *info, Gap::Sg::igNode *node, Gap::Sg::igGraphPath *path) {
    unsigned int count;
    unsigned int i;
    if (node != 0) {
        if (node->isOfType(Gap::Sg::igGroup::getClassMeta())) {
            count = ((Gap::Sg::igGroup *)node)->getChildCount();
            for (i = 0; i < count; i++) {
                Gap::Sg::igNode *child = ((Gap::Sg::igGroup *)node)->getChild(i);
                path->pushNode(i);
                igSceneInfo_AppendCameraPaths(info, child, path);
                path->popNode();
            }
        }
        if (node->isOfType(Gap::Sg::igCamera::getClassMeta())) {
            igSmartPointer<Gap::Sg::igGraphPath> cameraPath(Gap::Sg::igGraphPath::_instantiateFromPool(info->getMemoryPool()));
            cameraPath->configure(path);
            info->_cameras->append(cameraPath);
        }
    }
}

igSmartPointer<igObject> *igSmartPointer_igGraphPath_Destruct(igSmartPointer<igObject> *self, short deleteFlag) {
    if (self) {
        igObject *object = self->p;
        igObject::release(object);
        if (deleteFlag > 0) operator delete(self);
    }
    return self;
}

namespace Gap {
namespace Sg {

void igSceneInfo::updateCameraList()
{
    _cameras = igGraphPathList::_instantiateFromPool(getMemoryPool());
    _cameras->release();
    igSmartPointer<igGraphPath> path(igGraphPath::_instantiateFromPool(getMemoryPool()));
    path->configure(_sceneGraph);
    igSceneInfo_AppendCameraPaths(this, _sceneGraph, path);
}

void igSceneInfo::updateAnimationTime()
{
    igSmartPointer<igDirectory> directory(igDirectory::_instantiateFromPool(getMemoryPool()));
    directory->addObject(_sceneGraph, 0, 0);
    updateAnimationTime(directory);
}

/* The span of time the directory's transform sources have keyframes in. */
void igSceneInfo::updateAnimationTime(igDirectory *dir)
{
    _animationBegin = 0;
    _animationEnd = 0;
    const unsigned int count = dir->_count;
    for (unsigned int i = 0; i < count; i++) {
        igDirEntry *entry = dir->get(i);
        if (entry->isOfType(igObjectDirEntry::getClassMeta())) {
            igObject *object = (igObject *)((igObjectDirEntry *)entry)->getRef();
            if (object->isOfType(igTransformSource::getClassMeta())) {
                const long long first = ((igTransformSource *)object)->getFirstFrameTime();
                long long last = ((igTransformSource *)object)->getLastFrameTime();
                if (object->isOfType(igTransformSequence1_5::getClassMeta())) {
                    const long long end = first + ((igTransformSequence1_5 *)object)->getDuration();
                    if (last < end) {
                        last = end;
                    }
                }
                if (first < _animationBegin) {
                    _animationBegin = first;
                }
                if (_animationEnd < last) {
                    _animationEnd = last;
                }
            }
        }
    }
}
}
}

/* Two triangles over the whole viewport. */
int igSelfShadowShader_BuildQuad(Gap::Attrs::igGeometryAttr **out) {
    float positions[18];
    igSmartPointer<Gap::Attrs::igGeometryAttr> quad((Gap::Attrs::igGeometryAttr *)igGeometryAttr_Create((int)Memory_GetCurrentAllocator()));
    igVertexFormat format;
    int i;
    format.setHasPositions(true);
    quad->configureVertexArray(format, 6, 0, 0);
    quad->configurePrimitive(IG_GFX_DRAW_TRIANGLES, 2, 0);
    positions[2] = 0.0f;
    positions[0] = -1.0f;
    i = 0;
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
    Gap::Core::igObject::ref(*out);
    return 0;
}

namespace Gap {
namespace Sg {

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
    _depthClear->setMode(2);
    white.set(1.0f, 1.0f, 1.0f, 1.0f);
    _pOneClear->setColor(white);
    _pOneClear->setMode(3);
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
    _textureFunction0->_mode = 2;
    _textureFunction0->setUnitID(0);
    igSelfShadowShader_BuildQuad(&quad);
    _quadGeom->_attributes->removeAll();
    _quadGeom->_attributes->append(quad);
    igMatrix44f_MakeOrthographic(_quadProjAttr->_m.m, -1.0f, 1.0f, -1.0f, 1.0f, -5.0f, 5.0f);
    up.set(0.0f, 1.0f, 0.0f);
    origin.set(0.0f, 0.0f, 0.0f);
    eye.set(0.0f, 0.0f, 5.0f);
    igMatrix44f_MakeLookAt(_quadMVMAttr->_m.m, eye.vec, origin.vec, up.vec);
    igObject::release(quad);
    _pDepthWriteOff->setState(false);
    _pDepthOff->setState(false);
    black.set(0.0f, 0.0f, 0.0f, 1.0f);
    _opaqueBlack->set(black);
    _stencilOn->setState(true);
    _stencilFunction->setFunc(IG_GFX_STENCIL_FUNCTION_EQUAL);
    _stencilFunction->setRefVal(0);
    _cullFrontFaces->setMode(IG_GFX_CULL_FACE_MODE_FRONT);
    _cullFrontFaces->setState(true);
}

void igSelfShadowShader::initAttrs()
{
    bool missing = !(_shadowTexFormat != 0);
    if (missing != false) {
        _shadowTexFormat = 0;
    }
    _noTexBind1->setUnitID(1);
    igSmartPointer<igTextureAttr> none(0, kRetainReference);
    _noTexBind1->setTexture(none);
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
    _shadowCopyBackImage->setPixelFormat((IG_GFX_TEXTURE_FORMAT)g_shadowTexFormats[_shadowTexFormat]);
    _pShadowTex->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    _pShadowTex->setMinificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    _pShadowTex->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    _pShadowTex->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    _pShadowTex->setImage(_shadowCopyBackImage, 0);
    _pShadowTex->setSource(IG_GFX_TEXTURE_SOURCE_BUFFER);
    if (igVisualContext_FindFirst() != 0) {
        igTextureAttr *texture = _pShadowTex;
        texture->apply((igVisualContext *)igVisualContext_FindFirst());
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
    _textureMatrix1->setProjectiveState(true);
    _viewToProjectedLightTextureMatrix->setUnitID(0);
    _textureMatrix1->setUnitID(0);
    setShadowColor(_shadowColor);
}

/* The light's matrices, the one from view space to the shadow map's texture coordinates, and the two that turn a depth
 * into a colour: the light's own when the map is drawn, and the light's as seen from the viewer, a bias behind it. */
void igSelfShadowShader::updateMatrices(const igMatrix44f &inverseViewMatrix)
{
    float lightView[16];
    float lightProj[16];
    float toTexture[16];
    float depthToColor[16];
    igVec3f target;
    igVec3f scale;
    igVec3f offset;
    float *viewToLight;
    float *lightDepth;
    float *viewDepth;
    float range;
    if (_light != 0) {
        _lightPos = _light->_cachedPosition;
        _lightDir = _light->_cachedDirection;
        _cutoff = _light->_cutoff;
    }
    target[0] = _lightPos[0] + _lightDir[0];
    target[1] = _lightPos[1] + _lightDir[1];
    target[2] = _lightPos[2] + _lightDir[2];
    igMatrix44f_MakeLookAt(lightView, _lightPos.vec, target.vec, _upVector.vec);
    if (_useOrthographic) {
        igMatrix44f_MakeOrthographic(lightProj, _left, _right, _bottom, _top, _zNear, _zFar);
    } else {
        const float fieldOfView = 0.0174532924f * (2.0f * _cutoff);
        igMatrix44f_MakePerspective(lightProj, fieldOfView, fieldOfView, 1.0f, _zNear, _zFar);
    }
    _lightMVMAttr->setMatrix((const igMatrix44f &)lightView);
    _lightProjAttr->setMatrix((const igMatrix44f &)lightProj);
    viewToLight = _viewToProjectedLightTextureMatrix->getMatrix()->m;
    igMatrix44f_Copy(viewToLight, inverseViewMatrix.m);
    igMatrix44f_Multiply(viewToLight, viewToLight, lightView);
    igMatrix44f_Multiply(viewToLight, viewToLight, lightProj);
    igMatrix44f_SetIdentity(toTexture);
    scale.set(0.5f, -0.5f, 0.0f);
    igMatrix44f_MakeScale(toTexture, scale.vec);
    offset.set(0.5f, 0.5f, 0.0f);
    igMatrix44f_SetTranslation(toTexture, offset.vec);
    igMatrix44f_Multiply(viewToLight, viewToLight, toTexture);
    lightDepth = _lightDepthTexGenMatrix->getMatrix()->m;
    viewDepth = _viewDepthTexGenMatrix->getMatrix()->m;
    igMatrix44f_Copy(viewDepth, inverseViewMatrix.m);
    igMatrix44f_Multiply(viewDepth, viewDepth, lightView);
    range = _zFar - _zNear;
    igMatrix44f_Copy(depthToColor, g_matrix44Zero.m);
    depthToColor[11] = 128.0f / range;
    depthToColor[15] = 128.0f + (128.0f * (_depthBias + _zNear)) / range;
    igMatrix44f_Multiply(viewDepth, viewDepth, depthToColor);
    depthToColor[11] = -128.0f / range;
    depthToColor[15] = (128.0f * -_zNear) / range;
    igMatrix44f_Copy(lightDepth, depthToColor);
}

void igSelfShadowShader::initTraversalFunctions()
{
    int i;
    int count;
    int child;
    _casterFunctions->copy(igCommonTraversal::_getTraversalFunctions(), 1);
    _receiverFunctions->copy(igCommonTraversal::_getTraversalFunctions(), 1);
    igMetaObject *skipped[7] = {
        igLightStateSet::getClassMeta(),
        igEnvironmentMapShader2::getClassMeta(),
        g_igMultiTextureShader_metaObject,
        g_igCartoonShader_metaObject,
        g_igBumpMapShader_metaObject,
        g_igShader_metaObject,
        g_igShader2_metaObject,
    };
    for (i = 0; i < 7; i++) {
        igMetaObject **meta = &skipped[i];
        count = igMetaObject_CountTree(*meta);
        for (child = 0; child < count; child++) {
            igTraversal::_setFunction(_casterFunctions, (igMetaObject *)igMetaObject_GetTreeNode(*meta, child), (igTraversalFunction *)igTraversal_TraverseChildren);
        }
    }
    struct TraversalEntry {
        igMetaObject *meta;
        igTraversalFunction *function;
    } functions[] = {
        { g_igMultiTextureShader_metaObject, (igTraversalFunction *)igTraversal_TraverseChildren },
        { g_igCartoonShader_metaObject, (igTraversalFunction *)igTraversal_TraverseChildren },
        { g_igBumpMapShader_metaObject, (igTraversalFunction *)igTraversal_TraverseChildren },
        { igEnvironmentMapShader2::getClassMeta(), (igTraversalFunction *)igSelfShadowShader_TraverseEnvironmentMapShader2 },
    };
    for (i = 0; i < 4; i++) {
        const TraversalEntry &entry = functions[i];
        const int n = igMetaObject_CountTree(entry.meta);
        for (int j = 0; j < n; j++) {
            igTraversal::_setFunction(_receiverFunctions, (igMetaObject *)igMetaObject_GetTreeNode(entry.meta, j), entry.function);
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
    /* matching construct: declaration-order search — the order of these locals */
    igTraversalFunctionList *receiverFunctions;
    int count;
    int drawnCount;
    int drawn;
    int i;
    igAttrStackManager *manager;
    if (!_inited) {
        initStaticAttrs();
        initAttrs();
        initTraversalFunctions();
        _inited = true;
    }
    updateMatrices(ct->_viewMatInv);
    igTraversalFunctionList *functions = igCommonTraversal::_getTraversalFunctions();
    igCommonTraversal::_setTraversalFunctions(_casterFunctions);
    if (_updateShadowMap) {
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
        casterManager->pushOverride(_lightDepthTexGenMatrix);
        casterManager->pushOverride(_fogDisable);
        casterManager->pushAttr(_lightMVMAttr);
        casterManager->pushAttr(_lightProjAttr);
        casterManager->pushAttr(_shadowInnerViewport);
        const int casterCount = _shadowCasters->_count;
        for (int caster = 0; caster < casterCount; caster++) {
            ct->dispatch(_shadowCasters->get(caster));
        }
        casterManager->popAttr(_shadowInnerViewport);
        casterManager->popAttr(_lightProjAttr);
        casterManager->popAttr(_lightMVMAttr);
        casterManager->popOverride(_fogDisable);
        casterManager->popOverride(_lightDepthTexGenMatrix);
        casterManager->popOverride(_texgenCameraXYZ0);
        casterManager->popOverride(_pTexStage0Off);
        casterManager->popOverride(_lightingDisable);
        casterManager->popOverride(_cullFrontFaces);
        casterManager->popOverride(_pSetShadowTexRD);
        ct->_sorter->endCompoundRenderPackage();
    }
    igCommonTraversal::_setTraversalFunctions(_receiverFunctions);
    manager = ct->_attrStack;
    ct->_sorter->beginCompoundRenderPackage(false);
    count = getChildCount();
    for (i = 0; i < count; i++) {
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
    receiverFunctions = igCommonTraversal::_getTraversalFunctions();
    igCommonTraversal::_setTraversalFunctions(_casterFunctions);
    manager->pushOverride(_pTexStage0On);
    manager->pushOverride(_textureFunction0);
    manager->pushOverride(_pShadowTexBind0);
    manager->pushOverride(_texgenCameraXYZ0);
    manager->pushOverride(_viewToProjectedLightTextureMatrix);
    manager->pushOverride(_textureMatrixEnable0);
    manager->pushOverride(_viewDepthTexGenMatrix);
    drawnCount = getChildCount();
    for (drawn = 0; drawn < drawnCount; drawn++) {
        ct->dispatch(getChild(drawn));
    }
    manager->popOverride(_viewDepthTexGenMatrix);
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

unsigned char g_disableBumpDotProduct;

int getSgMaxLightStateCount(void) {
    if (g_maxLightStateCount == -1) {
        Gap::Core::igRegistry *registry = (Gap::Core::igRegistry *)g_objectSystem->configRegistry;
        registry->getValue(7, "maxLightStateCount", g_maxLightStateCount, 0x100, true);
        registry->getValue(7, "disableBumpDotProduct", g_disableBumpDotProduct, false, true);
    }
    return g_maxLightStateCount;
}

/* The stacks the attribute stack manager keeps for a light class, or 0 for another one, which has one per unit. */
int igAttrStackManager_GetLightStackCount(igMetaObject *meta) {
    if (meta == Gap::Attrs::igLightAttr::getClassMeta()) {
        return 1;
    }
    if (meta == Gap::Attrs::igLightStateAttr::getClassMeta()) {
        return getSgMaxLightStateCount();
    }
    return 0;
}

namespace Gap {
namespace Sg {

igAttr *igShader::getAttr(int pass, int index)
{
    return _attrLists->get(pass)->get(index);
}

const igMatrix44f *igShader::getMatrix(int pass)
{
    return &_transformList->get(pass);
}

igModelViewMatrixAttr *igShader::getModelViewMatrix(int pass)
{
    return _mvmList->get(pass);
}

bool igShader::getPassState(int pass) const
{
    return _passMask->isOn(pass);
}
}
}

