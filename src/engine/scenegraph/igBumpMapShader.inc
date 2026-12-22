namespace Gap {
namespace Sg {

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
    igComponentEditInfo shiftLock;
    igComponentEditInfo baseLock;
    igComponentEditInfo positionLock;
    igComponentEditInfo normalLock;
    igComponentEditInfo colorLock;
    igComponentEditInfo binormalLock;
    igComponentEditInfo tangentLock;
    float model[16];
    float normalMatrix[16];
    float ambient[4];
    float sourceMatrix[16];
    shiftLock._componentType.setType(IG_GFX_TEXTURE_COORD, _bumpTexCoordIndex);
    shiftLock._startIndex = 0;
    baseLock._componentType.setType(IG_GFX_TEXTURE_COORD, _reservedTexCoordIndex);
    baseLock._startIndex = 0;
    positionLock._componentType.setType(IG_GFX_POSITION);
    positionLock._startIndex = 0;
    normalLock._componentType.setType(IG_GFX_NORMAL);
    normalLock._startIndex = 0;
    colorLock._componentType.setType(IG_GFX_COLOR);
    colorLock._startIndex = 0;
    binormalLock._componentType.setType(IG_GFX_BINORMAL);
    binormalLock._startIndex = 0;
    tangentLock._componentType.setType(IG_GFX_TANGENT);
    tangentLock._startIndex = 0;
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
            tangentLock._numComponents = count;
            binormalLock._numComponents = count;
            normalLock._numComponents = count;
            positionLock._numComponents = count;
            colorLock._numComponents = count;
            baseLock._numComponents = count;
            shiftLock._numComponents = count;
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
                float *src = (float *)((char *)shiftLock._componentData + v * shiftLock._stride);
                float *dst = (float *)((char *)baseLock._componentData + v * baseLock._stride);
                unsigned int *color = (unsigned int *)((char *)colorLock._componentData + v * colorLock._stride);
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
                    float *uv = (float *)((char *)baseLock._componentData + i * baseLock._stride);
                    float *normalIn = (float *)((char *)normalLock._componentData + i * normalLock._stride);
                    unsigned int *color = (unsigned int *)((char *)colorLock._componentData + i * colorLock._stride);
                    tangent = (float *)((char *)tangentLock._componentData + i * tangentLock._stride);
                    binormal = (float *)((char *)binormalLock._componentData + i * binormalLock._stride);
                    float world[3];
                    igVec3f n;
                    Vec3f_TransformProjective(world, (float *)((char *)positionLock._componentData + i * positionLock._stride), model);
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
    igTraversal_TraverseChildren(traversal, this);
    manager->popOverride(_bumpTex);
    manager->popOverride(_bumpTextureCoordSource);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapBumpTextureAttr);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapPass1Attr);
    manager->pushOverride(g_bumpMapPass2Attr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    igTraversal_TraverseChildren(traversal, this);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapPass2Attr);
    manager->pushOverride(g_bumpMapPass3Attr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    manager->pushOverride(g_bumpMapBumpTextureAttr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(_shiftedTextureCoordSource);
    manager->pushOverride(_bumpTex);
    igTraversal_TraverseChildren(traversal, this);
    manager->popOverride(_bumpTex);
    manager->popOverride(_shiftedTextureCoordSource);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapBumpTextureAttr);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapPass3Attr);
    manager->pushOverride(g_bumpMapPass4Attr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    igTraversal_TraverseChildren(traversal, this);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapPass4Attr);
    manager->pushOverride(g_bumpMapLastPassAttr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    manager->pushOverride(g_bumpMapPass5Attr);
    igTraversal_TraverseChildren(traversal, this);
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
        igTraversal_TraverseChildren(traversal, this);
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
    igTraversal_TraverseChildren(traversal, this);
    for (i = 0; i < count; i++) {
        igTraversal::_setFunction(functions, (igMetaObject *)igMetaObject_GetTreeNode(meta, i), saved[i]);
    }
}
}
}
