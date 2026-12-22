namespace Gap {
namespace Sg {

long long igCommonTraversal::getTimeAsLong()
{
    if (_timeStack->isEmpty()) {
        if (!_timeBuffered) {
            if (_userTimeState) {
                _timeLongBuf = _timeLong;
            } else {
                _timeLongBuf = g_globalTimer->getTimeAsLong();
            }
            _timeBuffered = true;
        }
        return _timeLongBuf;
    }
    return _timeStack->getTop();
}

/* For each geometry, copies the bump texture coordinates into the reserved set and fills the vertex colours with
 * the ambient level, then for each enabled light (the light attrs, or the bare light positions when there are
 * none) shifts the reserved coordinates along the light's reflection in tangent space and adds the diffuse colour
 * scaled by the light's intensity. */
void igBumpMapShader::generateEmboss(igCommonTraversal *traversal) {
    int lightCount;
    int g;
    float *tangent;
    float *binormal;
    int count;
    int l;
    int i;
    igVertexArray *vertices;
    float shift;
    float intensity;
    float d;
    float r;
    float gr;
    float b;
    float a;
    float lx;
    float ly;
    float lz;
    int at;
    int type;
    int geometryCount;
    float *viewInverse;
    igGeometry *geometry;
    int attrCount;
    igVertexArrayLock shiftLock;
    igVertexArrayLock baseLock;
    igVertexArrayLock positionLock;
    igVertexArrayLock normalLock;
    igVertexArrayLock colorLock;
    igVertexArrayLock binormalLock;
    igVertexArrayLock tangentLock;
    float model[16];
    float normalMatrix[16];
    float ambient[4];
    float sourceMatrix[16];
    igVertexArrayLock_Init(&shiftLock);
    igVertexArrayLock_Init(&baseLock);
    igVertexArrayLock_Init(&positionLock);
    igVertexArrayLock_Init(&normalLock);
    igVertexArrayLock_Init(&colorLock);
    igVertexArrayLock_Init(&binormalLock);
    igVertexArrayLock_Init(&tangentLock);
    shiftLock.setType(IG_GFX_TEXTURE_COORD, _bumpTexCoordIndex);
    shiftLock.componentIndex = 0;
    baseLock.setType(IG_GFX_TEXTURE_COORD, _reservedTexCoordIndex);
    baseLock.componentIndex = 0;
    positionLock.setType(IG_GFX_POSITION);
    positionLock.componentIndex = 0;
    normalLock.setType(IG_GFX_NORMAL);
    normalLock.componentIndex = 0;
    colorLock.setType(IG_GFX_COLOR);
    colorLock.componentIndex = 0;
    binormalLock.setType(IG_GFX_BINORMAL);
    binormalLock.componentIndex = 0;
    tangentLock.setType(IG_GFX_TANGENT);
    tangentLock.componentIndex = 0;
    viewInverse = (float *)&traversal->_viewMatInv;
    geometryCount = _geoms->_count;
    for (g = 0; g < geometryCount; g++) {
        geometry = _geoms->getArray()[g];
        attrCount = geometry->_attributes->_count;
        r = g_vec4One[0];
        gr = g_vec4One[1];
        b = g_vec4One[2];
        a = g_vec4One[3];
        if (!_geomHasTexture->isOn(g)) {
            r = _diffuseMaterial[0];
            gr = _diffuseMaterial[1];
            b = _diffuseMaterial[2];
            a = 1.0f;
        }
        igMatrix44f_SetIdentity(model);
        igMatrix44f_SetIdentity(normalMatrix);
        igMatrix44f_Multiply(model, _mats->get(g)->_m.m, viewInverse);
        igMatrix44f_Invert(normalMatrix, model);
        igMatrix44f_Transpose(normalMatrix);
        for (at = 0; at < attrCount; at++) {
            igGeometryAttr *attr = (igGeometryAttr *)geometry->_attributes->get(at);
            if (!attr->isOfType(igGeometryAttr::getClassMeta())) {
                continue;
            }
            vertices = attr->_vertexArray;
            count = vertices->_numVerts;
            tangentLock.count = count;
            binormalLock.count = count;
            normalLock.count = count;
            positionLock.count = count;
            colorLock.count = count;
            baseLock.count = count;
            shiftLock.count = count;
            vertices->getEditableComponent(&shiftLock, 0);
            vertices->getEditableComponent(&baseLock, 1);
            vertices->getEditableComponent(&colorLock, 1);
            vertices->getEditableComponent(&positionLock, 0);
            vertices->getEditableComponent(&normalLock, 0);
            if (!vertices->getVertexFormat().hasBinormals() || !vertices->getVertexFormat().hasTangents()) {
                return;
            }
            vertices->getEditableComponent(&binormalLock, 0);
            vertices->getEditableComponent(&tangentLock, 0);
            float ambientLevel = (float)_ambient / 255.0f;
            ambient[3] = 1.0f;
            ambient[0] = ambientLevel;
            ambient[1] = ambientLevel;
            ambient[2] = ambientLevel;
            unsigned int ambientColor = ((igVec4f *)ambient)->packColor();
            for (int v = 0; v < count; v++) {
                float *src = (float *)(shiftLock.data + v * shiftLock.stride);
                float *dst = (float *)(baseLock.data + v * baseLock.stride);
                unsigned int *color = (unsigned int *)(colorLock.data + v * colorLock.stride);
                dst[0] = src[0];
                dst[1] = src[1];
                *color = ambientColor;
            }
            if (_lights->_count == 0) {
                lightCount = _lightPositions->_count;
            } else {
                lightCount = _lights->_count;
            }
            if (lightCount > 8) {
                lightCount = 8;
            }
            shift = _strength / (float)(int)_bumpTexImage->_px;
            igMatrix44f_SetIdentity(sourceMatrix);
            if (_ts != 0) {
                _ts->getMatrix((igMatrix44f &)sourceMatrix, traversal->getTime());
            }
            for (l = 0; l < lightCount; l++) {
                if (!getLightState(l)) {
                    continue;
                }
                igVec3f lightPos;
                if (_lights->_count == 0) {
                    type = IG_GFX_LIGHT_TYPE_POINT;
                    const igVec3f &position = getLightPosition(l);
                    lightPos[0] = position[0];
                    lightPos[1] = position[1];
                    lightPos[2] = position[2];
                } else {
                    type = _lights->get(l)->_lightType;
                    if (type != IG_GFX_LIGHT_TYPE_POINT) {
                        lx = _lights->get(l)->_cachedDirection[0];
                        ly = _lights->get(l)->_cachedDirection[1];
                        lz = _lights->get(l)->_cachedDirection[2];
                        lx = -lx;
                        ly = -ly;
                        lz = -lz;
                        float inv = 1.0f / sqrtf(lx * lx + ly * ly + lz * lz);
                        lx *= inv;
                        ly *= inv;
                        lz *= inv;
                    }
                    const igVec3f &position = _lights->get(l)->_cachedPosition;
                    lightPos[0] = position[0];
                    lightPos[1] = position[1];
                    lightPos[2] = position[2];
                }
                intensity = _lightIntensities->get(l);
                if (_ts != 0) {
                    Vec3f_TransformProjective(lightPos.vec, lightPos.vec, sourceMatrix);
                } else {
                    Vec3f_TransformProjective(lightPos.vec, lightPos.vec, _m.m);
                }
                for (i = 0; i < count; i++) {
                    float *uv = (float *)(baseLock.data + i * baseLock.stride);
                    float *normalIn = (float *)(normalLock.data + i * normalLock.stride);
                    unsigned int *color = (unsigned int *)(colorLock.data + i * colorLock.stride);
                    tangent = (float *)(tangentLock.data + i * tangentLock.stride);
                    binormal = (float *)(binormalLock.data + i * binormalLock.stride);
                    float world[3];
                    igVec3f n;
                    Vec3f_TransformProjective(world, (float *)(positionLock.data + i * positionLock.stride), model);
                    Vec3f_TransformDirection(n.vec, normalIn, normalMatrix);
                    n.normalize();
                    if (type == IG_GFX_LIGHT_TYPE_POINT) {
                        lx = lightPos[0] - world[0];
                        ly = lightPos[1] - world[1];
                        lz = lightPos[2] - world[2];
                        float li = 1.0f / sqrtf(lx * lx + ly * ly + lz * lz);
                        lx *= li;
                        ly *= li;
                        lz *= li;
                    }
                    /* matching construct: manual search — the reflection's x is read through the const operator[]
                     * ahead of the dot product: a second load of n's x (y and z are shared with the dot product),
                     * which the scheduler leaves last and the delay-slot filler moves under the `d < 0` test. The
                     * same read in the reflection itself is loaded after the test, and the y product goes first. */
                    float nx = ((const igVec3f &)n)[0];
                    d = lx * n[0] + ly * n[1] + lz * n[2];
                    if (d < 0.0f) {
                        continue;
                    }
                    float rx = lx - d * nx;
                    float ry = ly - d * n[1];
                    float rz = lz - d * n[2];
                    float du;
                    float dv;
                    if (d < 0.5f) {
                        float k = 2.0f * d * shift;
                        du = k * (rx * tangent[0] + ry * tangent[1] + rz * tangent[2]);
                        dv = k * (rx * binormal[0] + ry * binormal[1] + rz * binormal[2]);
                    } else {
                        du = shift * (rx * tangent[0] + ry * tangent[1] + rz * tangent[2]);
                        dv = shift * (rx * binormal[0] + ry * binormal[1] + rz * binormal[2]);
                    }
                    uv[0] = uv[0] + du;
                    uv[1] = uv[1] + dv;
                    igVec4f c;
                    c.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, *color);
                    float w = d * intensity;
                    c += igVec4f(r, gr, b, a) * w;
                    c.makeMin(g_vec4One);
                    *color = c.packColor();
                }
            }
            vertices->commitComponentEdits(shiftLock, 1);
            vertices->commitComponentEdits(baseLock, 0);
            vertices->commitComponentEdits(positionLock, 1);
            vertices->commitComponentEdits(normalLock, 1);
            vertices->commitComponentEdits(colorLock, 0);
            vertices->commitComponentEdits(binormalLock, 1);
            vertices->commitComponentEdits(tangentLock, 1);
        }
    }
}
}
}

