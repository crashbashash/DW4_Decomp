igAttr *g_bumpMapBumpTextureAttr;
igAttr *g_bumpMapPass1Attr;
igAttr *g_bumpMapPass2Attr;
igAttr *g_bumpMapPass3Attr;
igAttr *g_bumpMapPass4Attr;
igAttr *g_bumpMapPass5Attr;
Gap::Sg::igBumpMapShader *g_bumpMapShader;
igAttr *g_bumpMapAttr0;
igAttr *g_bumpMapAttr1;
igAttr *g_bumpMapEveryPassAttr;
igAttr *g_bumpMapLightPassAttr;
igAttr *g_bumpMapLastPassAttr;

namespace Gap {
namespace Sg {

/* For each geometry, copies the bump texture coordinates into the reserved set and fills the vertex colours with
 * the ambient level, then for each enabled light (the light attrs, or the bare light positions when there are
 * none) shifts the reserved coordinates along the light's reflection in tangent space and adds the diffuse colour
 * scaled by the light's intensity. */
void igBumpMapShader::generateEmboss(igCommonTraversal *traversal) {
    int g;
    int count;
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
    const igMatrix44f *viewInverse;
    igComponentEditInfo shiftLock;
    igComponentEditInfo baseLock;
    igComponentEditInfo positionLock;
    igComponentEditInfo normalLock;
    igComponentEditInfo colorLock;
    igComponentEditInfo binormalLock;
    igComponentEditInfo tangentLock;
    igMatrix44f model(0);
    igMatrix44f normalMatrix(0);
    float ambient[4];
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
    viewInverse = &traversal->_viewMatInv;
    geometryCount = _geoms->_count;
    for (g = 0; g < geometryCount; g++) {
        igGeometry *geometry = _geoms->getArray()[g];
        int attrCount = geometry->_attributes->_count;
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
        model.makeIdentity();
        normalMatrix.makeIdentity();
        model.multiply(_mats->get(g)->_m, *viewInverse);
        normalMatrix.invert(model);
        normalMatrix.transpose();
        for (at = 0; at < attrCount; at++) {
            igGeometryAttr *attr = (igGeometryAttr *)geometry->_attributes->get(at);
            if (!attr->isOfType(igGeometryAttr::getClassMeta())) {
                continue;
            }
            igVertexArray *vertices = attr->_vertexArray;
            count = vertices->_numVerts;
            tangentLock._numComponents = count;
            binormalLock._numComponents = count;
            normalLock._numComponents = count;
            positionLock._numComponents = count;
            colorLock._numComponents = count;
            baseLock._numComponents = count;
            shiftLock._numComponents = count;
            vertices->getEditableComponent(&shiftLock, 0);
            vertices->getEditableComponent(&baseLock, IG_GFX_EDIT_DISCARD_CONTENTS);
            vertices->getEditableComponent(&colorLock, IG_GFX_EDIT_DISCARD_CONTENTS);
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
            int lightCount;
            if (_lights->_count == 0) {
                lightCount = _lightPositions->getCount();
            } else {
                lightCount = _lights->_count;
            }
            if (lightCount > 8) {
                lightCount = 8;
            }
            shift = _strength / (float)(int)_bumpTexImage->_px;
            igMatrix44f sourceMatrix;
            if (_ts != 0) {
                _ts->getMatrix(sourceMatrix, traversal->getTime());
            }
            for (int l = 0; l < lightCount; l++) {
                if (!getLightState(l)) {
                    continue;
                }
                igVec3f lightPos;
                if (_lights->getCount() == 0) {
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
                    lightPos.transformPoint(lightPos, sourceMatrix);
                } else {
                    lightPos.transformPoint(lightPos, _m);
                }
                for (int i = 0; i < count; i++) {
                    float *uv = (float *)((char *)baseLock._componentData + i * baseLock._stride);
                    const igVec3f *normalIn = (const igVec3f *)((char *)normalLock._componentData + i * normalLock._stride);
                    unsigned int *color = (unsigned int *)((char *)colorLock._componentData + i * colorLock._stride);
                    float *tangent = (float *)((char *)tangentLock._componentData + i * tangentLock._stride);
                    float *binormal = (float *)((char *)binormalLock._componentData + i * binormalLock._stride);
                    igVec3f world;
                    igVec3f n;
                    world.transformPoint(*(igVec3f *)((char *)positionLock._componentData + i * positionLock._stride), model);
                    n.transformVector(*normalIn, normalMatrix);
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
                    /* matching construct: the reflection's x is read through the const operator[]
                     * ahead of the dot product: a second load of n's x (y and z are shared with the dot product),
                     * which the scheduler leaves last and the delay-slot filler moves under the `d < 0` test. The
                     * same read in the reflection itself is loaded after the test, and the y product goes first: the loads from there on take other registers. */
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
            vertices->commitComponentEdits(shiftLock, IG_GFX_COMMIT_UNCHANGED);
            vertices->commitComponentEdits(baseLock, 0);
            vertices->commitComponentEdits(positionLock, IG_GFX_COMMIT_UNCHANGED);
            vertices->commitComponentEdits(normalLock, IG_GFX_COMMIT_UNCHANGED);
            vertices->commitComponentEdits(colorLock, 0);
            vertices->commitComponentEdits(binormalLock, IG_GFX_COMMIT_UNCHANGED);
            vertices->commitComponentEdits(tangentLock, IG_GFX_COMMIT_UNCHANGED);
        }
    }
}

/* Collects a geometry of the shader being drawn, its matrix and whether a texture is bound where it hangs. */
IG_TRAVERSAL_RETURN igBumpMapTraverseGeometry(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igGeometry *geometry = (igGeometry *)object;
    igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)traversal->_attrStack->getTop(igModelViewMatrixAttr::getClassMeta());
    g_bumpMapShader->appendGeometry(geometry, mvm);
    igAttrStack *textures = traversal->_attrStack->getStack(igTextureBindAttr::getClassTypeSafe());
    bool hasTexture = textures != 0 ? !textures->isEmpty() : false;
    igBitMask *mask = g_bumpMapShader->_geomHasTexture;
    unsigned int index = mask->_bitCount;
    mask->setBitCount(index + 1);
    g_bumpMapShader->_geomHasTexture->setBit(index, hasTexture);
    geometry->updateUsageFlags(IG_GFX_USAGE_UPDATE_AFTER_DRAW, true);
    return IG_TRAVERSAL_CONTINUE;
}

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
    igTraverseGroup(traversal, this);
    manager->popOverride(_bumpTex);
    manager->popOverride(_bumpTextureCoordSource);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapBumpTextureAttr);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapPass1Attr);
    manager->pushOverride(g_bumpMapPass2Attr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    igTraverseGroup(traversal, this);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapPass2Attr);
    manager->pushOverride(g_bumpMapPass3Attr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    manager->pushOverride(g_bumpMapBumpTextureAttr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(_shiftedTextureCoordSource);
    manager->pushOverride(_bumpTex);
    igTraverseGroup(traversal, this);
    manager->popOverride(_bumpTex);
    manager->popOverride(_shiftedTextureCoordSource);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapBumpTextureAttr);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapPass3Attr);
    manager->pushOverride(g_bumpMapPass4Attr);
    manager->pushOverride(g_bumpMapLightPassAttr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    igTraverseGroup(traversal, this);
    manager->popOverride(g_bumpMapEveryPassAttr);
    manager->popOverride(g_bumpMapLightPassAttr);
    manager->popOverride(g_bumpMapPass4Attr);
    manager->pushOverride(g_bumpMapLastPassAttr);
    manager->pushOverride(g_bumpMapEveryPassAttr);
    manager->pushOverride(g_bumpMapPass5Attr);
    igTraverseGroup(traversal, this);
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
        igTraverseGroup(traversal, this);
        return;
    }
    updateLightStates(traversal);
    collectGeometry(traversal);
    _bumpTextureCoordSource->setCoordIndex(_bumpTexCoordIndex);
    _shiftedTextureCoordSource->setCoordIndex(_reservedTexCoordIndex);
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
    if (_bumpTex == 0 || !getLightStates() || _lightPositions->getCount() == 0) {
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
        count = _lights->getCount();
    }
    if (count > 8) {
        count = 8;
    }
    for (int i = 0; i < count; i++) {
        setLightState(i, manager->getLightState(_lights->get(i)));
    }
}

/* Traverses the children with igBumpMapTraverseGeometry in the place of every geometry class's function. */
void igBumpMapShader::collectGeometry(igCommonTraversal *traversal)
{
    igTraversalFunction *saved[32];
    igTraversalFunctionList *functions = igCommonTraversal::_getTraversalFunctions();
    igMetaObject *meta = igGeometry::getClassMeta();
    const int count = meta->getDerivedTypeCount();
    for (int i = 0; i < count; i++) {
        igMetaObject *geometryMeta = meta->getDerivedType(i);
        saved[i] = functions->get(igTraversal::getNodeHandle(geometryMeta));
        igTraversal::_setFunction(functions, geometryMeta, igBumpMapTraverseGeometry);
    }
    g_bumpMapShader = this;
    _mats->removeAll();
    _geoms->removeAll();
    igTraverseGroup(traversal, this);
    for (int i = 0; i < count; i++) {
        igTraversal::_setFunction(functions, meta->getDerivedType(i), saved[i]);
    }
}
}
}
