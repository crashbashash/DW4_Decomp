namespace Gap {
namespace Sg {

igRenderDestinationAttr *igProjectiveShadowShader::_frameBufferRD;
igTextureStateAttr *igProjectiveShadowShader::_pTexStage0On;
igTextureStateAttr *igProjectiveShadowShader::_pTexStage1On;
igTextureStateAttr *igProjectiveShadowShader::_pTexStage0Off;
igBlendFunctionAttr *igProjectiveShadowShader::_pBlendFunc;
igBlendFunctionAttr *igProjectiveShadowShader::_pBlendAdd;
igBlendStateAttr *igProjectiveShadowShader::_pBlendOn;
igBlendStateAttr *igProjectiveShadowShader::_pBlendOff;
igLightingStateAttr *igProjectiveShadowShader::_lightingDisable;
igAlphaFunctionAttr *igProjectiveShadowShader::_pAlphaFuncGreater;
igAlphaStateAttr *igProjectiveShadowShader::_pAlphaOn;
igClearAttr *igProjectiveShadowShader::_pOneClear;
igClearAttr *igProjectiveShadowShader::_pZeroClear;
igClearAttr *igProjectiveShadowShader::_frameBufferClear;
igDepthStateAttr *igProjectiveShadowShader::_pDepthOff;
igTextureCoordSourceAttr *igProjectiveShadowShader::_texgenCameraXYZ0;
igTextureCoordSourceAttr *igProjectiveShadowShader::_texgenCameraXYZ1;
igTextureFunctionAttr *igProjectiveShadowShader::_textureFunctionModulate0;
igTextureFunctionAttr *igProjectiveShadowShader::_textureFunctionModulate1;
igTextureMatrixStateAttr *igProjectiveShadowShader::_textureMatrixEnable0;
igTextureMatrixStateAttr *igProjectiveShadowShader::_textureMatrixEnable1;
}
}

igMatrix44f g_projectiveShadowViewportMatrix;

