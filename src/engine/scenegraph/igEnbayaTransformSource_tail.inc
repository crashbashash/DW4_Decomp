namespace Gap {
namespace Sg {

bool igEnbayaTransformSource::getMatrix(igMatrix44f &matrix, long long time)
{
    _enbayaAnimationSource->getMatrix(matrix, time, _trackId);
    return true;
}

bool igEnbayaTransformSource::getMatrix(igMatrix44f &matrix, long long time, int *cachedLastTimeFrame, int flags)
{
    _enbayaAnimationSource->getMatrix(matrix, time, cachedLastTimeFrame, flags, _trackId);
    return true;
}

bool igEnbayaTransformSource::evaluateRotation(float *quaternion, long long time)
{
    return _enbayaAnimationSource->evaluateRotation(quaternion, time, _trackId);
}

bool igEnbayaTransformSource::evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags)
{
    return _enbayaAnimationSource->evaluateRotation(quaternion, time, cachedLastTimeFrame, flags, _trackId);
}

bool igEnbayaTransformSource::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time)
{
    return _enbayaAnimationSource->evaluateRotationAndTranslation(quaternion, translation, time, _trackId);
}

bool igEnbayaTransformSource::evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags)
{
    return _enbayaAnimationSource->evaluateRotationAndTranslation(quaternion, translation, time, cachedLastTimeFrame, flags, _trackId);
}

long long igEnbayaTransformSource::getFirstFrameTime()
{
    return 0;
}

long long igEnbayaTransformSource::getLastFrameTime()
{
    return _enbayaAnimationSource->getDurationNs();
}

void igEnvironmentMapShader2::userConstruct(int flag) {
    igNode_userConstruct((void * *)(void * *)this, flag);
}

igTextureStateAttr *igEnvironmentMapShader2::_texEnableStage0;
igBlendStateAttr *igEnvironmentMapShader2::_blendingEnable;
igBlendStateAttr *igEnvironmentMapShader2::_blendingDisable;

void igEnvironmentMapShader2::userDestruct()
{
    _attrPushLists->removeAll();
    _attrPopLists->removeAll();
    if (igMetaObject_CountInstances(getMeta(), 1) == 0) {
        destroyStaticAttrs();
    }
    igGroup::userDestruct();
}

void igEnvironmentMapShader2::initStaticAttrs(igCapabilityManager *capabilityManager)
{
    if (_texEnableStage0 == 0) {
        _texEnableStage0 = igTextureStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        _texEnableStage0->setState(true);
        _texEnableStage0->setUnitID(0);
    }
    if (_blendingEnable == 0) {
        _blendingEnable = igBlendStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        _blendingEnable->setState(true);
    }
    if (_blendingDisable == 0) {
        _blendingDisable = igBlendStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        _blendingDisable->setState(false);
    }
    if (_alphaTestDisable == 0) {
        _alphaTestDisable = igAlphaStateAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        _alphaTestDisable->setState(false);
    }
}

void igEnvironmentMapShader2::destroyStaticAttrs()
{
    if (_texEnableStage0 != 0) {
        _texEnableStage0->release();
        _texEnableStage0 = 0;
    }
    if (_blendingEnable != 0) {
        _blendingEnable->release();
        _blendingEnable = 0;
    }
    if (_blendingDisable != 0) {
        _blendingDisable->release();
        _blendingDisable = 0;
    }
    _alphaTestDisable = 0;
}

