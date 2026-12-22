namespace Gap {
namespace Sg {

igMetaObject *igProjectiveShadowShader::_Meta;
igMetaField *igProjectiveShadowShader::k_lightPos;
igMetaField *igProjectiveShadowShader::k_lightDir;
igMetaField *igProjectiveShadowShader::k_cutoff;
igMetaField *igProjectiveShadowShader::k_shadowCasters;
igMetaField *igProjectiveShadowShader::k_shadowReceivers;
igMetaField *igProjectiveShadowShader::k_shadowFactor;
igMetaField *igProjectiveShadowShader::k_shadowTexW;
igMetaField *igProjectiveShadowShader::k_shadowTexH;
igMetaField *igProjectiveShadowShader::k_shadowLightness;
igMetaField *igProjectiveShadowShader::k_viewToProjectedLightTextureMatrixpAttrList;
igMetaField *igProjectiveShadowShader::k_lightMVMAttr;
igMetaField *igProjectiveShadowShader::k_lightProjAttr;
igMetaField *igProjectiveShadowShader::k_blurMVMAttr;
igMetaField *igProjectiveShadowShader::k_blurProjAttr;
igMetaField *igProjectiveShadowShader::k_inited;
igMetaField *igProjectiveShadowShader::k_quadsGeom;
igMetaField *igProjectiveShadowShader::k_unused;
igMetaField *igProjectiveShadowShader::k_shadowColor;
igMetaField *igProjectiveShadowShader::k_blurState;
igMetaField *igProjectiveShadowShader::k_zNear;
igMetaField *igProjectiveShadowShader::k_zFar;
igMetaField *igProjectiveShadowShader::k_upVector;
igMetaField *igProjectiveShadowShader::k_viewToProjectedLightTextureMatrix;
igMetaField *igProjectiveShadowShader::k_drawReceiver;
igMetaField *igProjectiveShadowShader::k_updateShadowMap;
igMetaField *igProjectiveShadowShader::k_pShadowTexRD;
igMetaField *igProjectiveShadowShader::k_pSetShadowTexRD;
igMetaField *igProjectiveShadowShader::k_pShadowTex;
igMetaField *igProjectiveShadowShader::k_pShadowTexBind;
igMetaField *igProjectiveShadowShader::k_pBlurTexRD;
igMetaField *igProjectiveShadowShader::k_pSetBlurTexRD;
igMetaField *igProjectiveShadowShader::k_pBlurTex;
igMetaField *igProjectiveShadowShader::k_pBlurTexBind;
igMetaField *igProjectiveShadowShader::k_shadowCopyBack;
igMetaField *igProjectiveShadowShader::k_shadowCopyBackImage;
igMetaField *igProjectiveShadowShader::k_shadowViewport;
igMetaField *igProjectiveShadowShader::k_shadowInnerViewport;
igMetaField *igProjectiveShadowShader::k_light;
igMetaField *igProjectiveShadowShader::k_pShadowTexBind1;
igMetaField *igProjectiveShadowShader::k_useOrthographic;
igMetaField *igProjectiveShadowShader::k_top;
igMetaField *igProjectiveShadowShader::k_bottom;
igMetaField *igProjectiveShadowShader::k_right;
igMetaField *igProjectiveShadowShader::k_left;
igMetaField *igProjectiveShadowShader::k_unloadShadowTexRD;
igMetaField *igProjectiveShadowShader::k_unloadBlurTexRD;
igMetaField *igProjectiveShadowShader::k_releaseRenderDestinationAfterDraw;
igMetaField *igProjectiveShadowShader::k_useShadowFactor;

igMetaObject *igProjectiveShadowShader::getClassTypeLazy() {
    if (_Meta == 0) {
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    }
    return _Meta;
}

igMetaObject *igProjectiveShadowShader::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igProjectiveShadowShader::retrieveVTablePointer()
{
    igProjectiveShadowShader temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igProjectiveShadowShader::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igProjectiveShadowShader::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNodeList::arkRegister, igNonRefCountedAttrList::arkRegister, igModelViewMatrixAttr::arkRegister, igProjectionMatrixAttr::arkRegister, igGeometry::arkRegister, igGeometryAttr::arkRegister, igColorAttr::arkRegister, igTextureMatrixAttr::arkRegister, igRenderDestinationAttr::arkRegister, igSetRenderDestinationAttr::arkRegister, igTextureAttr::arkRegister, igTextureBindAttr::arkRegister, igCopyRenderDestinationAttr::arkRegister, igImage::arkRegister, igViewportAttr::arkRegister, igLightAttr::arkRegister, igTextureUnloadAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igProjectiveShadowShader",
        sizeof(igProjectiveShadowShader),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igProjectiveShadowShader::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_lightPos", "_lightDir", "_cutoff", "_shadowCasters", "_shadowReceivers", "_shadowFactor", "_shadowTexW", "_shadowTexH", "_shadowLightness", "_viewToProjectedLightTextureMatrixpAttrList", "_lightMVMAttr", "_lightProjAttr", "_blurMVMAttr", "_blurProjAttr", "_inited", "_quadsGeom", "_unused", "_shadowColor", "_blurState", "_zNear", "_zFar", "_upVector", "_viewToProjectedLightTextureMatrix", "_drawReceiver", "_updateShadowMap", "_pShadowTexRD", "_pSetShadowTexRD", "_pShadowTex", "_pShadowTexBind", "_pBlurTexRD", "_pSetBlurTexRD", "_pBlurTex", "_pBlurTexBind", "_shadowCopyBack", "_shadowCopyBackImage", "_shadowViewport", "_shadowInnerViewport", "_light", "_pShadowTexBind1", "_useOrthographic", "_top", "_bottom", "_right", "_left", "_unloadShadowTexRD", "_unloadBlurTexRD", "_releaseRenderDestinationAfterDraw", "_useShadowFactor" };
    static igMetaField **enumStorage[] = { &k_lightPos, &k_lightDir, &k_cutoff, &k_shadowCasters, &k_shadowReceivers, &k_shadowFactor, &k_shadowTexW, &k_shadowTexH, &k_shadowLightness, &k_viewToProjectedLightTextureMatrixpAttrList, &k_lightMVMAttr, &k_lightProjAttr, &k_blurMVMAttr, &k_blurProjAttr, &k_inited, &k_quadsGeom, &k_unused, &k_shadowColor, &k_blurState, &k_zNear, &k_zFar, &k_upVector, &k_viewToProjectedLightTextureMatrix, &k_drawReceiver, &k_updateShadowMap, &k_pShadowTexRD, &k_pSetShadowTexRD, &k_pShadowTex, &k_pShadowTexBind, &k_pBlurTexRD, &k_pSetBlurTexRD, &k_pBlurTex, &k_pBlurTexBind, &k_shadowCopyBack, &k_shadowCopyBackImage, &k_shadowViewport, &k_shadowInnerViewport, &k_light, &k_pShadowTexBind1, &k_useOrthographic, &k_top, &k_bottom, &k_right, &k_left, &k_unloadShadowTexRD, &k_unloadBlurTexRD, &k_releaseRenderDestinationAfterDraw, &k_useShadowFactor };
    static int offsets[] = { 32, 44, 56, 60, 64, 68, 72, 76, 80, 84, 88, 92, 96, 100, 104, 108, 112, 116, 120, 124, 128, 132, 144, 148, 149, 152, 156, 160, 164, 168, 172, 176, 180, 184, 188, 192, 196, 200, 204, 208, 212, 216, 220, 224, 228, 232, 236, 237 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 48);
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igVec3f(0.0f, 4.0f, 0.0f));
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(igVec3f(0.0f, -1.0f, 0.0f));
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(30.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(0.30000001192092896f);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(128);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(128);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->setDefault(0.5f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igNonRefCountedAttrList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igModelViewMatrixAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igProjectionMatrixAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igModelViewMatrixAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igProjectionMatrixAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->setDefault(0);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_metaObject = igGeometry::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_metaObject = igGeometryAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igColorAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->setDefault(1);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->setDefault(0.10000000149011612f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->setDefault(1000.0f);
    }
    {
        igVec3fMetaField *metaField = (igVec3fMetaField *)metaObject->getIndexedMetaField(start + 21);
        metaField->setDefault(igVec3f(1.0f, 0.0f, 0.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 22);
        metaField->_metaObject = igTextureMatrixAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 23);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 24);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 25);
        metaField->_metaObject = igRenderDestinationAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 26);
        metaField->_metaObject = igSetRenderDestinationAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 27);
        metaField->_metaObject = igTextureAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 28);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 29);
        metaField->_metaObject = igRenderDestinationAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 30);
        metaField->_metaObject = igSetRenderDestinationAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 31);
        metaField->_metaObject = igTextureAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 32);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 33);
        metaField->_metaObject = igCopyRenderDestinationAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 34);
        metaField->_metaObject = igImage::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 35);
        metaField->_metaObject = igViewportAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 36);
        metaField->_metaObject = igViewportAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 37);
        metaField->_metaObject = igLightAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 38);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 40);
        metaField->setDefault(5.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 41);
        metaField->setDefault(-5.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 42);
        metaField->setDefault(5.0f);
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 43);
        metaField->setDefault(-5.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 44);
        metaField->_metaObject = igTextureUnloadAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 45);
        metaField->_metaObject = igTextureUnloadAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 47);
        metaField->setDefault(1);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