namespace Gap {
namespace Sg {
igAlphaStateAttr *igProjectiveShadowShader::_pAlphaOff;
igTextureBindAttr *igProjectiveShadowShader::_whiteTexBind;

/* the eight sample places of the OpenGL Programming Guide's jitter table (jitter.h, j8), in parts of a pixel */
const float g_blurTapOffsets[8][2] = {
    { 0.5625f, 0.4375f }, { 0.0625f, 0.9375f }, { 0.3125f, 0.6875f }, { 0.6875f, 0.8125f },
    { 0.8125f, 0.1875f }, { 0.9375f, 0.5625f }, { 0.4375f, 0.0625f }, { 0.1875f, 0.3125f },
};

void igProjectiveShadowShader::createStatics()
{
    _whiteTexBind = igTextureBindAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pTexStage0On = igTextureStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pTexStage1On = igTextureStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pTexStage0Off = igTextureStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pBlendFunc = igBlendFunctionAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pBlendAdd = igBlendFunctionAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pBlendOn = igBlendStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pBlendOff = igBlendStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _lightingDisable = igLightingStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pOneClear = igClearAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pZeroClear = igClearAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _frameBufferClear = igClearAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pDepthOff = igDepthStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _texgenCameraXYZ0 = igTextureCoordSourceAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _texgenCameraXYZ1 = igTextureCoordSourceAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _textureFunctionModulate0 = igTextureFunctionAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _textureFunctionModulate1 = igTextureFunctionAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _textureMatrixEnable0 = igTextureMatrixStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _textureMatrixEnable1 = igTextureMatrixStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pAlphaFuncGreater = igAlphaFunctionAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pAlphaOn = igAlphaStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _pAlphaOff = igAlphaStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
    _frameBufferRD = igRenderDestinationAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
}

void igProjectiveShadowShader::userInstantiate(bool fromPersistentObject)
{
    igNode::userInstantiate(fromPersistentObject);
    if (getMeta()->getInstanceCount(true) == 0)
        createStatics();
}

void igProjectiveShadowShader::initStaticAttrs()
{
    _whiteTexBind->setUnitID(0);
    {
        igSmartPointer<igTextureAttr> texture = igTextureAttr::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
        _whiteTexBind->setTexture(texture);
        igSmartPointer<igImage> image = igImage::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
        texture->setImage(image, 0);
        image->setWidth(1);
        image->setHeight(1);
        image->setPixelFormat(IG_GFX_TEXTURE_FORMAT_RGB_888_24);
        image->allocateImageMemory();
        unsigned char *pixels = image->_pImage;
        pixels[0] = 255;
        pixels[1] = 255;
        pixels[2] = 255;
        texture->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
        texture->setMinificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
        texture->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
        texture->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    }
    _pTexStage0On->setUnitID(0);
    _pTexStage0On->setState(true);
    _pTexStage1On->setUnitID(1);
    _pTexStage1On->setState(true);
    _pTexStage0Off->setUnitID(0);
    _pTexStage0Off->setState(false);
    _lightingDisable->setState(false);
    _pDepthOff->setState(false);
    _pBlendFunc->setSource(IG_GFX_BLENDING_FUNCTION_ZERO);
    _pBlendFunc->setDestination(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
    _pBlendAdd->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
    _pBlendAdd->setDestination(IG_GFX_BLENDING_FUNCTION_ONE);
    _pBlendOn->setState(true);
    _pBlendOff->setState(false);
    igVec4f black;
    black.set(0.0f, 0.0f, 0.0f, 0.0f);
    _pOneClear->setMode(IG_GFX_RENDER_BUFFER_BITS_COLOR);
    _frameBufferClear->setMode(IG_GFX_RENDER_BUFFER_BITS_COLOR);
    igVec4f white;
    white.set(1.0f, 1.0f, 1.0f, 1.0f);
    _pOneClear->setColor(white);
    _pZeroClear->setColor(black);
    _pZeroClear->setMode(IG_GFX_RENDER_BUFFER_BITS_COLOR);
    _texgenCameraXYZ0->setMode(IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION);
    _texgenCameraXYZ0->setUnitID(0);
    _texgenCameraXYZ1->setMode(IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION);
    _texgenCameraXYZ1->setUnitID(1);
    _textureFunctionModulate0->setMode(igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA);
    _textureFunctionModulate0->setUnitID(0);
    _textureFunctionModulate1->setMode(igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA);
    _textureFunctionModulate1->setUnitID(1);
    _textureMatrixEnable0->setState(true);
    _textureMatrixEnable0->setUnitID(0);
    _textureMatrixEnable1->setState(true);
    _textureMatrixEnable1->setUnitID(1);
    _pAlphaFuncGreater->setAlphaFunc(IG_GFX_ALPHA_FUNCTION_GREATER);
    _pAlphaFuncGreater->setRefValue(0.01f);
    _pAlphaOn->setState(true);
    _pAlphaOff->setState(false);
}
}
}

enum { BLUR_RINGS = 4, QUAD_VERTICES = 6 };
/* How many texels an offset of 1 in the outermost ring is. */
#define BLUR_REACH 8.0f

/* One ring of blur taps: how opaque its quads are, how many it has and how far out they lie. */
struct BlurRing {
    float alpha;
    int samples;
    float radius;
};

/* A quad corner's texture coordinate and the direction the tap offset moves it in. */
struct BlurTexCoord {
    int u;
    int v;
    int insetU;
    int insetV;
};

namespace Gap {
namespace Sg {

/* Builds the shadow blur: one quad per tap, four rings of taps with their own alpha. Each quad's texture coordinates are pulled
 * in from all four edges by a jitter offset, so it shows the map a little enlarged, not shifted. Grows `border` to one texel
 * more than the largest offset, rounded up. */
static int buildBlurQuads(igGeometryAttr **out, int width, int height, int *border) {
    BlurRing rings[BLUR_RINGS];
    rings[0].alpha = 0.4f;
    rings[0].samples = 8;
    rings[0].radius = 1.0f;
    rings[1].alpha = 0.6f;
    rings[1].samples = 6;
    rings[1].radius = 0.8f;
    rings[2].alpha = 0.8f;
    rings[2].samples = 4;
    rings[2].radius = 0.5f;
    rings[3].alpha = 1.0f;
    rings[3].samples = 1;
    rings[3].radius = 0.0f;
    BlurTexCoord texCoords[QUAD_VERTICES] = { { 0, 0, 1, 1 }, { 1, 0, -1, 1 }, { 0, 1, 1, -1 }, { 1, 1, -1, -1 }, { 0, 1, 1, -1 }, { 1, 0, -1, 1 } };
    igVec3f positions[QUAD_VERTICES];
    positions[0].set(-1.0f, -1.0f, 0.0f);
    positions[1].set(1.0f, -1.0f, 0.0f);
    positions[2].set(-1.0f, 1.0f, 0.0f);
    positions[3].set(1.0f, 1.0f, 0.0f);
    positions[4].set(-1.0f, 1.0f, 0.0f);
    positions[5].set(1.0f, -1.0f, 0.0f);
    int total = 0;
    for (unsigned int i = 0; i < BLUR_RINGS; i++) {
        total += rings[i].samples;
    }
    igSmartPointer<igGeometryAttr> quads = igGeometryAttr::_instantiateRefFromPool(Memory_GetCurrentAllocator());
    igVertexFormat format;
    format.setHasPositions(true);
    format.setHasVertexColors(true);
    format.setTextureCoordCount(1);
    quads->configureVertexArray(format, total * QUAD_VERTICES, 0, 0);
    quads->configurePrimitive(IG_GFX_DRAW_TRIANGLES, total * 2, 0);
    for (unsigned int r = 0; r < BLUR_RINGS; r++) {
        int samples = rings[r].samples;
        igVec4f color;
        color.set(0.0f, 0.0f, 0.0f, rings[r].alpha);
        for (int s = 0; s < samples; s++) {
            float invWidth = 1.0f / (float)width;
            float invHeight = 1.0f / (float)height;
            /* A bug of the original: a ring starts at its own number of samples times r, not behind the rings
             * before it, so the first 12 quads are filled, some of them twice, and the other 7 stay as they are. */
            int base = (s + samples * r) * QUAD_VERTICES;
            float x = BLUR_REACH * g_blurTapOffsets[s][0] * rings[r].radius;
            float y = BLUR_REACH * g_blurTapOffsets[s][1] * rings[r].radius;
            if (x > (float)*border) {
                *border = (int)ceil(x) + 1;
            }
            if (y > (float)*border) {
                *border = (int)ceil(y) + 1;
            }
            x *= invWidth;
            y *= invHeight;
            for (int v = 0; v < QUAD_VERTICES; v++) {
                int index = base + v;
                quads->_vertexArray->setPosition(index, positions[v]);
                quads->_vertexArray->setColor(index, color);
                igVec2f uv;
                uv.vec[0] = (float)texCoords[v].u + x * (float)texCoords[v].insetU;
                uv.vec[1] = 1.0f - ((float)texCoords[v].v + y * (float)texCoords[v].insetV);
                quads->_vertexArray->setTextureCoord(0, index, uv);
            }
        }
    }
    *out = quads;
    igObject::ref(*out);
    return 0;
}

/* Sizes and connects the attributes of the shadow map and of its blurred copy: both are textures drawn into, and the
 * blur draws the quads of buildBlurQuads with a camera that looks at them straight on. A border as wide as the blur
 * reaches stays free around the map. */
void igProjectiveShadowShader::initAttrs()
{
    int border = 1;
    igGeometryAttr *quads;
    igVec3f eye;
    igVec3f origin;
    igVec3f up;
    buildBlurQuads(&quads, _shadowTexW, _shadowTexH, &border);
    _quadsGeom->_attributes->append(quads);
    _quadsGeom->setFlags(USE_RENDER_LIST, true);
    _pShadowTexRD->setSize(_shadowTexW, _shadowTexH);
    _pBlurTexRD->setSize(_shadowTexW, _shadowTexH);
    _shadowViewport->setRegion(0, 0, _shadowTexW, _shadowTexH, 0.0f, 1.0f);
    _shadowInnerViewport->setRegion(border, border, _shadowTexW - border * 2, _shadowTexH - border * 2, 0.0f, 1.0f);

    /* Texture coordinates of the whole map scaled and moved into the viewport inside the border. */
    float scaleX = (float)(_shadowTexW - border * 2) / (float)_shadowTexW;
    float scaleY = (float)(_shadowTexH - border * 2) / (float)_shadowTexH;
    float offsetX = (float)border / (float)_shadowTexW;
    float offsetY = (float)border / (float)_shadowTexH;
    igMatrix44f &matrix = g_projectiveShadowViewportMatrix;
    matrix.mat[3][0] = offsetX;
    matrix.mat[3][1] = offsetY;
    matrix.mat[0][0] = scaleX;
    matrix.mat[1][1] = scaleY;
    matrix.mat[0][1] = 0.0f;
    matrix.mat[0][2] = 0.0f;
    matrix.mat[0][3] = 0.0f;
    matrix.mat[1][0] = 0.0f;
    matrix.mat[1][2] = 0.0f;
    matrix.mat[1][3] = 0.0f;
    matrix.mat[2][0] = 0.0f;
    matrix.mat[2][1] = 0.0f;
    matrix.mat[2][2] = 1.0f;
    matrix.mat[2][3] = 0.0f;
    matrix.mat[3][2] = 0.0f;
    matrix.mat[3][3] = 1.0f;

    if (_blurState) {
        _pShadowTex->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
        _pShadowTex->setMinificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    }
    /* the quads fill -1 to 1 at z 0; the eye stands in front of them */
    _blurProjAttr->getMatrix()->makeOrthographicProjection(-1.0f, 1.0f, -1.0f, 1.0f, -8.0f, 8.0f);
    up.set(0.0f, 1.0f, 0.0f);
    origin.set(0.0f, 0.0f, 0.0f);
    eye.set(0.0f, 0.0f, 5.0f);
    _blurMVMAttr->getMatrix()->makeLookAt(eye, origin, up);
    _viewToProjectedLightTextureMatrix->setProjectiveState(true);

    _pShadowTex->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    _pShadowTex->setMinificationFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    _pShadowTex->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    _pShadowTex->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    _pShadowTexBind->setUnitID(0);
    _pShadowTexBind->setTexture(_pShadowTex);
    _pShadowTex->setSource(IG_GFX_TEXTURE_SOURCE_BUFFER);
    _pBlurTex->setSource(IG_GFX_TEXTURE_SOURCE_BUFFER);
    _pBlurTex->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    _pBlurTex->setMinificationFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    _pBlurTex->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    _pBlurTex->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    _pBlurTexBind->setUnitID(0);
    _pBlurTexBind->setTexture(_pBlurTex);

    /* the shadow map as something to draw into, colour only; then the blurred copy the same way */
    _pShadowTexRD->setState(true);
    _pShadowTexRD->setHandle(-1);
    _pShadowTexRD->setType(IG_GFX_RENDERDESTINATION_TEXTURE);
    _pShadowTexRD->setCreateMode(igRenderDestinationAttr::RENDERDESTINATION_CREATE_MODE_AUTONOMOUS);
    _pShadowTexRD->setTextureCreateMode(igRenderDestinationAttr::RENDERDESTINATION_TEXTURE_CREATE_MODE_AUTO_CREATE);
    _pShadowTexRD->setTexture(_pShadowTex);
    _unloadShadowTexRD->setTexture(_pShadowTex);
    _pSetShadowTexRD->setRenderDestinationAttr(_pShadowTexRD);
    _pShadowTexRD->setDepthBitsPerPixel(0);
    _pShadowTexRD->setStencilBitsPerPixel(0);

    _pBlurTexRD->setState(true);
    _pBlurTexRD->setHandle(-1);
    _pBlurTexRD->setType(IG_GFX_RENDERDESTINATION_TEXTURE);
    _pBlurTexRD->setCreateMode(igRenderDestinationAttr::RENDERDESTINATION_CREATE_MODE_AUTONOMOUS);
    _pBlurTexRD->setTextureCreateMode(igRenderDestinationAttr::RENDERDESTINATION_TEXTURE_CREATE_MODE_AUTO_CREATE);
    _pBlurTexRD->setTexture(_pBlurTex);
    _unloadBlurTexRD->setTexture(_pBlurTex);
    _pSetBlurTexRD->setRenderDestinationAttr(_pBlurTexRD);
    _pBlurTexRD->setDepthBitsPerPixel(0);
    _pBlurTexRD->setStencilBitsPerPixel(0);

    _pShadowTexBind1->setUnitID(1);
    igObject::release(quads);
}

template <class T> static inline void releaseStatic(T *&attr)
{
    if (attr != 0) {
        attr->release();
        attr = 0;
    }
}

void igProjectiveShadowShader::destructStatics()
{
    releaseStatic(_whiteTexBind);
    releaseStatic(_pTexStage0On);
    releaseStatic(_pTexStage1On);
    releaseStatic(_pTexStage0Off);
    releaseStatic(_pBlendFunc);
    releaseStatic(_pBlendAdd);
    releaseStatic(_pBlendOn);
    releaseStatic(_pBlendOff);
    releaseStatic(_lightingDisable);
    releaseStatic(_pOneClear);
    releaseStatic(_pZeroClear);
    releaseStatic(_pDepthOff);
    releaseStatic(_texgenCameraXYZ0);
    releaseStatic(_texgenCameraXYZ1);
    releaseStatic(_textureFunctionModulate0);
    releaseStatic(_textureFunctionModulate1);
    releaseStatic(_textureMatrixEnable0);
    releaseStatic(_textureMatrixEnable1);
    releaseStatic(_pAlphaFuncGreater);
    releaseStatic(_pAlphaOn);
    releaseStatic(_pAlphaOff);
    releaseStatic(_frameBufferRD);
    releaseStatic(_frameBufferClear);
}

void igProjectiveShadowShader::userRelease()
{
    if (getMeta()->getInstanceCount(true) == 0)
        destructStatics();
    igGroup::userRelease();
}

/* Draws the shadow casters, seen from the light, into the shadow map's alpha; returns the map's texture. */
igTextureBindAttr *igProjectiveShadowShader::updateShadowMapAlphaBlend(igCommonTraversal *ct)
{
    igAttrStackManager *manager = ct->_attrStack;
    ct->_sorter->beginCompoundRenderPackage(false);
    const float darkness = 1.0f - _shadowFactor; /* _shadowFactor is what the shadow leaves of the light */
    igVec4f color;
    color.set(0.0f, 0.0f, 0.0f, darkness);
    _shadowColor->set(color);
    manager->pushOverride(_lightingDisable);
    manager->pushOverride(_pDepthOff);
    manager->pushOverride(_pShadowTexRD);
    manager->pushOverride(_pSetShadowTexRD);
    manager->pushOverride(_shadowViewport);
    ct->_sorter->flushAttr(_pZeroClear, manager);
    manager->popOverride(_shadowViewport);
    manager->pushOverride(_pTexStage0Off);
    manager->pushAttr(_lightMVMAttr);
    manager->pushAttr(_lightProjAttr);
    if (_useShadowFactor) {
        manager->pushOverride(_shadowColor);
    }
    manager->pushOverride(_shadowInnerViewport);
    dispatchCasters(ct);
    manager->popOverride(_shadowInnerViewport);
    if (_useShadowFactor) {
        manager->popOverride(_shadowColor);
    }
    manager->popAttr(_lightProjAttr);
    manager->popAttr(_lightMVMAttr);
    manager->popOverride(_pTexStage0Off);
    manager->popOverride(_pSetShadowTexRD);
    manager->popOverride(_pShadowTexRD);
    manager->popOverride(_pDepthOff);
    manager->popOverride(_lightingDisable);
    ct->_sorter->endCompoundRenderPackage();
    return _pShadowTexBind;
}

/* Draws the shadow map, then the receivers, and the receivers again darkened by the map projected on them. */
void igProjectiveShadowShader::shadeAlphaBlend(igCommonTraversal *pCT)
{
    igAttrStackManager *manager = pCT->_attrStack;
    pCT->_sorter->beginCompoundRenderPackage(false);
    igTextureBindAttr *shadowBind = updateShadowMapAlphaBlend(pCT);
    manager->pushOverride(pCT->_matrixOptimization);
    if (_drawReceiver) {
        dispatchReceivers(pCT);
    }
    manager->pushOverride(_pTexStage0On);
    manager->pushOverride(shadowBind);
    manager->pushOverride(_texgenCameraXYZ0);
    manager->pushOverride(_textureFunctionModulate0);
    manager->pushOverride(_viewToProjectedLightTextureMatrix);
    manager->pushOverride(_textureMatrixEnable0);
    manager->pushOverride(_pBlendOn);
    manager->pushOverride(_pBlendFunc);
    manager->pushOverride(_pAlphaOff);
    dispatchReceivers(pCT);
    manager->popOverride(_pAlphaOff);
    manager->popOverride(_pBlendFunc);
    manager->popOverride(_pBlendOn);
    manager->popOverride(_textureMatrixEnable0);
    manager->popOverride(_viewToProjectedLightTextureMatrix);
    manager->popOverride(_textureFunctionModulate0);
    manager->popOverride(_texgenCameraXYZ0);
    manager->popOverride(shadowBind);
    manager->popOverride(_pTexStage0On);
    manager->popOverride(pCT->_matrixOptimization);
    releaseResource(pCT);
    pCT->_sorter->endCompoundRenderPackage();
}

void igProjectiveShadowShader::releaseResource(igCommonTraversal *ct)
{
    if (_releaseRenderDestinationAfterDraw) {
        ct->_sorter->flushAttr(_unloadShadowTexRD, ct->_attrStack);
        ct->_sorter->flushAttr(_unloadBlurTexRD, ct->_attrStack);
    }
}

void igProjectiveShadowShader::dispatchReceivers(igCommonTraversal *ct)
{
    const int count = getChildCount();
    for (int i = 0; i < count; i++) {
        ct->dispatch(getChild(i));
    }
}

void igProjectiveShadowShader::dispatchCasters(igCommonTraversal *ct)
{
    const int count = _shadowCasters->getCount();
    for (int i = 0; i < count; i++) {
        ct->dispatch(_shadowCasters->get(i));
    }
}

/* From view space through the light's view and projection to the shadow map's texture coordinates. */
void igProjectiveShadowShader::computeViewToProjectedLight(const igMatrix44f &inverseViewMatrix, const igMatrix44f &lightView, const igMatrix44f &lightProj, igMatrix44f &result)
{
    result = inverseViewMatrix;
    result.multiply(result, lightView);
    result.multiply(result, lightProj);
    igMatrix44f toTexture;
    igVec3f scale;
    igVec3f offset;
    scale.set(0.5f, -0.5f, 0.0f);
    toTexture.makeScale(scale);
    offset.set(0.5f, 0.5f, 1.0f);
    toTexture.setTranslation(offset);
    if (_useOrthographic) {
        toTexture.multiply(toTexture, g_projectiveShadowViewportMatrix);
    }
    result.multiply(result, toTexture);
}

void igProjectiveShadowShader::updateMatrices(const igMatrix44f &inverseViewMatrix)
{
    igVec3f target;
    igMatrix44f lightView(0);
    igMatrix44f lightProj(0);
    igMatrix44f viewToProjectedLight(0);
    target[0] = _lightPos[0] + _lightDir[0];
    target[1] = _lightPos[1] + _lightDir[1];
    target[2] = _lightPos[2] + _lightDir[2];
    lightView.makeLookAt(_lightPos, target, _upVector);
    if (_useOrthographic) {
        lightProj.makeOrthographicProjection(_left, _right, _bottom, _top, _zNear, _zFar);
    } else {
        const float fieldOfView = degToRad(2.0f * _cutoff);
        lightProj.makePerspectiveProjectionRadians(fieldOfView, fieldOfView, 1.0f, _zNear, _zFar);
    }
    _lightMVMAttr->setMatrix(lightView);
    _lightProjAttr->setMatrix(lightProj);
    computeViewToProjectedLight(inverseViewMatrix, lightView, lightProj, viewToProjectedLight);
    _viewToProjectedLightTextureMatrix->setMatrix(viewToProjectedLight);
}

void igProjectiveShadowShader::shade(igCommonTraversal *pCT)
{
    initializeInternalState();
    if (_light != 0) {
        _lightPos = _light->_cachedPosition;
        _lightDir = _light->_cachedDirection;
        _cutoff = _light->_cutoff;
    }
    updateMatrices(pCT->_viewMatInv);
    shadeAlphaBlend(pCT);
}

void igProjectiveShadowShader::postFileRead()
{
    igGroup::postFileRead();
    if (_shadowReceivers != 0) {
        int count = _shadowReceivers->getCount();
        for (int i = 0; i < count; i++)
            appendChild(_shadowReceivers->get(i));
        _shadowReceivers = 0;
    }
}

void igProjectiveShadowShader::reset()
{
    _pShadowTexRD->reset();
    _pBlurTexRD->reset();
}
}
}