/* Collects a geometry of the shader being drawn, its matrix and whether a texture is bound where it hangs. */
int igBumpMapShader_TraverseGeometry(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igGeometry *geometry) {
    Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTop(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    g_bumpMapShader->appendGeometry(geometry, mvm);
    Gap::Sg::igAttrStack *textures = traversal->_attrStack->getStack(Gap::Attrs::igTextureBindAttr::getClassTypeSafe());
    /* matching construct: variant sweep — the locals of the texture mask declared ahead of the test */
    Gap::Core::igBitMask *mask;
    unsigned int index;
    bool hasTexture;
    if (textures != 0) {
        hasTexture = !textures->isEmpty();
    } else {
        hasTexture = false;
    }
    mask = g_bumpMapShader->_geomHasTexture;
    index = mask->_bitCount;
    mask->setBitCount(index + 1);
    g_bumpMapShader->_geomHasTexture->setBit(index, hasTexture);
    geometry->updateUsageFlags(IG_GFX_USAGE_UPDATE_AFTER_DRAW, true);
    return 0;
}

namespace Gap {
namespace Sg {

/* Draws the children five times: with the bump texture, plain, with the shifted bump texture, plain again and last
 * with their own material. */
void igBumpMapShader::drawPasses(igCommonTraversal *traversal)
{
    generateEmboss(traversal);
    igImage *image = _bumpTexImage;
    image->convert(IG_GFX_TEXTURE_FORMAT_A_8, image);
    igAttrStackManager *manager = traversal->_attrStack;
    traversal->_sorter->beginCompoundRenderPackage(false, false);
    manager->pushOverride(g_bumpMapAttr0);
    manager->pushOverride(g_bumpMapAttr1);
    manager->pushOverride(g_bumpMapPass1Attr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    manager->pushOverride(g_bumpMapBumpTextureAttr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(_bumpTextureCoordSource);
    manager->pushOverride(_bumpTex);
    igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
    manager->popOverride(_bumpTex);
    manager->popOverride(_bumpTextureCoordSource);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapBumpTextureAttr);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapPass1Attr);
    manager->pushOverride(g_bumpMapPass2Attr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapPass2Attr);
    manager->pushOverride(g_bumpMapPass3Attr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    manager->pushOverride(g_bumpMapBumpTextureAttr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(_shiftedTextureCoordSource);
    manager->pushOverride(_bumpTex);
    igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
    manager->popOverride(_bumpTex);
    manager->popOverride(_shiftedTextureCoordSource);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapBumpTextureAttr);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapPass3Attr);
    manager->pushOverride(g_bumpMapPass4Attr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapPass4Attr);
    manager->pushOverride(g_bumpMapLastPassAttr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    manager->pushOverride(g_bumpMapPass5Attr);
    igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
    manager->popOverride(g_bumpMapPass5Attr);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapLastPassAttr);
    manager->popOverride(g_bumpMapAttr1);
    manager->popOverride(g_bumpMapAttr0);
    traversal->_sorter->endCompoundRenderPackage();
}

void igBumpMapShader::shade(igCommonTraversal *traversal)
{
    if (!isDrawable()) {
        igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
        return;
    }
    updateLightStates(traversal);
    collectGeometry(traversal);
    _bumpTextureCoordSource->setTexCoordIndex(_bumpTexCoordIndex);
    _shiftedTextureCoordSource->setTexCoordIndex(_reservedTexCoordIndex);
    drawPasses(traversal);
}

void igBumpMapShader::setLightState(int i, bool enable)
{
    if (i < 8) {
        if (enable) {
            _lightMask |= (1 << i);
        } else {
            _lightMask &= ~(1 << i);
        }
    }
}

unsigned char igBumpMapShader::getLightState(int i)
{
    if (i >= 8) {
        return 0;
    }
    return _lightMask & (1 << i);
}

unsigned char igBumpMapShader::getLightStates()
{
    return _lightMask;
}

bool igBumpMapShader::isDrawable()
{
    if (_bumpTex == 0 || !getLightStates() || _lightPositions->_count == 0) {
        return false;
    }
    if (_bumpTexImage == 0) {
        _bumpTexImage = _bumpTex->_texture->getImage(0);
        if (_bumpTexImage == 0) {
            return false;
        }
    }
    if (_bumpTexImage->_pz != 1) {
        return false;
    }
    return true;
}

void igBumpMapShader::updateLightStates(igCommonTraversal *traversal)
{
    igAttrStackManager *manager = traversal->_attrStack;
    int count = 0;
    if (_lights != 0) {
        count = _lights->_count;
    }
    if (count > 8) {
        count = 8;
    }
    for (int i = 0; i < count; i++) {
        setLightState(i, manager->getLightState(_lights->get(i)));
    }
}

/* Traverses the children with igBumpMapShader_TraverseGeometry in the place of every geometry class's function. */
void igBumpMapShader::collectGeometry(igCommonTraversal *traversal)
{
    igTraversalFunction *saved[32];
    igTraversalFunctionList *functions = igCommonTraversal::_getTraversalFunctions();
    igMetaObject *meta = igGeometry::getClassMeta();
    const int count = igMetaObject_CountTree(meta);
    int i;
    for (i = 0; i < count; i++) {
        igMetaObject *geometryMeta = (igMetaObject *)igMetaObject_GetTreeNode(meta, i);
        saved[i] = functions->get(igTraversal::getNodeHandle(geometryMeta));
        igTraversal::_setFunction(functions, geometryMeta, (igTraversalFunction *)igBumpMapShader_TraverseGeometry);
    }
    g_bumpMapShader = this;
    _mats->removeAll();
    _geoms->removeAll();
    igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
    for (i = 0; i < count; i++) {
        igTraversal::_setFunction(functions, (igMetaObject *)igMetaObject_GetTreeNode(meta, i), saved[i]);
    }
}

/* The light the texture coordinates are generated from: a point light's position (w = 1), or else its direction
 * (w = 0). */
void igCartoonShader::updateLightPosition()
{
    if (_light != 0) {
        if (_light->getType() == IG_GFX_LIGHT_TYPE_POINT) {
            igLightAttr *light = _light;
            _lightPosition[0] = light->_cachedPosition[0];
            _lightPosition[1] = light->_cachedPosition[1];
            _lightPosition[2] = light->_cachedPosition[2];
            _lightPosition[3] = 1.0f;
            return;
        }
        igLightAttr *light = _light;
        _lightPosition[0] = light->_cachedDirection[0];
        _lightPosition[1] = light->_cachedDirection[1];
        _lightPosition[2] = light->_cachedDirection[2];
        _lightPosition[3] = 0.0f;
    }
}

/* For every vertex of every collected geometry, the two texture coordinates of the cartoon shader: the cosine of
 * the normal with the direction to the light and with the direction to the eye. */
void igCartoonShader::generateTexCoords(igCommonTraversal *traversal)
{
    int geometryCount;
    float *viewInverse;
    igGeometry *geometry;
    int attrCount;
    int a;
    int count;
    int i;
    igVertexArrayLock lightLock;
    igVertexArrayLock eyeLock;
    igVertexArrayLock positionLock;
    igVertexArrayLock normalLock;
    float model[16];
    float normalMatrix[16];
    igVertexArrayLock_Init(&lightLock);
    igVertexArrayLock_Init(&eyeLock);
    igVertexArrayLock_Init(&positionLock);
    igVertexArrayLock_Init(&normalLock);
    eyeLock.setType(IG_GFX_TEXTURE_COORD, _oTexCoordIndex);
    eyeLock.componentIndex = 0;
    lightLock.setType(IG_GFX_TEXTURE_COORD, _sTexCoordIndex);
    lightLock.componentIndex = 0;
    positionLock.setType(IG_GFX_POSITION);
    positionLock.componentIndex = 0;
    normalLock.setType(IG_GFX_NORMAL);
    normalLock.componentIndex = 0;
    viewInverse = traversal->_viewMatInv.m;
    igVec3f eyePosition(viewInverse[12], viewInverse[13], viewInverse[14]);
    geometryCount = _geoms->_count;
    for (int g = 0; g < geometryCount; g++) {
        geometry = _geoms->getArray()[g];
        attrCount = geometry->_attributes->_count;
        igMatrix44f_SetIdentity(model);
        igMatrix44f_SetIdentity(normalMatrix);
        igMatrix44f_Multiply(model, _mats->get(g)->_m.m, viewInverse);
        igMatrix44f_Invert(normalMatrix, model);
        igMatrix44f_Transpose(normalMatrix);
        for (a = 0; a < attrCount; a++) {
            igGeometryAttr *attr = (igGeometryAttr *)geometry->_attributes->get(a);
            if (!attr->isOfType(igGeometryAttr::getClassMeta())) {
                continue;
            }
            igVertexArray *vertices = attr->_vertexArray;
            count = vertices->_numVerts;
            lightLock.count = eyeLock.count = positionLock.count = normalLock.count = count;
            vertices->getEditableComponent(&lightLock, 1);
            vertices->getEditableComponent(&eyeLock, 1);
            vertices->getEditableComponent(&positionLock, 0);
            vertices->getEditableComponent(&normalLock, 0);
            if (traversal->_attrStack->getLightState(_light)) {
                updateLightPosition();
            }
            if (_lightPosition[3] != 0.0f) {
                igVec3f lightPosition(_lightPosition[0], _lightPosition[1], _lightPosition[2]);
                for (i = 0; i < count; i++) {
                    float *lightUv = (float *)(lightLock.data + i * lightLock.stride);
                    float *eyeUv = (float *)(eyeLock.data + i * eyeLock.stride);
                    igVec3f position = *(igVec3f *)(positionLock.data + i * positionLock.stride);
                    igVec3f normal = *(igVec3f *)(normalLock.data + i * normalLock.stride);
                    igVec3f worldPosition;
                    igVec3f worldNormal;
                    Vec3f_TransformProjective(worldPosition.vec, position.vec, model);
                    Vec3f_TransformDirection(worldNormal.vec, normal.vec, normalMatrix);
                    worldNormal.normalize();
                    igVec3f toLight;
                    toLight.subtract(lightPosition, worldPosition);
                    toLight.normalize();
                    igVec3f toEye;
                    toEye.subtract(eyePosition, worldPosition);
                    toEye.normalize();
                    float lightCosine = toLight.dot(worldNormal);
                    float eyeCosine = toEye.dot(worldNormal);
                    lightUv[0] = lightCosine;
                    lightUv[1] = 0.0f;
                    eyeUv[0] = eyeCosine;
                    eyeUv[1] = 0.0f;
                }
            } else {
                igVec3f toLight;
                toLight[0] = -_lightPosition[0];
                toLight[1] = -_lightPosition[1];
                toLight[2] = -_lightPosition[2];
                toLight.normalize();
                for (i = 0; i < count; i++) {
                    float *lightUv = (float *)(lightLock.data + i * lightLock.stride);
                    float *eyeUv = (float *)(eyeLock.data + i * eyeLock.stride);
                    float *position = (float *)(positionLock.data + i * positionLock.stride);
                    float *normal = (float *)(normalLock.data + i * normalLock.stride);
                    igVec3f worldPosition;
                    igVec3f worldNormal;
                    Vec3f_TransformProjective(worldPosition.vec, position, model);
                    Vec3f_TransformDirection(worldNormal.vec, normal, normalMatrix);
                    worldNormal.normalize();
                    igVec3f toEye;
                    toEye.subtract(eyePosition, worldPosition);
                    toEye.normalize();
                    float lightCosine = toLight.dot(worldNormal);
                    float eyeCosine = toEye.dot(worldNormal);
                    lightUv[0] = lightCosine;
                    lightUv[1] = 0.0f;
                    eyeUv[0] = eyeCosine;
                    eyeUv[1] = 0.0f;
                }
            }
            vertices->commitComponentEdits(lightLock, 0);
            vertices->commitComponentEdits(eyeLock, 0);
            vertices->commitComponentEdits(positionLock, 1);
            vertices->commitComponentEdits(normalLock, 1);
        }
    }
}
}
}

/* Collects a geometry of the shader being drawn and its matrix. */
int igCartoonShader_TraverseGeometry(Gap::Sg::igCommonTraversal *traversal, Gap::Sg::igGeometry *geometry) {
    Gap::Attrs::igModelViewMatrixAttr *mvm = (Gap::Attrs::igModelViewMatrixAttr *)traversal->_attrStack->getTop(Gap::Attrs::igModelViewMatrixAttr::getClassMeta());
    g_cartoonShader->appendGeometry(geometry, mvm);
    return 0;
}

namespace Gap {
namespace Sg {

/* Draws the children with the shade and outline textures, looked up by the generated texture coordinates: in one
 * pass where two texture stages fit it, else in two. */
void igCartoonShader::shade(igCommonTraversal *traversal)
{
    igTraversalFunction *saved[32];
    /* matching construct: declaration order (count s6, functions s5, meta s4, manager s3), from a 120-order search */
    int i;
    int count;
    igTraversalFunctionList *functions;
    igMetaObject *meta;
    igAttrStackManager *manager;
    igImage *image;
    if (_oTex == 0 || _sTex == 0) {
        return;
    }
    _oTex->setUnitID(0);
    if (_oTex->_texture->getImage(0)->_pz != 1) {
        return;
    }
    image = _oTex->_texture->getImage(0);
    if (image->_pfmt != IG_GFX_TEXTURE_FORMAT_A_8) {
        image->convert(IG_GFX_TEXTURE_FORMAT_A_8, image);
    }
    _oTex->_texture->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    _oTex->_texture->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    _sTex->_texture->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    _sTex->_texture->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    _sTex->_texture->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    _oTex->_texture->setMinificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    _tcs0->setTexCoordIndex(_sTexCoordIndex);
    _tcs1->setTexCoordIndex(_oTexCoordIndex);
    manager = traversal->_attrStack;
    functions = igCommonTraversal::_getTraversalFunctions();
    meta = igGeometry::getClassMeta();
    count = igMetaObject_CountTree(meta);
    for (i = 0; i < count; i++) {
        igMetaObject *geometryMeta = (igMetaObject *)igMetaObject_GetTreeNode(meta, i);
        saved[i] = functions->get(igTraversal::getNodeHandle(geometryMeta));
        igTraversal::_setFunction(functions, geometryMeta, (igTraversalFunction *)igCartoonShader_TraverseGeometry);
    }
    g_cartoonShader = this;
    _mats->setCount(0);
    _geoms->setCount(0);
    igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
    for (i = 0; i < count; i++) {
        igTraversal::_setFunction(functions, (igMetaObject *)igMetaObject_GetTreeNode(meta, i), saved[i]);
    }
    traversal->_sorter->beginCompoundRenderPackage(false, false);
    generateTexCoords(traversal);
    if (traversal->_capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES) >= 2) {
        if (g_cartoonOutlineTextureStateAttr == 0) {
            g_cartoonOutlineTextureStateAttr = igTextureStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
            g_cartoonOutlineTextureStateAttr->setState(true);
            g_cartoonOutlineTextureStateAttr->setUnitID(1);
        }
        _oTex->setUnitID(1);
        _tcs1->setUnitID(1);
        manager->fastPushOverride(g_cartoonPassAttr0);
        manager->fastPushOverride(g_cartoonPassAttr1);
        manager->fastPushOverride(g_cartoonPassAttr2);
        manager->fastPushOverride(_sTex);
        manager->fastPushOverride(g_cartoonShadeStageAttr);
        manager->fastPushOverride(_tcs0);
        manager->fastPushOverride(g_cartoonOutlineTextureStateAttr);
        manager->fastPushOverride(_oTex);
        manager->fastPushOverride(g_cartoonOutlineStageAttr);
        manager->fastPushOverride(_tcs1);
        igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
        manager->fastPopOverride(_tcs1);
        manager->fastPopOverride(g_cartoonOutlineStageAttr);
        manager->fastPopOverride(_oTex);
        manager->fastPopOverride(g_cartoonOutlineTextureStateAttr);
        manager->fastPopOverride(_tcs0);
        manager->fastPopOverride(g_cartoonShadeStageAttr);
        manager->fastPopOverride(_sTex);
        manager->fastPopOverride(g_cartoonPassAttr2);
        manager->fastPopOverride(g_cartoonPassAttr1);
        manager->fastPopOverride(g_cartoonPassAttr0);
    } else {
        manager->fastPushOverride(g_cartoonPassAttr0);
        manager->fastPushOverride(g_cartoonPassAttr1);
        manager->fastPushOverride(g_cartoonPassAttr2);
        manager->fastPushOverride(g_cartoonShadeStageAttr);
        manager->fastPushOverride(_sTex);
        manager->fastPushOverride(_tcs0);
        igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
        manager->fastPopOverride(_tcs0);
        manager->fastPopOverride(_sTex);
        manager->fastPushOverride(_oTex);
        manager->fastPushOverride(_tcs1);
        manager->fastPushOverride(g_cartoonOutlinePassAttr0);
        manager->fastPushOverride(g_cartoonOutlinePassAttr1);
        igTraversal_TraverseChildren((::igTraversal *)traversal, (::igNode *)this);
        manager->fastPopOverride(g_cartoonOutlinePassAttr1);
        manager->fastPopOverride(g_cartoonOutlinePassAttr0);
        manager->fastPopOverride(_tcs1);
        manager->fastPopOverride(_oTex);
        manager->fastPopOverride(g_cartoonShadeStageAttr);
        manager->fastPopOverride(g_cartoonPassAttr2);
        manager->fastPopOverride(g_cartoonPassAttr1);
        manager->fastPopOverride(g_cartoonPassAttr0);
    }
    traversal->_sorter->endCompoundRenderPackage();
}

void igCommonTraversal::registerClass(igMetaObject *meta)
{
    _registerClass(travProcs, meta);
}

void igCommonTraversal::_registerClass(igTraversalFunctionList *tpl, igMetaObject *meta)
{
    igTraversal::_registerClass(tpl, meta);
    if (igMetaObject_IsOfType(meta, igNode::getClassTypeSafe())) {
        struct TraversalEntry {
            igMetaObject *meta;
            igTraversalFunction *function;
        } functions[] = {
            { igActor::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseActor },
            { igProjectiveShadowShader::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseProjectiveShadowShader },
            { g_igSelfShadowShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseSelfShadowShader },
            { g_igDOFShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseDOFShader },
            { igSegment::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseSegment },
            { igEnvironmentMapShader2::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseEnvironmentMapShader2 },
            { g_igInverseKinematicsHandle_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseInverseKinematicsHandle },
            { g_igInverseKinematicsSolver_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseInverseKinematicsSolver },
            { g_igInverseKinematicsJoint_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseInverseKinematicsJoint },
            { g_igMultiTextureShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseMultiTextureShader },
            { g_igMultiResolutionMeshInstance_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseMultiResolutionMeshInstance },
            { g_igCartoonShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseCartoonShader },
            { g_igBumpMapShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseBumpMapShader },
            { g_igJoint_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseJointTransform },
            { g_igMorphInstance_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseMorphInstance },
            { g_igMorphInstance2_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseMorphInstance2 },
            { igLod::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseLod },
            { igLightStateSet::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseLightStateSet },
            { igLightSet::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseLightSet },
            { igGeometry::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseGeometry },
            { igPlanarShadowShader::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraversePlanarShadowShader },
            { g_igShader_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseShader },
            { g_igShader2_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseShader2 },
            { igBlendMatrixSelect::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseBlendMatrixSelect },
            { igOverrideAttrSet::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseOverrideAttrSet },
            { igAttrSet::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseAttrSet },
            { igTransform::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseTransform },
            { igBillboard::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseBillboard },
            { igSwitch::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseSwitch },
            { igTransformRecorder::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseTransformRecorder },
            { g_igTimeTransform_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseTimeTransform },
            { g_igCompiledGraph_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseCompiledGraph },
            { igModelViewMatrixBoneSelect::getClassMeta(), (igTraversalFunction *)igCommonTraversal_TraverseModelViewMatrixBoneSelect },
            { g_igTimeSwitch_metaObject, (igTraversalFunction *)igCommonTraversal_TraverseTimeSwitch },
        };
        for (int i = 0; i < 34; i++) {
            const TraversalEntry &entry = functions[i];
            if (entry.meta != 0 && igMetaObject_IsOfType(meta, entry.meta)) {
                _setFunction(tpl, meta, entry.function);
                return;
            }
        }
    }
}

void igCommonTraversal::userConstruct(int flag) {
    igTraversal::userConstruct(flag);
    if (flag == 0) {
        cacheTravProcs();
        _matrixOptimization->setState(false);
        _normalizeNormalsEnable->setState(true);
    }
}

void igCommonTraversal::userRegister() {
    travProcs = igTraversalFunctionList::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    Gap::Attrs::igAttr::arkRegister();
    Gap::Attrs::igTextureBindAttr::arkRegister();
    Gap::Attrs::igModelViewMatrixAttr::arkRegister();
    Gap::Attrs::igVertexBlendMatrixAttr::arkRegister();
    Gap::Attrs::igTextureMatrixAttr::arkRegister();
    Gap::Attrs::igVertexBlendStateAttr::arkRegister();
    igVertexBlendMatrixListAttr_EnsureRegistered();
}

void igCommonTraversal::userUnregister() {
    igObject::release(travProcs);
}
}
}