void igEnvironmentMapShader2::initAttrs(igCapabilityManager *capabilityManager)
{
    ::igRegistry *registry = g_objectSystem->configRegistry;
    bool discard = true;
    igGetRegistryValue_Bool(registry, 7, "envMapDiscardUnusedImages", (unsigned char *)&discard, true, true);
    _discardUnusedImages = discard;
    _envMapTextureBind = igSmartPointer<igTextureBindAttr>(igTextureBindAttr::_instantiateFromPool(getMemoryPool()));
    _envMapTextureBind->setTexture(_envMapTexture);
    _envMapTextureBind->setUnitID(0);
    _envMapCoordSource = igSmartPointer<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::_instantiateFromPool(getMemoryPool()));
    _envMapCoordSource->setMode(IG_GFX_TEXTURE_COORD_SOURCE_SPHERE_MAP);
    _envMapCoordSource->setUnitID(0);
    _envMapTextureFunc = igSmartPointer<igTextureFunctionAttr>(igTextureFunctionAttr::_instantiateFromPool(getMemoryPool()));
    _envMapTextureFunc->setMode(2);
    _envMapTextureFunc->setUnitID(0);
    if (_diffuseTextureBind != 0) {
        _diffuseTextureBind->setUnitID(0);
        _diffuseCoordSource = igSmartPointer<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::_instantiateFromPool(getMemoryPool()));
        _diffuseCoordSource->setMode(IG_GFX_TEXTURE_COORD_SOURCE_VERTEX);
        _diffuseCoordSource->setUnitID(0);
        _diffuseCoordSource->setTexCoordIndex(_diffuseTextureCoordIndex);
        _diffuseTextureFunc = igSmartPointer<igTextureFunctionAttr>(igTextureFunctionAttr::_instantiateFromPool(getMemoryPool()));
        _diffuseTextureFunc->setMode(1);
        _diffuseTextureFunc->setUnitID(0);
        if (_isTransparent) {
            _diffuseBlendState = _blendingEnable;
        } else {
            _diffuseBlendState = _blendingDisable;
        }
    }
    if (_glossMapTexture != 0) {
        _glossMapTextureBind = igSmartPointer<igTextureBindAttr>(igTextureBindAttr::_instantiateFromPool(getMemoryPool()));
        _glossMapTextureBind->setTexture(_glossMapTexture);
        _glossMapTextureBind->setUnitID(0);
        if (_diffuseCoordSource != 0 && _glossTextureCoordIndex == _diffuseTextureCoordIndex) {
            _glossMapCoordSource = _diffuseCoordSource;
        } else {
            _glossMapCoordSource = igSmartPointer<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::_instantiateFromPool(getMemoryPool()));
            _glossMapCoordSource->setMode(IG_GFX_TEXTURE_COORD_SOURCE_VERTEX);
            _glossMapCoordSource->setUnitID(0);
            _glossMapCoordSource->setTexCoordIndex(_glossTextureCoordIndex);
        }
        _glossMapTextureFunc = igSmartPointer<igTextureFunctionAttr>(igTextureFunctionAttr::_instantiateFromPool(getMemoryPool()));
        _glossMapTextureFunc->setMode(0);
        _glossMapTextureFunc->setUnitID(0);
    }
}

void igEnvironmentMapShader2::destroyAttrs() {
    _attrPushLists->removeAll();
    _attrPopLists->removeAll();
    _useRenderPackage = false;
    _envMapTextureBind = 0;
    _envMapCoordSource = 0;
    _envMapTextureFunc = 0;
    _diffuseCoordSource = 0;
    _diffuseTextureFunc = 0;
    _diffuseBlendState = 0;
    _glossMapTextureBind = 0;
    _glossMapCoordSource = 0;
    _glossMapTextureFunc = 0;
}

/* Draws the children once for each attribute list the configuration made. */
void igEnvironmentMapShader2::shade(igCommonTraversal *ct)
{
    igAttrStackManager *manager = ct->_attrStack;
    if (!_configured) {
        configure((igCapabilityManager *)ct->_capabilityManager.p);
    }
    update(ct);
    int count = _attrPushLists->_count;
    int i;
    if (count == 0) {
        igTraversal_TraverseChildren((::igTraversal *)ct, (::igNode *)this);
        return;
    }
    if (_useRenderPackage) {
        ct->_sorter->beginCompoundRenderPackage(_isTransparent);
    }
    for (i = 0; i < count; i++) {
        igAttrList *pushed = _attrPushLists->get(i);
        int attrCount = pushed->_count;
        int j;
        for (j = 0; j < attrCount; j++) {
            manager->fastPushOverride(pushed->get(j));
        }
        igTraversal_TraverseChildren((::igTraversal *)ct, (::igNode *)this);
        {
            igAttrList *popped = _attrPopLists->get(i);
            for (j = popped->_count - 1; j >= 0; j--) {
                manager->fastPopOverride(popped->get(j));
            }
        }
    }
    if (_useRenderPackage) {
        ct->_sorter->endCompoundRenderPackage();
    }
}

void igEnvironmentMapShader2::setEnvironmentMapTexture(igTextureCubeAttr *envMapTexture)
{
    _envMapTexture = envMapTexture;
    _envMapTexture->setApplyType(igTextureCubeAttr::NOT_SET);
    if (!_envMapTexture->doesSphereMapExist()) {
        igCreateSphereMap(_envMapTexture);
    }
    _configured = false;
}

void igEnvironmentMapShader2::setDiffuseTexture(igTextureBindAttr *tex) {
    _diffuseTextureBind = tex;
    _configured = false;
}

