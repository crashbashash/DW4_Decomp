namespace Gap {
namespace Sg {

void igEnvironmentMapShader2::userInstantiate(bool fromPersistentObject) {
    igNode::userInstantiate(fromPersistentObject);
}

igTextureStateAttr *igEnvironmentMapShader2::_texEnableStage0;
igBlendStateAttr *igEnvironmentMapShader2::_blendingEnable;
igBlendStateAttr *igEnvironmentMapShader2::_blendingDisable;

void igEnvironmentMapShader2::userRelease()
{
    _attrPushLists->removeAll();
    _attrPopLists->removeAll();
    if (getMeta()->getInstanceCount(true) == 0) {
        destroyStaticAttrs();
    }
    igGroup::userRelease();
}

void igEnvironmentMapShader2::initStaticAttrs(igCapabilityManager *capabilityManager)
{
    if (_texEnableStage0 == 0) {
        _texEnableStage0 = igTextureStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
        _texEnableStage0->setState(true);
        _texEnableStage0->setUnitID(0);
    }
    if (_blendingEnable == 0) {
        _blendingEnable = igBlendStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
        _blendingEnable->setState(true);
    }
    if (_blendingDisable == 0) {
        _blendingDisable = igBlendStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
        _blendingDisable->setState(false);
    }
    if (_alphaTestDisable == 0) {
        _alphaTestDisable = igAlphaStateAttr::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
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
    igRegistry *registry = ArkCore->getRegistry();
    bool discard = true;
    igGetRegistryValue(registry, 7, "envMapDiscardUnusedImages", discard, true, true);
    _discardUnusedImages = discard;
    _envMapTextureBind = igSmartPointer<igTextureBindAttr>(igTextureBindAttr::_instantiateRefFromPool(getMemoryPool()));
    _envMapTextureBind->setTexture(_envMapTexture);
    _envMapTextureBind->setUnitID(0);
    _envMapCoordSource = igSmartPointer<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::_instantiateRefFromPool(getMemoryPool()));
    _envMapCoordSource->setMode(IG_GFX_TEXTURE_COORD_SOURCE_SPHERE_MAP);
    _envMapCoordSource->setUnitID(0);
    _envMapTextureFunc = igSmartPointer<igTextureFunctionAttr>(igTextureFunctionAttr::_instantiateRefFromPool(getMemoryPool()));
    _envMapTextureFunc->setMode(igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_ADD);
    _envMapTextureFunc->setUnitID(0);
    if (_diffuseTextureBind != 0) {
        _diffuseTextureBind->setUnitID(0);
        _diffuseCoordSource = igSmartPointer<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::_instantiateRefFromPool(getMemoryPool()));
        _diffuseCoordSource->setMode(IG_GFX_TEXTURE_COORD_SOURCE_VERTEX);
        _diffuseCoordSource->setUnitID(0);
        _diffuseCoordSource->setCoordIndex(_diffuseTextureCoordIndex);
        _diffuseTextureFunc = igSmartPointer<igTextureFunctionAttr>(igTextureFunctionAttr::_instantiateRefFromPool(getMemoryPool()));
        _diffuseTextureFunc->setMode(igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_MODULATE_ALPHA);
        _diffuseTextureFunc->setUnitID(0);
        if (_isTransparent) {
            _diffuseBlendState = _blendingEnable;
        } else {
            _diffuseBlendState = _blendingDisable;
        }
    }
    if (_glossMapTexture != 0) {
        _glossMapTextureBind = igSmartPointer<igTextureBindAttr>(igTextureBindAttr::_instantiateRefFromPool(getMemoryPool()));
        _glossMapTextureBind->setTexture(_glossMapTexture);
        _glossMapTextureBind->setUnitID(0);
        if (_diffuseCoordSource != 0 && _glossTextureCoordIndex == _diffuseTextureCoordIndex) {
            _glossMapCoordSource = _diffuseCoordSource;
        } else {
            _glossMapCoordSource = igSmartPointer<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::_instantiateRefFromPool(getMemoryPool()));
            _glossMapCoordSource->setMode(IG_GFX_TEXTURE_COORD_SOURCE_VERTEX);
            _glossMapCoordSource->setUnitID(0);
            _glossMapCoordSource->setCoordIndex(_glossTextureCoordIndex);
        }
        _glossMapTextureFunc = igSmartPointer<igTextureFunctionAttr>(igTextureFunctionAttr::_instantiateRefFromPool(getMemoryPool()));
        _glossMapTextureFunc->setMode(igPsx2MultiTextureExt::IG_MULTITEXTURE_FUNCTION_REPLACE);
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
        configure(ct->_capabilityManager);
    }
    update(ct);
    int count = _attrPushLists->getCount();
    if (count == 0) {
        igTraverseGroup(ct, this);
        return;
    }
    if (_useRenderPackage) {
        ct->_sorter->beginCompoundRenderPackage(_isTransparent);
    }
    for (int i = 0; i < count; i++) {
        igAttrList *pushed = _attrPushLists->get(i);
        int attrCount = pushed->getCount();
        int j;
        for (j = 0; j < attrCount; j++) {
            manager->fastPushOverride(pushed->get(j));
        }
        igTraverseGroup(ct, this);
        {
            igAttrList *popped = _attrPopLists->get(i);
            for (j = popped->getCount() - 1; j >= 0; j--) {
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
static inline igMemoryPool *temporaryPool(void) {
    if (g_useOwnerAllocator != 0) {
        return igGetMemoryPool(kIGMemoryPoolHandleCurrent);
    }
    return igGetMemoryPool(kIGMemoryPoolHandleTemporary);
}

namespace Gap {
namespace Sg {

/* Builds a sphere map from the six faces of a cube texture and makes it the texture's image. When the faces
 * have a palette, each is converted to RGBA 8888 first; if the first face cannot be converted, the faces are
 * used as they are. */
void igCreateSphereMap(igTextureCubeAttr *texture) {
    igSmartPointer<igImage> faces[6];
    int i;
    int bytesPerPixel;
    int size;

    for (i = 0; i < 6; i++) {
        faces[i] = texture->getCubeImage((igTextureCubeAttr::CubeFaceID)i);
        if (faces[i].p == 0) {
            return;
        }
    }
    if (faces[0].p->_pClut != 0) {
        for (i = 0; i < 6; i++) {
            igSmartPointer<igImage> converted = igImage::_instantiateRefFromPool(texture->getMemoryPool());
            if (!converted->convert(IG_GFX_TEXTURE_FORMAT_RGBA_8888_32, faces[i].p)) {
                if (i > 0) {
                    return;
                }
                break;
            }
            faces[i] = converted;
        }
    }
    igImage *first = faces[0].p;
    int width = first->_px;
    int height = first->_py;
    bytesPerPixel = first->getTotalBitsPerPixel() / 8;
    size = bytesPerPixel * (width * height);
    unsigned char *pixels = (unsigned char *)temporaryPool()->malloc(size);
    memset(pixels, 0, size);
    igEnvironmentMapShader2::GenerateSphereMapData(width, height, bytesPerPixel, faces[1].p, faces[0].p, faces[3].p, faces[2].p, faces[5].p, faces[4].p, pixels);
    igSmartPointer<igImage> image = igImage::_instantiateRefFromPool(texture->getMemoryPool());
    image->setName("SphereImage");
    image->load(pixels, (IG_GFX_TEXTURE_FORMAT)faces[0].p->_pfmt, width, height);
    temporaryPool()->free(pixels);
    texture->setImage(image, 0);
    texture->setSource((IG_GFX_TEXTURE_SOURCE)0);
}

/* Draws the sphere map of a cube: each pixel in the disc takes the texel its reflected direction meets, and a pixel
 * whose direction meets no face takes the average of its neighbours. */
void igEnvironmentMapShader2::GenerateSphereMapData(int sphereWidth, int sphereHeight, int numComponents, igImage *imagePosX, igImage *imageNegX, igImage *imagePosY, igImage *imageNegY, igImage *imagePosZ, igImage *imageNegZ, unsigned char *outputData)
{
    unsigned char *mask;
    int y;
    int x;
    int neighbour[4];
    float sum[4];
    int total = numComponents * (sphereWidth * sphereHeight);
    mask = (unsigned char *)temporaryPool()->malloc(sphereWidth * sphereHeight);
    memset(mask, 0, sphereWidth * sphereHeight);
    for (y = 0; y < sphereHeight; y++) {
        float fy = 2.0f * ((float)y / (float)(sphereHeight - 1) - 0.5f);
        float fy2 = fy * fy;
        int row = y * sphereWidth;
        for (x = 0; x < sphereWidth; x++) {
            float fx = 2.0f * ((float)x / (float)(sphereWidth - 1) - 0.5f);
            float fx2 = fx * fx;
            if (fx2 + fy2 <= 1.0f) {
                igVec3f n;
                n[0] = fx;
                n[1] = fy;
                n[2] = sqrtf(1.0f - fx2 - fy2);
                igVec3f dir;
                for (int i = 0; i < 3; i++) {
                    dir[i] = 2.0f * (n[2] * n[i]);
                }
                dir[2] -= 1.0f;
                unsigned char *dst = outputData + numComponents * (x + row);
                int face = GetFaceID(dir);
                igImage *color = 0;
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
                        count++;
                        for (int k = 0; k < numComponents; k++) {
                            sum[k] += (float)(unsigned int)outputData[neighbour[i] + k];
                        }
                    }
                }
                if (count != 0) {
                    int k;
                    for (i = 0; i < 4; i++) {
                        sum[i] /= (float)count;
                    }
                    unsigned char *dst = outputData + dstOffset;
                    for (k = 0; k < numComponents; k++) {
                        dst[k] = (unsigned int)sum[k];
                    }
                }
            }
        }
    }
    temporaryPool()->free(mask);
}

/* The cube face the direction points at, or -1 when two components are the largest. */
int igEnvironmentMapShader2::GetFaceID(igVec3f &ray)
{
    int face = -1;
    igVec3f a = ray;
    for (int i = 0; i < 3; i++) {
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
    int bpp;
    unsigned char *pixels = image->_pImage;
    int x = 0;
    int width = image->_px;
    int height = image->_py;
    bpp = image->_pz;
    int y = 0;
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
