namespace Gap {
namespace Sg {

igMetaObject *igPlanarShadowShader::_Meta;
igMetaField *igPlanarShadowShader::k_lights;
igMetaField *igPlanarShadowShader::k_mvmList;
igMetaField *igPlanarShadowShader::k_shadowPlane;
igMetaField *igPlanarShadowShader::k_shadowColor;
igMetaField *igPlanarShadowShader::k_shadowUseBlend;
igMetaField *igPlanarShadowShader::k_shadowUseStencil;
igMetaField *igPlanarShadowShader::k_mats;
igMetaField *igPlanarShadowShader::k_geoms;
igMetaField *igPlanarShadowShader::k_blendmats;
igMetaField *igPlanarShadowShader::k_savedBounds;
igMetaField *igPlanarShadowShader::k_unused;
igMetaField *igPlanarShadowShader::k_shadowColorAttr;
igMetaField *igPlanarShadowShader::k_stencilState;

igMetaObject *igPlanarShadowShader::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPlanarShadowShader::retrieveVTablePointer()
{
    igPlanarShadowShader temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPlanarShadowShader::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPlanarShadowShader::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igLightList::arkRegister, igModelViewMatrixAttrList::arkRegister, igGeometryList::arkRegister, igAttrList::arkRegister, igVolume::arkRegister, igColorAttr::arkRegister, igStencilStateAttr::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igAttrSet::arkRegisterInternal,
        igAttrSet::getClassMeta,
        getClassMetaSafe,
        "igPlanarShadowShader",
        sizeof(igPlanarShadowShader),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPlanarShadowShader::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igVec4fMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_lights", "_mvmList", "_shadowPlane", "_shadowColor", "_shadowUseBlend", "_shadowUseStencil", "_mats", "_geoms", "_blendmats", "_savedBounds", "_unused", "_shadowColorAttr", "_stencilState" };
    static igMetaField **enumStorage[] = { &k_lights, &k_mvmList, &k_shadowPlane, &k_shadowColor, &k_shadowUseBlend, &k_shadowUseStencil, &k_mats, &k_geoms, &k_blendmats, &k_savedBounds, &k_unused, &k_shadowColorAttr, &k_stencilState };
    static int offsets[] = { 40, 44, 48, 64, 108, 109, 80, 84, 88, 92, 96, 100, 104 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 13);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igLightList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igModelViewMatrixAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(igVec4f(0.0f, 1.0f, 0.0f, 0.0f));
    }
    {
        igVec4fMetaField *metaField = (igVec4fMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(igVec4f(0.0f, 0.0f, 0.0f, 1.0f));
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igModelViewMatrixAttrList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igGeometryList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igVolume::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igVolume::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igColorAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igStencilStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
