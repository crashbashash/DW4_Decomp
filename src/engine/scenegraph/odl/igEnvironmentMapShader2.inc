namespace Gap {
namespace Sg {

igMetaObject *igEnvironmentMapShader2::_Meta;
igMetaField *igEnvironmentMapShader2::k_envMapTexture;
igMetaField *igEnvironmentMapShader2::k_diffuseTextureBind;
igMetaField *igEnvironmentMapShader2::k_diffuseTextureCoordIndex;
igMetaField *igEnvironmentMapShader2::k_reflectionAmount;
igMetaField *igEnvironmentMapShader2::k_isTransparent;
igMetaField *igEnvironmentMapShader2::k_glossMapTexture;
igMetaField *igEnvironmentMapShader2::k_glossTextureCoordIndex;
igMetaField *igEnvironmentMapShader2::k_configured;
igMetaField *igEnvironmentMapShader2::k_attrPushLists;
igMetaField *igEnvironmentMapShader2::k_attrPopLists;
igMetaField *igEnvironmentMapShader2::k_useRenderPackage;
igMetaField *igEnvironmentMapShader2::k_discardUnusedImages;
igMetaField *igEnvironmentMapShader2::k_envMapTextureBind;
igMetaField *igEnvironmentMapShader2::k_envMapCoordSource;
igMetaField *igEnvironmentMapShader2::k_envMapTextureFunc;
igMetaField *igEnvironmentMapShader2::k_diffuseCoordSource;
igMetaField *igEnvironmentMapShader2::k_diffuseTextureFunc;
igMetaField *igEnvironmentMapShader2::k_diffuseBlendState;
igMetaField *igEnvironmentMapShader2::k_glossMapTextureBind;
igMetaField *igEnvironmentMapShader2::k_glossMapCoordSource;
igMetaField *igEnvironmentMapShader2::k_glossMapTextureFunc;

igMetaObject *igEnvironmentMapShader2::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igEnvironmentMapShader2::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igEnvironmentMapShader2::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igTextureCubeAttr::arkRegister, igTextureBindAttr::arkRegister, igTextureAttr::arkRegister, igAttrListList::arkRegister, igTextureBindAttr::arkRegister, igTextureCoordSourceAttr::arkRegister, igTextureFunctionAttr::arkRegister, igBlendStateAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        true,
        &_Meta,
        igGroup::arkRegisterInternal,
        igGroup::getClassMeta,
        getClassMetaSafe,
        "igEnvironmentMapShader2",
        sizeof(igEnvironmentMapShader2),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igEnvironmentMapShader2::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igFloatMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_envMapTexture", "_diffuseTextureBind", "_diffuseTextureCoordIndex", "_reflectionAmount", "_isTransparent", "_glossMapTexture", "_glossTextureCoordIndex", "_configured", "_attrPushLists", "_attrPopLists", "_useRenderPackage", "_discardUnusedImages", "_envMapTextureBind", "_envMapCoordSource", "_envMapTextureFunc", "_diffuseCoordSource", "_diffuseTextureFunc", "_diffuseBlendState", "_glossMapTextureBind", "_glossMapCoordSource", "_glossMapTextureFunc" };
    static igMetaField **enumStorage[] = { &k_envMapTexture, &k_diffuseTextureBind, &k_diffuseTextureCoordIndex, &k_reflectionAmount, &k_isTransparent, &k_glossMapTexture, &k_glossTextureCoordIndex, &k_configured, &k_attrPushLists, &k_attrPopLists, &k_useRenderPackage, &k_discardUnusedImages, &k_envMapTextureBind, &k_envMapCoordSource, &k_envMapTextureFunc, &k_diffuseCoordSource, &k_diffuseTextureFunc, &k_diffuseBlendState, &k_glossMapTextureBind, &k_glossMapCoordSource, &k_glossMapTextureFunc };
    static int offsets[] = { 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 73, 76, 80, 84, 88, 92, 96, 100, 104, 108 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 21);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igTextureCubeAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
    }
    {
        igFloatMetaField *metaField = (igFloatMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1.0f);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igTextureAttr::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igAttrListList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igAttrListList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igTextureCoordSourceAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->_metaObject = igTextureFunctionAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_metaObject = igTextureCoordSourceAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_metaObject = igTextureFunctionAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igBlendStateAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = igTextureBindAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_metaObject = igTextureCoordSourceAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 20);
        metaField->_metaObject = igTextureFunctionAttr::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igPsx2EnvironmentMapShader::getClassMetaSafe;
}
}
}