/* Setter for `_diffuseTextureCoordIndex` (diffuse texture-coordinate set index). It also clears
 * `_configured`, so the shader's render state is rebuilt on its next use (`_configured` is the
 * shader's built-once flag). */

void igEnvironmentMapShader2::setDiffuseTextureCoordIndex(int coordIndex) {
    _diffuseTextureCoordIndex = coordIndex;
    _configured = false;
}

void igEnvironmentMapShader2::setGlossMapTexture(igTextureAttr *glossMapTexture) {
    _glossMapTexture = glossMapTexture;
    _configured = false;
}

/* Setter for `_glossTextureCoordIndex` (gloss-map texture-coordinate set index). It also clears
 * `_configured`, so the shader's render state is rebuilt on its next use (`_configured` is the
 * shader's built-once flag). */

void igEnvironmentMapShader2::setGlossTextureCoordIndex(int coordIndex) {
    _glossTextureCoordIndex = coordIndex;
    _configured = false;
}

/* IgPsx2EnvironmentMapShader slot 42: store the reflection amount and clear _configured so the
 * shader is set up again before its next use. */

void igEnvironmentMapShader2::setReflectionAmount(float reflectionAmount) {
    _reflectionAmount = reflectionAmount;
    _configured = false;
}

/* Setter for `_isTransparent` (transparency flag). It also clears `_configured`, so the shader's
 * render state is rebuilt on its next use (`_configured` is the shader's built-once flag). */

void igEnvironmentMapShader2::setTransparencyState(bool isTransparent) {
    _isTransparent = isTransparent;
    _configured = false;
}

void igEnvironmentMapShader2::configure(igCapabilityManager *capabilityManager)
{
    destroyAttrs();
    initStaticAttrs(capabilityManager);
    initAttrs(capabilityManager);
    _configured = true;
    if (_envMapTexture != 0) {
        igAttrList *attrs = igAttrList::_instantiateFromPool(getMemoryPool());
        _attrPushLists->append(attrs);
        _attrPopLists->append(attrs);
        attrs->release();
        _envMapTexture->setApplyType(igTextureCubeAttr::SPHERE_MAP);
        if (!_envMapTexture->doesSphereMapExist()) {
            igCreateSphereMap(_envMapTexture);
            if (_discardUnusedImages) {
                _envMapTexture->releaseImage(igTextureCubeAttr::CUBE_MAP);
            }
        }
        attrs->append(_envMapCoordSource);
        attrs->append(_texEnableStage0);
        attrs->append(_envMapTextureBind);
        attrs->append(_envMapTextureFunc);
    }
}

void igEnvironmentMapShader2::setRenderPackageState(bool enable)
{
}
}
}

/* The pool for scratch buffers: the current pool when objects allocate from their owner's pool, else the
 * temporary pool. */
static inline igMemoryPoolView *temporaryPool(void) {
    if (g_useOwnerAllocator != 0) {
        return Memory_GetAllocatorBySelector(kIGMemoryPoolHandleCurrent);
    }
    return Memory_GetAllocatorBySelector(kIGMemoryPoolHandleTemporary);
}

/* Builds a sphere map from the six faces of a cube texture and makes it the texture's image. When the faces
 * have a palette, each is converted to RGBA 8888 first; if the first face cannot be converted, the faces are
 * used as they are. */
void igCreateSphereMap(Gap::Attrs::igTextureCubeAttr *texture) {
    igSmartPointer<Gap::Gfx::igImage> faces[6];
    int i;
    int bytesPerPixel;
    int size;
    Gap::Gfx::igImage *first;
    int width;
    int height;
    unsigned char *pixels;

    for (i = 0; i < 6; i++) {
        faces[i] = texture->getCubeImage((Gap::Attrs::igTextureCubeAttr::CubeFaceID)i);
        if (faces[i].p == 0) {
            return;
        }
    }
    if (faces[0].p->_pClut != 0) {
        for (i = 0; i < 6; i++) {
            igSmartPointer<Gap::Gfx::igImage> converted(Gap::Gfx::igImage::_instantiateFromPool(texture->getMemoryPool()));
            if (!converted->convert(IG_GFX_TEXTURE_FORMAT_RGBA_8888_32, faces[i].p)) {
                if (i > 0) {
                    return;
                }
                break;
            }
            faces[i] = converted;
        }
    }
    first = faces[0].p;
    width = first->_px;
    height = first->_py;
    bytesPerPixel = first->getTotalBitsPerPixel() / 8;
    size = bytesPerPixel * (width * height);
    pixels = (unsigned char *)temporaryPool()->Allocate(size);
    memset(pixels, 0, size);
    Gap::Sg::igEnvironmentMapShader2::GenerateSphereMapData(width, height, bytesPerPixel, faces[1].p, faces[0].p, faces[3].p, faces[2].p, faces[5].p, faces[4].p, pixels);
    igSmartPointer<Gap::Gfx::igImage> image(Gap::Gfx::igImage::_instantiateFromPool(texture->getMemoryPool()));
    image->setName("SphereImage");
    image->load(pixels, (IG_GFX_TEXTURE_FORMAT)faces[0].p->_pfmt, width, height);
    temporaryPool()->Free(pixels);
    texture->setImage(image.p, 0);
    texture->setSource((IG_GFX_TEXTURE_SOURCE)0);
}

