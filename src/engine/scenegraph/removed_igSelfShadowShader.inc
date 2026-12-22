/* What the original's linker removed of classes whose other functions the game still has: their registration. See removed.inc.
 * The trace is the constructors and destructors of the pointers this class has, behind igTraversalFunctionList.
 * The names of its fields that igProjectiveShadowShader shares stand there too. */
namespace Gap {
namespace Sg {

igMetaObject *igSelfShadowShader::_Meta;

void *igSelfShadowShader::retrieveVTablePointer()
{
    igSelfShadowShader temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

__internalFunctionList *igSelfShadowShader::arkRegisterInternal()
{
    _libIGSg_Init();
    return igArkRegister(false, &_Meta, igGroup::arkRegisterInternal, igGroup::getClassMeta, getClassMetaSafe,
                         "igSelfShadowShader", sizeof(igSelfShadowShader), retrieveVTablePointer, &arkRegisterInitialize, 0, 0);
}

void igSelfShadowShader::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec3fMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_inited", "_lightPosition", "_lightDirection", "_cutoffAngle", "_zNear", "_zFar", "_upVector", "_shadowCasters", "_shadowReceivers", "_lightMVMAttr", "_lightProjAttr", "_viewToProjectedLightTextureMatrix", "_depthTextureMatrix", "_zBias", "_shadowColor", "_shadowTexW", "_shadowTexH", "_depthIndex", "_updateDepthMap", "_pShadowTexRD", "_pSetShadowTexRD", "_pShadowTex", "_pShadowTexBind0", "_pShadowTexBind1", "_pShadowTexBind2", "_shadowCopyBack", "_shadowCopyBackImage", "_shadowViewport", "_shadowColorPixelConstant", "_rampTexBind1", "_shadowEnvironmentColor", "_light", "_depthToAlphaMatrix", "_depthToAlphaMatrixBiased", "_shadowColorAttr", "_useOrthographic", "_top", "_bottom", "_right", "_left", "_shadowInnerViewport" };
    static igMetaField **enumStorage[] = { &k_inited, &k_lightPosition, &k_lightDirection, &k_cutoffAngle, &k_zNear, &k_zFar, &k_upVector, &k_shadowCasters, &k_shadowReceivers, &k_lightMVMAttr, &k_lightProjAttr, &k_viewToProjectedLightTextureMatrix, &k_depthTextureMatrix, &k_zBias, &k_shadowColor, &k_shadowTexW, &k_shadowTexH, &k_depthIndex, &k_updateDepthMap, &k_pShadowTexRD, &k_pSetShadowTexRD, &k_pShadowTex, &k_pShadowTexBind0, &k_pShadowTexBind1, &k_pShadowTexBind2, &k_shadowCopyBack, &k_shadowCopyBackImage, &k_shadowViewport, &k_shadowColorPixelConstant, &k_rampTexBind1, &k_shadowEnvironmentColor, &k_light, &k_depthToAlphaMatrix, &k_depthToAlphaMatrixBiased, &k_shadowColorAttr, &k_useOrthographic, &k_top, &k_bottom, &k_right, &k_left, &k_shadowInnerViewport };
    static int offsets[] = { 32, 36, 48, 60, 64, 68, 72, 84, 88, 92, 96, 100, 104, 108, 112, 128, 132, 136, 140, 144, 148, 152, 156, 160, 164, 168, 172, 176, 180, 184, 188, 192, 196, 200, 204, 208, 212, 216, 220, 224, 228 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 41);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igNodeList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igModelViewMatrixAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igProjectionMatrixAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igTextureMatrixAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igTextureMatrixAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_metaObject = igRenderDestinationAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_metaObject = igSetRenderDestinationAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 21);
        metaField->_metaObject = igTextureAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 22);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 23);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 24);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 25);
        metaField->_metaObject = igCopyRenderDestinationAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 26);
        metaField->_metaObject = igImage::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 27);
        metaField->_metaObject = igViewportAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 29);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 31);
        metaField->_metaObject = igLightAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 32);
        metaField->_metaObject = igTexGenMatrixAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 33);
        metaField->_metaObject = igTexGenMatrixAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 34);
        metaField->_metaObject = igColorAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 40);
        metaField->_metaObject = igViewportAttr::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
