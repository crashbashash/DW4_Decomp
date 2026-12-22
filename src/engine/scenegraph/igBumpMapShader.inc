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
 * none) shifts the reserved coordinates along the part of the light's direction that lies in the surface, and adds the diffuse
 * colour scaled by the light's intensity. */
enum { kMaxLights = 8 };
void igBumpMapShader::generateEmboss(igCommonTraversal *traversal) {
    int geometryIndex;
    float shift;
    float intensity;
    float cosine;
    float red;
    float green;
    float blue;
    float alpha;
    float toLightX;
    float toLightY;
    float toLightZ;
    int attrIndex;
    int type;
    int geometryCount;
    igComponentEditInfo sourceLock;
    igComponentEditInfo shiftedLock;
    igComponentEditInfo positionLock;
    igComponentEditInfo normalLock;
    igComponentEditInfo colorLock;
    igComponentEditInfo binormalLock;
    igComponentEditInfo tangentLock;
    igMatrix44f model(0);
    igMatrix44f normalMatrix(0);
    float ambient[4];
    /* the vertex components it reads and writes */
    sourceLock._componentType.setType(IG_GFX_TEXTURE_COORD, _bumpTexCoordIndex);
    sourceLock._startIndex = 0;
    shiftedLock._componentType.setType(IG_GFX_TEXTURE_COORD, _reservedTexCoordIndex);
    shiftedLock._startIndex = 0;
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
    const igMatrix44f *viewInverse = &traversal->_viewMatInv;
    geometryCount = _geoms->_count;
    for (geometryIndex = 0; geometryIndex < geometryCount; geometryIndex++) {
        igGeometry *geometry = _geoms->getArray()[geometryIndex];
        int attrCount = geometry->_attributes->_count;
        red = g_vec4One[0];
        green = g_vec4One[1];
        blue = g_vec4One[2];
        alpha = g_vec4One[3];
        if (!_geomHasTexture->isOn(geometryIndex)) {
            red = _diffuseMaterial[0];
            green = _diffuseMaterial[1];
            blue = _diffuseMaterial[2];
            alpha = 1.0f;
        }
        model.makeIdentity();
        normalMatrix.makeIdentity();
        model.multiply(_mats->get(geometryIndex)->_m, *viewInverse);
        normalMatrix.invert(model);
        normalMatrix.transpose();
        for (attrIndex = 0; attrIndex < attrCount; attrIndex++) {
            igGeometryAttr *attr = (igGeometryAttr *)geometry->_attributes->get(attrIndex);
            if (!attr->isOfType(igGeometryAttr::getClassMeta())) {
                continue;
            }
            igVertexArray *vertices = attr->_vertexArray;
            int count = vertices->_numVerts;
            tangentLock._numComponents = count;
            binormalLock._numComponents = count;
            normalLock._numComponents = count;
            positionLock._numComponents = count;
            colorLock._numComponents = count;
            shiftedLock._numComponents = count;
            sourceLock._numComponents = count;
            vertices->getEditableComponent(&sourceLock, 0);
            vertices->getEditableComponent(&shiftedLock, IG_GFX_EDIT_DISCARD_CONTENTS);
            vertices->getEditableComponent(&colorLock, IG_GFX_EDIT_DISCARD_CONTENTS);
            vertices->getEditableComponent(&positionLock, 0);
            vertices->getEditableComponent(&normalLock, 0);
            /* A bug of the original: it returns without committing the five components it has just locked. */
            if (!vertices->getVertexFormat().hasBinormals() || !vertices->getVertexFormat().hasTangents()) {
                return;
            }
            vertices->getEditableComponent(&binormalLock, 0);
            vertices->getEditableComponent(&tangentLock, 0);
            /* every vertex starts with the unshifted coordinates and the ambient colour */
            float ambientLevel = (float)_ambient / 255.0f;
            ambient[3] = 1.0f;
            ambient[0] = ambientLevel;
            ambient[1] = ambientLevel;
            ambient[2] = ambientLevel;
            unsigned int ambientColor = ((igVec4f *)ambient)->packColor();
            for (int v = 0; v < count; v++) {
                float *src = (float *)((char *)sourceLock._componentData + v * sourceLock._stride);
                float *dst = (float *)((char *)shiftedLock._componentData + v * shiftedLock._stride);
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
            if (lightCount > kMaxLights) {
                lightCount = kMaxLights;
            }
            /* the strength counts texels, the coordinates run from 0 to 1 */
            shift = _strength / (float)(int)_bumpTexImage->_px;
            igMatrix44f sourceMatrix;
            if (_ts != 0) {
                _ts->getMatrix(sourceMatrix, traversal->getTime());
            }
            for (int l = 0; l < lightCount; l++) {
                if (!getLightState(l)) {
                    continue;
                }
                /* where the light is, and for one that is no point light the direction to it, the same for all
                 * vertices */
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
                        toLightX = _lights->get(l)->_cachedDirection[0];
                        toLightY = _lights->get(l)->_cachedDirection[1];
                        toLightZ = _lights->get(l)->_cachedDirection[2];
                        toLightX = -toLightX;
                        toLightY = -toLightY;
                        toLightZ = -toLightZ;
                        float inverseLength = 1.0f / sqrtf(toLightX * toLightX + toLightY * toLightY + toLightZ * toLightZ);
                        toLightX *= inverseLength;
                        toLightY *= inverseLength;
                        toLightZ *= inverseLength;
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
                    float *uv = (float *)((char *)shiftedLock._componentData + i * shiftedLock._stride);
                    const igVec3f *normalIn = (const igVec3f *)((char *)normalLock._componentData + i * normalLock._stride);
                    unsigned int *color = (unsigned int *)((char *)colorLock._componentData + i * colorLock._stride);
                    float *tangent = (float *)((char *)tangentLock._componentData + i * tangentLock._stride);
                    float *binormal = (float *)((char *)binormalLock._componentData + i * binormalLock._stride);
                    igVec3f world;
                    igVec3f normal;
                    world.transformPoint(*(igVec3f *)((char *)positionLock._componentData + i * positionLock._stride), model);
                    normal.transformVector(*normalIn, normalMatrix);
                    normal.normalize();
                    if (type == IG_GFX_LIGHT_TYPE_POINT) {
                        toLightX = lightPos[0] - world[0];
                        toLightY = lightPos[1] - world[1];
                        toLightZ = lightPos[2] - world[2];
                        float scaleToUnit = 1.0f / sqrtf(toLightX * toLightX + toLightY * toLightY + toLightZ * toLightZ);
                        toLightX *= scaleToUnit;
                        toLightY *= scaleToUnit;
                        toLightZ *= scaleToUnit;
                    }
                    /* matching construct: the normal's x is read here, through the const operator[]; read in the
                     * subtraction itself, the loads from there on take other registers */
                    float normalX = ((const igVec3f &)normal)[0];
                    cosine = toLightX * normal[0] + toLightY * normal[1] + toLightZ * normal[2];
                    /* a light behind the surface adds nothing */
                    if (cosine < 0.0f) {
                        continue;
                    }
                    /* the light's part along the surface, in the directions the texture runs in; it fades out
                     * towards the edge of the light */
                    float tangentialX = toLightX - cosine * normalX;
                    float tangentialY = toLightY - cosine * normal[1];
                    float tangentialZ = toLightZ - cosine * normal[2];
                    float shiftS;
                    float shiftT;
                    if (cosine < 0.5f) {
                        float fade = 2.0f * cosine * shift;
                        shiftS = fade * (tangentialX * tangent[0] + tangentialY * tangent[1] + tangentialZ * tangent[2]);
                        shiftT = fade * (tangentialX * binormal[0] + tangentialY * binormal[1] + tangentialZ * binormal[2]);
                    } else {
                        shiftS = shift * (tangentialX * tangent[0] + tangentialY * tangent[1] + tangentialZ * tangent[2]);
                        shiftT = shift * (tangentialX * binormal[0] + tangentialY * binormal[1] + tangentialZ * binormal[2]);
                    }
                    uv[0] = uv[0] + shiftS;
                    uv[1] = uv[1] + shiftT;
                    /* the light's colour on top, up to white */
                    igVec4f lit;
                    lit.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, *color);
                    float weight = cosine * intensity;
                    lit += igVec4f(red, green, blue, alpha) * weight;
                    lit.makeMin(g_vec4One);
                    *color = lit.packColor();
                }
            }
            vertices->commitComponentEdits(sourceLock, IG_GFX_COMMIT_UNCHANGED);
            vertices->commitComponentEdits(shiftedLock, 0);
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

/* _lightMask holds a bit for each light. */
void igBumpMapShader::setLightState(int i, bool enable)
{
    if (i < kMaxLights) {
        if (enable) {
            _lightMask |= 1 << i;
        } else {
            _lightMask &= ~(1 << i);
        }
    }
}

unsigned char igBumpMapShader::getLightState(int i)
{
    if (i >= kMaxLights) {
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

/* Takes over which of the shader's lights are on where the traversal is. */
void igBumpMapShader::updateLightStates(igCommonTraversal *traversal)
{
    igAttrStackManager *manager = traversal->_attrStack;
    int count = 0;
    if (_lights != 0) {
        count = _lights->getCount();
    }
    if (count > kMaxLights) {
        count = kMaxLights;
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