namespace Gap {
namespace Sg {

/* Draws the sphere map of a cube: each pixel in the disc takes the texel its reflected direction meets, and a pixel
 * whose direction meets no face takes the average of its neighbours. */
void igEnvironmentMapShader2::GenerateSphereMapData(int sphereWidth, int sphereHeight, int numComponents, igImage *imagePosX, igImage *imageNegX, igImage *imagePosY, igImage *imageNegY, igImage *imagePosZ, igImage *imageNegZ, unsigned char *outputData)
{
    unsigned char *mask;
    int total;
    int y;
    int x;
    int row;
    int face;
    igVec3f n;
    igVec3f dir;
    int neighbour[4];
    float sum[4];
    total = numComponents * (sphereWidth * sphereHeight);
    mask = (unsigned char *)temporaryPool()->Allocate(sphereWidth * sphereHeight);
    memset(mask, 0, sphereWidth * sphereHeight);
    for (y = 0; y < sphereHeight; y++) {
        float fy = 2.0f * ((float)y / (float)(sphereHeight - 1) - 0.5f);
        float fy2 = fy * fy;
        row = y * sphereWidth;
        for (x = 0; x < sphereWidth; x++) {
            float fx = 2.0f * ((float)x / (float)(sphereWidth - 1) - 0.5f);
            float fx2 = fx * fx;
            if (fx2 + fy2 <= 1.0f) {
                int i;
                igImage *color;
                unsigned char *dst;
                n[0] = fx;
                n[1] = fy;
                n[2] = sqrtf(1.0f - fx2 - fy2);
                for (i = 0; i < 3; i++) {
                    dir[i] = 2.0f * (n[2] * n[i]);
                }
                dir[2] -= 1.0f;
                dst = outputData + numComponents * (x + row);
                face = GetFaceID(dir);
                color = 0;
                if (face == igTextureCubeAttr::FACE_POS_X) {
                    color = imagePosX;
                } else if (face == igTextureCubeAttr::FACE_NEG_X) {
                    color = imageNegX;
                } else if (face == igTextureCubeAttr::FACE_POS_Y) {
                    color = imagePosY;
                } else if (face == igTextureCubeAttr::FACE_NEG_Y) {
                    color = imageNegY;
                } else if (face == igTextureCubeAttr::FACE_POS_Z) {
                    color = imagePosZ;
                } else if (face == igTextureCubeAttr::FACE_NEG_Z) {
                    color = imageNegZ;
                }
                if (color == 0) {
                    mask[x + row] = 1;
                } else {
                    GetSpherePixel(dir, color, face, dst);
                }
            }
        }
    }
    for (y = 0; y < sphereHeight; y++) {
        for (x = 0; x < sphereWidth; x++) {
            int at = x + y * sphereWidth;
            int dstOffset = numComponents * at;
            if (mask[y * sphereWidth + x] == 1) {
                int count;
                int i;
                neighbour[0] = numComponents * (x + (y - 1) * sphereWidth);
                neighbour[1] = numComponents * (x + (y + 1) * sphereWidth);
                neighbour[2] = numComponents * (at - 1);
                neighbour[3] = numComponents * (at + 1);
                memset(sum, 0, 16);
                count = 0;
                for (i = 0; i < 4; i++) {
                    if (neighbour[i] >= 0 && neighbour[i] <= total - numComponents && mask[neighbour[i] % numComponents] == 0) {
                        int k;
                        count++;
                        for (k = 0; k < numComponents; k++) {
                            sum[k] += (float)(unsigned int)outputData[neighbour[i] + k];
                        }
                    }
                }
                if (count != 0) {
                    int k;
                    unsigned char *dst;
                    for (i = 0; i < 4; i++) {
                        sum[i] /= (float)count;
                    }
                    dst = outputData + dstOffset;
                    for (k = 0; k < numComponents; k++) {
                        dst[k] = (unsigned int)sum[k];
                    }
                }
            }
        }
    }
    temporaryPool()->Free(mask);
}

/* The cube face the direction points at, or -1 when two components are the largest. */
int igEnvironmentMapShader2::GetFaceID(igVec3f &ray)
{
    igVec3f a;
    int face = -1;
    int i;
    a = ray;
    for (i = 0; i < 3; i++) {
        if (a[i] < 0.0f) {
            a[i] *= -1.0f;
        }
    }
    if (a[0] > a[1] && a[0] > a[2]) {
        if (ray[0] < 0.0f) {
            face = igTextureCubeAttr::FACE_NEG_X;
        } else if (ray[0] > 0.0f) {
            face = igTextureCubeAttr::FACE_POS_X;
        }
    } else if (a[1] > a[0] && a[1] > a[2]) {
        if (ray[1] < 0.0f) {
            face = igTextureCubeAttr::FACE_NEG_Y;
        } else if (ray[1] > 0.0f) {
            face = igTextureCubeAttr::FACE_POS_Y;
        }
    } else if (a[2] > a[0] && a[2] > a[1]) {
        if (ray[2] < 0.0f) {
            face = igTextureCubeAttr::FACE_NEG_Z;
        } else if (ray[2] > 0.0f) {
            face = igTextureCubeAttr::FACE_POS_Z;
        }
    }
    return face;
}

/* Texel of the cube-map face `faceIndex` that direction `ray` points at, copied to result (one byte per
 * channel). ray is projected onto the face in place. */
void igEnvironmentMapShader2::GetSpherePixel(igVec3f &ray, igImage *image, int &faceIndex, unsigned char *result)
{
    unsigned char *pixels;
    int x;
    int width;
    int bpp;
    int height;
    int y;
    pixels = (unsigned char *)image->_pImage;
    x = 0;
    width = image->_px;
    height = image->_py;
    bpp = image->_pz;
    y = 0;
    if (faceIndex == igTextureCubeAttr::FACE_NEG_X || faceIndex == igTextureCubeAttr::FACE_POS_X) {
        if (ray.vec[0] != 0.0f) {
            ray *= -1.0f / ray.vec[0];
        }
        ray.vec[1] *= -1.0f;
        ray.vec[1] += 1.0f;
        ray.vec[2] += 1.0f;
        ray *= 0.5f;
        if (faceIndex == igTextureCubeAttr::FACE_POS_X) {
            y = (int)((1.0f - ray.vec[1]) * (float)height);
        } else {
            y = (int)(ray.vec[1] * (float)height);
        }
        x = (int)(ray.vec[2] * (float)width);
    } else if (faceIndex == igTextureCubeAttr::FACE_NEG_Z || faceIndex == igTextureCubeAttr::FACE_POS_Z) {
        if (ray.vec[2] != 0.0f) {
            ray *= -1.0f / ray.vec[2];
        }
        ray.vec[1] *= -1.0f;
        ray.vec[1] += 1.0f;
        if (faceIndex == igTextureCubeAttr::FACE_POS_Z) {
            ray.vec[0] *= -1.0f;
        }
        ray.vec[0] += 1.0f;
        ray *= 0.5f;
        if (faceIndex == igTextureCubeAttr::FACE_NEG_Z) {
            x = (int)((1.0f - ray.vec[0]) * (float)width);
        } else {
            x = (int)(ray.vec[0] * (float)width);
        }
        if (faceIndex == igTextureCubeAttr::FACE_POS_Z) {
            y = (int)((1.0f - ray.vec[1]) * (float)height);
        } else {
            y = (int)(ray.vec[1] * (float)height);
        }
    } else if (faceIndex == igTextureCubeAttr::FACE_NEG_Y || faceIndex == igTextureCubeAttr::FACE_POS_Y) {
        if (ray.vec[1] != 0.0f) {
            ray *= -1.0f / ray.vec[1];
        }
        ray.vec[2] *= -1.0f;
        ray.vec[2] += 1.0f;
        ray.vec[0] += 1.0f;
        ray *= 0.5f;
        if (faceIndex == igTextureCubeAttr::FACE_POS_Y) {
            x = (int)((1.0f - ray.vec[0]) * (float)width);
        } else {
            x = (int)(ray.vec[0] * (float)width);
        }
        y = (int)(ray.vec[2] * (float)height);
    }
    unsigned char *src = pixels + bpp * (x + y * width);
    for (int i = 0; i < bpp; i++) {
        result[i] = src[i];
    }
}
}
}
