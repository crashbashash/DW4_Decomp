namespace Gap {
namespace Sg {

void igPsx2EnvironmentMapShader::userConstruct(int flag)
{
    igEnvironmentMapShader2::userConstruct(flag);
}

void igPsx2EnvironmentMapShader::userDestruct()
{
    if (igMetaObject_CountInstances(getMeta(), 1) == 0)
        destroyStaticAttrs();
    igEnvironmentMapShader2::userDestruct();
}

void igPsx2EnvironmentMapShader::initStaticAttrs(igCapabilityManager *capabilityManager)
{
    igEnvironmentMapShader2::initStaticAttrs(capabilityManager);
    if (g_envMapMatrixOptStateAttr == 0) {
        g_envMapMatrixOptStateAttr = igMatrixOptStateAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapMatrixOptStateAttr->setState(false);
        g_envMapTextureMatrixStateAttr = igTextureMatrixStateAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapTextureMatrixStateAttr->setState(false);
        g_envMapTextureMatrixStateAttr->setUnitID(0);
    }
    if (g_envMapBlendZeroSrcAlphaUnit1 == 0) {
        g_envMapBlendZeroSrcAlphaUnit1 = igBlendFunctionAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapBlendZeroSrcAlphaUnit1->setUnitID(1);
        g_envMapBlendZeroSrcAlphaUnit1->setSource(IG_GFX_BLENDING_FUNCTION_ZERO);
        g_envMapBlendZeroSrcAlphaUnit1->setDestination(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
    }
    if (g_envMapPixelPipelineModeAttr == 0) {
        g_envMapPixelPipelineModeAttr = igPixelPipelineModeAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapPixelPipelineModeAttr->setPipelineMode(IG_GFX_PIXEL_PIPELINE_MODE_PSX2_MULTISTAGE);
    }
    if (g_envMapTextureUnit1On == 0) {
        g_envMapTextureUnit1On = igTextureStateAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapTextureUnit1On->setState(true);
        g_envMapTextureUnit1On->setUnitID(1);
    }
    if (g_envMapTextureUnit2On == 0) {
        g_envMapTextureUnit2On = igTextureStateAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapTextureUnit2On->setState(true);
        g_envMapTextureUnit2On->setUnitID(2);
    }
    if (g_envMapTextureUnit1Off == 0) {
        g_envMapTextureUnit1Off = igTextureStateAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapTextureUnit1Off->setState(false);
        g_envMapTextureUnit1Off->setUnitID(1);
    }
    if (g_envMapTextureUnit2Off == 0) {
        g_envMapTextureUnit2Off = igTextureStateAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapTextureUnit2Off->setState(false);
        g_envMapTextureUnit2Off->setUnitID(2);
    }
    if (g_envMapBlendOneOneUnit1 == 0) {
        g_envMapBlendOneOneUnit1 = igBlendFunctionAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapBlendOneOneUnit1->setUnitID(1);
        g_envMapBlendOneOneUnit1->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
        g_envMapBlendOneOneUnit1->setDestination(IG_GFX_BLENDING_FUNCTION_ONE);
    }
    if (g_envMapBlendOneOneUnit2 == 0) {
        g_envMapBlendOneOneUnit2 = igBlendFunctionAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapBlendOneOneUnit2->setUnitID(2);
        g_envMapBlendOneOneUnit2->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
        g_envMapBlendOneOneUnit2->setDestination(IG_GFX_BLENDING_FUNCTION_ONE);
    }
    if (g_envMapColorMaskAttr == 0) {
        g_envMapColorMaskAttr = igColorMaskAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
        g_envMapColorMaskAttr->setMask(false, false, false, true);
    }
}

void igPsx2EnvironmentMapShader::destroyStaticAttrs() {
    g_envMapMatrixOptStateAttr.clear();
    g_envMapTextureMatrixStateAttr.clear();
    g_envMapTextureUnit1On.clear();
    g_envMapTextureUnit2On.clear();
    g_envMapTextureUnit1Off.clear();
    g_envMapTextureUnit2Off.clear();
    g_envMapBlendOneOneUnit1.clear();
    g_envMapBlendOneOneUnit2.clear();
    g_envMapColorMaskAttr.clear();
    g_envMapPixelPipelineModeAttr.clear();
    g_envMapBlendZeroSrcAlphaUnit1.clear();
    igEnvironmentMapShader2::destroyStaticAttrs();
}

void igPsx2EnvironmentMapShader::initAttrs(igCapabilityManager *capabilityManager)
{
    igEnvironmentMapShader2::initAttrs(capabilityManager);
    _envMapTexture->setApplyType(igTextureCubeAttr::SPHERE_MAP);
    if (!_envMapTexture->doesSphereMapExist()) {
        igCreateSphereMap(_envMapTexture);
    }
    if (_glossMapTexture != 0 && _glossMapTexture->getImage(0) != 0 && _glossMapTexture->getImage(0)->getPixelFormat() == IG_GFX_TEXTURE_FORMAT_L_8) {
        _glossMapTexture->getImage(0)->setPixelFormat(IG_GFX_TEXTURE_FORMAT_A_8);
    }
    if (_discardUnusedImages) {
        _envMapTexture->releaseImage(igTextureCubeAttr::CUBE_MAP);
    }
    _envMapCoordSource->setMode(IG_GFX_TEXTURE_COORD_SOURCE_SPHERE_MAP);
    _envMapTexGenMatrix = igTexGenMatrixAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _envMapBlendFunc = igBlendFunctionAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
    _envMapBlendFunc->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
    _envMapBlendFunc->setDestination(IG_GFX_BLENDING_FUNCTION_ONE);
    _multiPassEnable = igMultiPassStateAttr::_instantiateRefFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem));
}

void igPsx2EnvironmentMapShader::destroyAttrs() {
    igEnvironmentMapShader2::destroyAttrs();
    _envMapBlendFunc.clear();
    _envMapTexGenMatrix.clear();
    _multiPassEnable.clear();
}

/* The sphere map's texture matrix: the inverse view without its translation. */
void igPsx2EnvironmentMapShader::update(igCommonTraversal *ct)
{
    static igVec4f origin(0.0f, 0.0f, 0.0f, 1.0f);
    float matrix[16];
    igMatrix44f_Copy(matrix, ct->_viewMatInv.m);
    float *row = &matrix[12];
    row[0] = origin[0];
    row[1] = origin[1];
    row[2] = origin[2];
    row[3] = origin[3];
    _envMapTexGenMatrix->setMatrix((const igMatrix44f &)matrix);
}

void igPsx2EnvironmentMapShader::configure(igCapabilityManager *capabilityManager)
{
    destroyAttrs();
    _configured = true;
    if (_envMapTexture != 0) {
        initStaticAttrs(capabilityManager);
        initAttrs(capabilityManager);
        _useRenderPackage = true;
        int stages = capabilityManager->getCapability((IG_GFX_CAPABILITY)22);
        if (!_isTransparent && stages > 2 && _glossMapTexture != 0) {
            configureGlossMultiStage(capabilityManager);
            return;
        }
        if (_glossMapTexture != 0) {
            configureGlossMultiPass(capabilityManager);
            return;
        }
        if (!_isTransparent && stages > 1) {
            configureMultiStage(capabilityManager);
            return;
        }
        configureMultiPass(capabilityManager);
    }
}

/* Draws the diffuse and the environment map in one pass of two texture stages. */
void igPsx2EnvironmentMapShader::configureMultiStage(igCapabilityManager *capabilityManager)
{
    igSmartPointer<igAttrList> pushList(igAttrList::_instantiateFromPool(getMemoryPool()));
    igSmartPointer<igAttrList> popList(igAttrList::_instantiateFromPool(getMemoryPool()));
    _attrPushLists->append(pushList);
    _attrPopLists->append(popList);
    _multiPassEnable->setNumPasses(2);
    pushList->append(_multiPassEnable);
    popList->append(_multiPassEnable);
    pushList->append(g_envMapPixelPipelineModeAttr);
    popList->append(g_envMapPixelPipelineModeAttr);
    pushList->append(_envMapTexGenMatrix);
    popList->append(_envMapTexGenMatrix);
    pushList->append(_blendingEnable);
    popList->append(_blendingEnable);
    pushList->append(_envMapCoordSource);
    popList->append(_envMapCoordSource);
    pushList->append(g_envMapTextureMatrixStateAttr);
    popList->append(g_envMapTextureMatrixStateAttr);
    pushList->append(_envMapTextureBind);
    popList->append(_envMapTextureBind);
    _envMapTextureFunc->setMode(0);
    pushList->append(_envMapTextureFunc);
    popList->append(_envMapTextureFunc);
    float amount = _reflectionAmount;
    if (amount != 1.0f) {
        if (!(amount <= 1.0f) || amount < 0.0f) {
            _reflectionAmount = 1.0f;
        }
        _envMapBlendFunc->setSource((IG_GFX_BLENDING_FUNCTION)11);
        _envMapBlendFunc->_blendConstant = (unsigned char)(unsigned int)(128.0f * _reflectionAmount);
    } else {
        _envMapBlendFunc->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
    }
    _envMapBlendFunc->setDestination(IG_GFX_BLENDING_FUNCTION_ZERO);
    pushList->append(_envMapBlendFunc);
    popList->append(_envMapBlendFunc);
    pushList->append(g_envMapBlendOneOneUnit1);
    popList->append(g_envMapBlendOneOneUnit1);
    pushList->append(_texEnableStage0);
    popList->append(_texEnableStage0);
    if (_diffuseTextureBind != 0) {
        pushList->append(g_envMapTextureUnit1On);
        popList->append(g_envMapTextureUnit1On);
        igSmartPointer<igTextureBindAttr> textureBind(igTextureBindAttr::_instantiateFromPool(getMemoryPool()));
        textureBind->setUnitID(1);
        textureBind->setTexture(_diffuseTextureBind->getTexture());
        pushList->append(textureBind);
        popList->append(textureBind);
        _diffuseTextureFunc->setUnitID(1);
        _diffuseCoordSource->setUnitID(1);
        pushList->append(_diffuseTextureFunc);
        popList->append(_diffuseTextureFunc);
        pushList->append(_diffuseCoordSource);
        popList->append(_diffuseCoordSource);
    } else {
        pushList->append(g_envMapTextureUnit1Off);
        popList->append(g_envMapTextureUnit1Off);
    }
}

/* Draws the diffuse map in one pass and adds the environment map in another. */
void igPsx2EnvironmentMapShader::configureMultiPass(igCapabilityManager *capabilityManager)
{
    igSmartPointer<igAttrList> pushList(igAttrList::_instantiateFromPool(getMemoryPool()));
    igSmartPointer<igAttrList> popList(igAttrList::_instantiateFromPool(getMemoryPool()));
    _attrPushLists->append(pushList);
    _attrPopLists->append(popList);
    igSmartPointer<igAttrList> pushEnvMap(igAttrList::_instantiateFromPool(getMemoryPool()));
    igSmartPointer<igAttrList> popEnvMap(igAttrList::_instantiateFromPool(getMemoryPool()));
    _attrPushLists->append(pushEnvMap);
    _attrPopLists->append(popEnvMap);
    pushList->append(g_envMapMatrixOptStateAttr);
    popEnvMap->append(g_envMapMatrixOptStateAttr);
    if (_diffuseTextureBind != 0) {
        pushList->append(_texEnableStage0);
        popEnvMap->append(_texEnableStage0);
        pushList->append(_diffuseTextureBind);
        popList->append(_diffuseTextureBind);
        pushList->append(_diffuseTextureFunc);
        popList->append(_diffuseTextureFunc);
        pushList->append(_diffuseBlendState);
        popList->append(_diffuseBlendState);
        pushList->append(_diffuseCoordSource);
        popList->append(_diffuseCoordSource);
    } else {
        pushEnvMap->append(_texEnableStage0);
        popEnvMap->append(_texEnableStage0);
    }
    pushEnvMap->append(_envMapTexGenMatrix);
    popEnvMap->append(_envMapTexGenMatrix);
    pushEnvMap->append(_blendingEnable);
    popEnvMap->append(_blendingEnable);
    float amount = _reflectionAmount;
    if (amount != 1.0f) {
        if (!(amount <= 1.0f) || amount < 0.0f) {
            _reflectionAmount = 1.0f;
        }
        _envMapBlendFunc->setSource((IG_GFX_BLENDING_FUNCTION)11);
        _envMapBlendFunc->_blendConstant = (unsigned char)(unsigned int)(128.0f * _reflectionAmount);
    }
    pushEnvMap->append(_envMapBlendFunc);
    popEnvMap->append(_envMapBlendFunc);
    pushEnvMap->append(_envMapCoordSource);
    popEnvMap->append(_envMapCoordSource);
    pushEnvMap->append(g_envMapTextureMatrixStateAttr);
    popEnvMap->append(g_envMapTextureMatrixStateAttr);
    pushEnvMap->append(_envMapTextureBind);
    popEnvMap->append(_envMapTextureBind);
    _envMapTextureFunc->setMode(0);
    pushEnvMap->append(_envMapTextureFunc);
    popEnvMap->append(_envMapTextureFunc);
}

/* Draws the diffuse map, the gloss map into the frame buffer's alpha and the environment map scaled by it, in
 * three passes. */
void igPsx2EnvironmentMapShader::configureGlossMultiPass(igCapabilityManager *capabilityManager)
{
    igSmartPointer<igAttrList> pushDiffuse(igAttrList::_instantiateFromPool(getMemoryPool()));
    igSmartPointer<igAttrList> popDiffuse(igAttrList::_instantiateFromPool(getMemoryPool()));
    _attrPushLists->append(pushDiffuse);
    _attrPopLists->append(popDiffuse);
    igSmartPointer<igAttrList> pushGloss(igAttrList::_instantiateFromPool(getMemoryPool()));
    igSmartPointer<igAttrList> popGloss(igAttrList::_instantiateFromPool(getMemoryPool()));
    _attrPushLists->append(pushGloss);
    _attrPopLists->append(popGloss);
    igSmartPointer<igAttrList> pushEnvMap(igAttrList::_instantiateFromPool(getMemoryPool()));
    igSmartPointer<igAttrList> popEnvMap(igAttrList::_instantiateFromPool(getMemoryPool()));
    _attrPushLists->append(pushEnvMap);
    _attrPopLists->append(popEnvMap);
    pushDiffuse->append(g_envMapMatrixOptStateAttr);
    popEnvMap->append(g_envMapMatrixOptStateAttr);
    if (_diffuseTextureBind != 0) {
        pushDiffuse->append(_texEnableStage0);
        popEnvMap->append(_texEnableStage0);
        pushDiffuse->append(_diffuseTextureBind);
        popDiffuse->append(_diffuseTextureBind);
        pushDiffuse->append(_diffuseTextureFunc);
        popDiffuse->append(_diffuseTextureFunc);
        pushDiffuse->append(_diffuseBlendState);
        popDiffuse->append(_diffuseBlendState);
        pushDiffuse->append(_diffuseCoordSource);
        popDiffuse->append(_diffuseCoordSource);
    } else {
        pushGloss->append(_texEnableStage0);
        popEnvMap->append(_texEnableStage0);
    }
    _envMapTextureFunc->setMode(0);
    pushGloss->append(_envMapTextureFunc);
    popEnvMap->append(_envMapTextureFunc);
    pushGloss->append(_blendingDisable);
    popGloss->append(_blendingDisable);
    pushGloss->append(_glossMapCoordSource);
    popGloss->append(_glossMapCoordSource);
    pushGloss->append(_glossMapTextureBind);
    popGloss->append(_glossMapTextureBind);
    pushGloss->append(g_envMapColorMaskAttr);
    popGloss->append(g_envMapColorMaskAttr);
    pushGloss->append(_alphaTestDisable);
    popGloss->append(_alphaTestDisable);
    pushEnvMap->append(_envMapTexGenMatrix);
    popEnvMap->append(_envMapTexGenMatrix);
    pushEnvMap->append(_blendingEnable);
    popEnvMap->append(_blendingEnable);
    _envMapBlendFunc->setSource(IG_GFX_BLENDING_FUNCTION_DESTINATION_ALPHA);
    pushEnvMap->append(_envMapBlendFunc);
    popEnvMap->append(_envMapBlendFunc);
    pushEnvMap->append(_envMapCoordSource);
    popEnvMap->append(_envMapCoordSource);
    pushEnvMap->append(g_envMapTextureMatrixStateAttr);
    popEnvMap->append(g_envMapTextureMatrixStateAttr);
    pushEnvMap->append(_envMapTextureBind);
    popEnvMap->append(_envMapTextureBind);
}

/* Draws the environment map, the gloss map and the diffuse map in one pass of three texture stages. */
void igPsx2EnvironmentMapShader::configureGlossMultiStage(igCapabilityManager *capabilityManager)
{
    if (_glossMapCoordSource == _diffuseCoordSource) {
        _glossMapCoordSource = igSmartPointer<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::_instantiateFromPool(getMemoryPool()));
        _glossMapCoordSource->setMode(IG_GFX_TEXTURE_COORD_SOURCE_VERTEX);
        _glossMapCoordSource->setTexCoordIndex(_glossTextureCoordIndex);
    }
    igSmartPointer<igAttrList> pushList(igAttrList::_instantiateFromPool(getMemoryPool()));
    igSmartPointer<igAttrList> popList(igAttrList::_instantiateFromPool(getMemoryPool()));
    _attrPushLists->append(pushList);
    _attrPopLists->append(popList);
    _multiPassEnable->setNumPasses(3);
    pushList->append(_multiPassEnable);
    popList->append(_multiPassEnable);
    pushList->append(g_envMapPixelPipelineModeAttr);
    popList->append(g_envMapPixelPipelineModeAttr);
    pushList->append(_blendingEnable);
    popList->append(_blendingEnable);
    pushList->append(_envMapTexGenMatrix);
    popList->append(_envMapTexGenMatrix);
    pushList->append(_texEnableStage0);
    popList->append(_texEnableStage0);
    pushList->append(_envMapCoordSource);
    popList->append(_envMapCoordSource);
    pushList->append(g_envMapTextureMatrixStateAttr);
    popList->append(g_envMapTextureMatrixStateAttr);
    pushList->append(_envMapTextureBind);
    popList->append(_envMapTextureBind);
    _envMapTextureFunc->setMode(0);
    pushList->append(_envMapTextureFunc);
    popList->append(_envMapTextureFunc);
    _envMapBlendFunc->setSource(IG_GFX_BLENDING_FUNCTION_ONE);
    _envMapBlendFunc->setDestination(IG_GFX_BLENDING_FUNCTION_ZERO);
    pushList->append(_envMapBlendFunc);
    popList->append(_envMapBlendFunc);
    pushList->append(_alphaTestDisable);
    popList->append(_alphaTestDisable);
    _glossMapCoordSource->setUnitID(1);
    pushList->append(_glossMapCoordSource);
    popList->append(_glossMapCoordSource);
    _glossMapTextureBind->setUnitID(1);
    pushList->append(_glossMapTextureBind);
    popList->append(_glossMapTextureBind);
    pushList->append(g_envMapTextureUnit1On);
    popList->append(g_envMapTextureUnit1On);
    _glossMapTextureFunc->setUnitID(1);
    _glossMapTextureFunc->setMode(0);
    pushList->append(_glossMapTextureFunc);
    popList->append(_glossMapTextureFunc);
    pushList->append(g_envMapBlendZeroSrcAlphaUnit1);
    popList->append(g_envMapBlendZeroSrcAlphaUnit1);
    pushList->append(g_envMapBlendOneOneUnit2);
    popList->append(g_envMapBlendOneOneUnit2);
    if (_diffuseTextureBind != 0) {
        pushList->append(g_envMapTextureUnit2On);
        popList->append(g_envMapTextureUnit2On);
        igSmartPointer<igTextureBindAttr> textureBind(igTextureBindAttr::_instantiateFromPool(getMemoryPool()));
        textureBind->setUnitID(2);
        textureBind->setTexture(_diffuseTextureBind->getTexture());
        pushList->append(textureBind);
        popList->append(textureBind);
        _diffuseTextureFunc->setUnitID(2);
        _diffuseCoordSource->setUnitID(2);
        pushList->append(_diffuseTextureFunc);
        popList->append(_diffuseTextureFunc);
        pushList->append(_diffuseCoordSource);
        popList->append(_diffuseCoordSource);
    } else {
        pushList->append(g_envMapTextureUnit2Off);
        popList->append(g_envMapTextureUnit2Off);
    }
}

void igPsx2EnvironmentMapShader::setRenderPackageState(bool enable)
{
}
}
}
