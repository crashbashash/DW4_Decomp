namespace Gap {
namespace Sg {

igBlendFunctionAttr *igPlanarShadowShader::bf_blend;
igBlendFunctionAttr *igPlanarShadowShader::bf_black;
igBlendStateAttr *igPlanarShadowShader::blendEnable0;
igLightingStateAttr *igPlanarShadowShader::lightDisable0;
igTextureStateAttr *igPlanarShadowShader::textureDisable0;
igGeometryMaskAttr *igPlanarShadowShader::gm;
igAlphaStateAttr *igPlanarShadowShader::alphaDisable;
igStencilFunctionAttr *igPlanarShadowShader::sf;
igCullFaceAttr *igPlanarShadowShader::cullingDisable;

void igPlanarShadowShader::userConstruct(int flag)
{
    igNode::userConstruct(flag);
    if (igMetaObject_CountInstances(getMeta(), 1) == 0) {
        bf_blend = igBlendFunctionAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        bf_black = igBlendFunctionAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        bf_black->setSource(IG_GFX_BLENDING_FUNCTION_ZERO);
        bf_black->setDestination(IG_GFX_BLENDING_FUNCTION_ZERO);
        blendEnable0 = igBlendStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        blendEnable0->setState(true);
        lightDisable0 = igLightingStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        lightDisable0->setState(false);
        textureDisable0 = igTextureStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        textureDisable0->setState(false);
        alphaDisable = igAlphaStateAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        alphaDisable->setState(false);
        gm = igGeometryMaskAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        gm->_mask = 1;
        sf = igStencilFunctionAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        sf->setRefVal(1);
        sf->setFunc(IG_GFX_STENCIL_FUNCTION_EQUAL);
        sf->setOperations(IG_GFX_STENCIL_OPERATION_KEEP, IG_GFX_STENCIL_OPERATION_INCR, IG_GFX_STENCIL_OPERATION_INCR);
        cullingDisable = igCullFaceAttr::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        cullingDisable->setState(false);
    }
}

void igPlanarShadowShader::userDestruct()
{
    if (igMetaObject_CountInstances(getMeta(), 1) == 0) {
        igObject::release(bf_blend);
        igObject::release(bf_black);
        igObject::release(blendEnable0);
        igObject::release(lightDisable0);
        igObject::release(textureDisable0);
        igObject::release(alphaDisable);
        igObject::release(gm);
        igObject::release(sf);
        igObject::release(cullingDisable);
    }
    igGroup::userDestruct();
}

void igPlanarShadowShader::appendGeometry(igGeometry *geom, igModelViewMatrixAttr *mvm, igAttr *blend)
{
    _geoms->append(geom);
    _mats->append(mvm);
    _blendmats->append(blend);
}

/* Sets each light's model-view matrix to the projection onto the shadow plane: dot(plane, light) times the identity
 * less the outer product of the plane and the light, with the light a point (w 1) or a direction (w 0). */
void igPlanarShadowShader::computeProjectionMatrices(igCommonTraversal *ct) {
    for (int i = 0; i < _lights->getCount(); i++) {
        igVec4f light;
        if (_lights->get(i)->getType() == IG_GFX_LIGHT_TYPE_POINT) {
            const igVec3f &position = _lights->get(i)->_cachedPosition;
            light.set(position[0], position[1], position[2], 1.0f);
        } else {
            const igVec3f &direction = _lights->get(i)->_cachedDirection;
            light.set(-direction[0], -direction[1], -direction[2], 0.0f);
        }
        float dot = _shadowPlane[0] * light[0] + _shadowPlane[1] * light[1] + _shadowPlane[2] * light[2] + _shadowPlane[3] * light[3];
        igVec4f xProduct;
        igVec4f yProduct;
        igVec4f zProduct;
        igVec4f wProduct;
        xProduct.scale(light[0], _shadowPlane);
        yProduct.scale(light[1], _shadowPlane);
        zProduct.scale(light[2], _shadowPlane);
        wProduct.scale(light[3], _shadowPlane);
        float shadow[16];
        matrixRow(shadow, 0)[0] = dot - xProduct[0];
        matrixRow(shadow, 0)[1] = -yProduct[0];
        matrixRow(shadow, 0)[2] = -zProduct[0];
        matrixRow(shadow, 0)[3] = -wProduct[0];
        matrixRow(shadow, 1)[0] = -xProduct[1];
        matrixRow(shadow, 1)[1] = dot - yProduct[1];
        matrixRow(shadow, 1)[2] = -zProduct[1];
        matrixRow(shadow, 1)[3] = -wProduct[1];
        matrixRow(shadow, 2)[0] = -xProduct[2];
        matrixRow(shadow, 2)[1] = -yProduct[2];
        matrixRow(shadow, 2)[2] = dot - zProduct[2];
        matrixRow(shadow, 2)[3] = -wProduct[2];
        matrixRow(shadow, 3)[0] = -xProduct[3];
        matrixRow(shadow, 3)[1] = -yProduct[3];
        matrixRow(shadow, 3)[2] = -zProduct[3];
        matrixRow(shadow, 3)[3] = dot - wProduct[3];
        _mvmList->get(i)->setMatrix(*(igMatrix44f *)shadow);
    }
}

/* Draws the children once per lit light, flattened onto the plane in the shadow colour: the projection onto the plane is
 * put, in world space, in front of the projection matrix. */
void igPlanarShadowShader::shade(igCommonTraversal *ct)
{
    float shadow[16];
    igAttrStackManager *manager = ct->_attrStack;
    int i;
    _shadowColorAttr->set(_shadowColor);
    _stencilState->setState(_shadowUseStencil);
    manager->pushOverride(blendEnable0);
    manager->pushOverride(lightDisable0);
    manager->pushOverride(textureDisable0);
    manager->pushOverride(_shadowColorAttr);
    manager->pushOverride(alphaDisable);
    manager->pushOverride(gm);
    manager->pushOverride(_stencilState);
    manager->pushOverride(sf);
    manager->pushOverride(cullingDisable);
    if (_shadowUseBlend) {
        manager->pushOverride(bf_blend);
    } else {
        manager->pushOverride(bf_black);
    }
    computeProjectionMatrices(ct);
    for (i = 0; i < _lights->_count; i++) {
        if (manager->getLightState(_lights->get(i))) {
            igModelViewMatrixAttr *projection = _mvmList->get(i);
            igMatrix44f_Copy(shadow, ct->_viewMatInv.m);
            igMatrix44f_Multiply(shadow, shadow, projection->_m.m);
            igMatrix44f_Multiply(shadow, shadow, ct->_viewMat.m);
            igProjectionMatrixAttr *current = (igProjectionMatrixAttr *)manager->getTopOrDefault(igProjectionMatrixAttr::getClassMeta());
            igProjectionMatrixAttr *attr = ct->_projectionMatrixPool->allocate();
            igMatrix44f_Multiply(attr->_m.m, shadow, current->_m.m);
            manager->pushAttr(attr);
            igTraversal_TraverseChildren((::igTraversal *)ct, (::igNode *)this);
            manager->popAttr(attr);
        }
    }
    if (_shadowUseBlend) {
        manager->popOverride(bf_blend);
    } else {
        manager->popOverride(bf_black);
    }
    manager->popOverride(cullingDisable);
    manager->popOverride(sf);
    manager->popOverride(_stencilState);
    manager->popOverride(gm);
    manager->popOverride(alphaDisable);
    manager->popOverride(_shadowColorAttr);
    manager->popOverride(textureDisable0);
    manager->popOverride(lightDisable0);
    manager->popOverride(blendEnable0);
}
}
}

