Gap::Sg::igCartoonShader *g_cartoonShader;
igAttr *g_cartoonPassAttr0;
igAttr *g_cartoonPassAttr1;
igAttr *g_cartoonPassAttr2;
igAttr *g_cartoonShadeStageAttr;
igAttr *g_cartoonOutlineStageAttr;
igTextureStateAttr *g_cartoonOutlineTextureStateAttr;
igAttr *g_cartoonOutlinePassAttr0;
igAttr *g_cartoonOutlinePassAttr1;

namespace Gap {
namespace Sg {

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
    int attrIndex;
    igComponentEditInfo lightLock;
    igComponentEditInfo eyeLock;
    igComponentEditInfo positionLock;
    igComponentEditInfo normalLock;
    eyeLock._componentType.setType(IG_GFX_TEXTURE_COORD, _oTexCoordIndex);
    eyeLock._startIndex = 0;
    lightLock._componentType.setType(IG_GFX_TEXTURE_COORD, _sTexCoordIndex);
    lightLock._startIndex = 0;
    positionLock._componentType.setType(IG_GFX_POSITION);
    positionLock._startIndex = 0;
    normalLock._componentType.setType(IG_GFX_NORMAL);
    normalLock._startIndex = 0;
    const igMatrix44f *viewInverse = &traversal->_viewMatInv;
    igVec3f eyePosition(viewInverse->mat[3][0], viewInverse->mat[3][1], viewInverse->mat[3][2]);
    geometryCount = _geoms->_count;
    for (int geometryIndex = 0; geometryIndex < geometryCount; geometryIndex++) {
        igGeometry *geometry = _geoms->getArray()[geometryIndex];
        int attrCount = geometry->_attributes->_count;
        igMatrix44f model;
        igMatrix44f normalMatrix;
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
            lightLock._numComponents = eyeLock._numComponents = positionLock._numComponents = normalLock._numComponents = count;
            vertices->getEditableComponent(&lightLock, IG_GFX_EDIT_DISCARD_CONTENTS);
            vertices->getEditableComponent(&eyeLock, IG_GFX_EDIT_DISCARD_CONTENTS);
            vertices->getEditableComponent(&positionLock, 0);
            vertices->getEditableComponent(&normalLock, 0);
            if (traversal->_attrStack->getLightState(_light)) {
                updateLightPosition();
            }
            int i;
            if (_lightPosition[3] != 0.0f) {
                igVec3f lightPosition(_lightPosition[0], _lightPosition[1], _lightPosition[2]);
                for (i = 0; i < count; i++) {
                    float *lightUv = (float *)((char *)lightLock._componentData + i * lightLock._stride);
                    float *eyeUv = (float *)((char *)eyeLock._componentData + i * eyeLock._stride);
                    igVec3f position = *(igVec3f *)((char *)positionLock._componentData + i * positionLock._stride);
                    igVec3f normal = *(igVec3f *)((char *)normalLock._componentData + i * normalLock._stride);
                    igVec3f worldPosition;
                    igVec3f worldNormal;
                    worldPosition.transformPoint(position, model);
                    worldNormal.transformVector(normal, normalMatrix);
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
                    float *lightUv = (float *)((char *)lightLock._componentData + i * lightLock._stride);
                    float *eyeUv = (float *)((char *)eyeLock._componentData + i * eyeLock._stride);
                    const igVec3f *position = (const igVec3f *)((char *)positionLock._componentData + i * positionLock._stride);
                    const igVec3f *normal = (const igVec3f *)((char *)normalLock._componentData + i * normalLock._stride);
                    igVec3f worldPosition;
                    igVec3f worldNormal;
                    worldPosition.transformPoint(*position, model);
                    worldNormal.transformVector(*normal, normalMatrix);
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
            vertices->commitComponentEdits(positionLock, IG_GFX_COMMIT_UNCHANGED);
            vertices->commitComponentEdits(normalLock, IG_GFX_COMMIT_UNCHANGED);
        }
    }
}

/* Collects a geometry of the shader being drawn and its matrix. */
IG_TRAVERSAL_RETURN igCartoonTraverseGeometry(igTraversal *trav, igObject *object) {
    igCommonTraversal *traversal = (igCommonTraversal *)trav;
    igGeometry *geometry = (igGeometry *)object;
    igModelViewMatrixAttr *mvm = (igModelViewMatrixAttr *)traversal->_attrStack->getTop(igModelViewMatrixAttr::getClassMeta());
    g_cartoonShader->appendGeometry(geometry, mvm);
    return IG_TRAVERSAL_CONTINUE;
}

/* Draws the children with the shade and outline textures, looked up by the generated texture coordinates: in one
 * pass where two texture stages fit it, else in two. */
void igCartoonShader::shade(igCommonTraversal *traversal)
{
    igTraversalFunction *saved[32];
    int i;
    if (_oTex == 0 || _sTex == 0) {
        return;
    }
    _oTex->setUnitID(0);
    if (_oTex->_texture->getImage(0)->_pz != 1) {
        return;
    }
    igImage *image = _oTex->_texture->getImage(0);
    if (image->_pfmt != IG_GFX_TEXTURE_FORMAT_A_8) {
        image->convert(IG_GFX_TEXTURE_FORMAT_A_8, image);
    }
    _oTex->_texture->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    _oTex->_texture->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    _sTex->_texture->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    _sTex->_texture->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    _sTex->_texture->setMagnificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    _oTex->_texture->setMinificationFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    _tcs0->setCoordIndex(_sTexCoordIndex);
    _tcs1->setCoordIndex(_oTexCoordIndex);
    igAttrStackManager *manager = traversal->_attrStack;
    igTraversalFunctionList *functions = igCommonTraversal::_getTraversalFunctions();
    igMetaObject *meta = igGeometry::getClassMeta();
    int count = meta->getDerivedTypeCount();
    for (i = 0; i < count; i++) {
        igMetaObject *geometryMeta = meta->getDerivedType(i);
        saved[i] = functions->get(igTraversal::getNodeHandle(geometryMeta));
        igTraversal::_setFunction(functions, geometryMeta, igCartoonTraverseGeometry);
    }
    g_cartoonShader = this;
    _mats->setCount(0);
    _geoms->setCount(0);
    igTraverseGroup(traversal, this);
    for (i = 0; i < count; i++) {
        igTraversal::_setFunction(functions, meta->getDerivedType(i), saved[i]);
    }
    traversal->_sorter->beginCompoundRenderPackage(false, false);
    generateTexCoords(traversal);
    if (traversal->_capabilityManager->getCapability(IG_GFX_CAPABILITY_MAX_TEXTURE_STAGES) >= 2) {
        if (g_cartoonOutlineTextureStateAttr == 0) {
            g_cartoonOutlineTextureStateAttr = igTextureStateAttr::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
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
        igTraverseGroup(traversal, this);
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
        igTraverseGroup(traversal, this);
        manager->fastPopOverride(_tcs0);
        manager->fastPopOverride(_sTex);
        manager->fastPushOverride(_oTex);
        manager->fastPushOverride(_tcs1);
        manager->fastPushOverride(g_cartoonOutlinePassAttr0);
        manager->fastPushOverride(g_cartoonOutlinePassAttr1);
        igTraverseGroup(traversal, this);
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
}
}
