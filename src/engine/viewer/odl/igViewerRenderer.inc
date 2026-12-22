namespace Gap {
namespace Viewer {

igMetaObject *igViewerRenderer::_Meta;
igMetaField *igViewerRenderer::k_parameters;
igMetaField *igViewerRenderer::k_backFaceCullingAttr;
igMetaField *igViewerRenderer::k_alphaTestAttr;
igMetaField *igViewerRenderer::k_shadeModelAttr;
igMetaField *igViewerRenderer::k_polygonModeAttr;
igMetaField *igViewerRenderer::k_lightingAttr;
igMetaField *igViewerRenderer::k_headlightAttr;
igMetaField *igViewerRenderer::k_headlightStateAttr;
igMetaField *igViewerRenderer::k_attrSet;
igMetaField *igViewerRenderer::k_attrSetOverride;
igMetaField *igViewerRenderer::k_headlightTransform;
igMetaField *igViewerRenderer::k_headlightSet;
igMetaField *igViewerRenderer::k_lightList;
igMetaField *igViewerRenderer::k_lightStateList;
igMetaField *igViewerRenderer::k_lightingState;
igMetaField *igViewerRenderer::k_lightTraversal;
igMetaField *igViewerRenderer::k_lightOutput;
igMetaField *igViewerRenderer::k_sceneTraversal;
igMetaField *igViewerRenderer::k_sceneOutput;
igMetaField *igViewerRenderer::k_disableExtension;
}
}

namespace Gap {
namespace Viewer {

igMetaObject *igViewerRenderer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igViewerRenderer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerRenderer::retrieveVTablePointer()
{
    igViewerRenderer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Viewer {

void igViewerRenderer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewerRenderer::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igViewerParameters::arkRegister, igCullFaceAttr::arkRegister, igAlphaStateAttr::arkRegister, igShadeModelAttr::arkRegister, igPolygonModeAttr::arkRegister, igLightingStateAttr::arkRegister, igLightAttr::arkRegister, igLightStateAttr::arkRegister, igAttrSet::arkRegister, igOverrideAttrSet::arkRegister, igTransform::arkRegister, igLightSet::arkRegister, igLightList::arkRegister, igLightStateAttrList::arkRegister, igCommonTraversal::arkRegister, igDisplayListAttr::arkRegister, igDisableExt::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igRenderer::arkRegisterInternal,
        igRenderer::getClassMeta,
        getClassMetaSafe,
        "igViewerRenderer",
        sizeof(igViewerRenderer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewerRenderer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_parameters", "_backFaceCullingAttr", "_alphaTestAttr", "_shadeModelAttr", "_polygonModeAttr", "_lightingAttr", "_headlightAttr", "_headlightStateAttr", "_attrSet", "_attrSetOverride", "_headlightTransform", "_headlightSet", "_lightList", "_lightStateList", "_lightingState", "_lightTraversal", "_lightOutput", "_sceneTraversal", "_sceneOutput", "_disableExtension" };
    static igMetaField **enumStorage[] = { &k_parameters, &k_backFaceCullingAttr, &k_alphaTestAttr, &k_shadeModelAttr, &k_polygonModeAttr, &k_lightingAttr, &k_headlightAttr, &k_headlightStateAttr, &k_attrSet, &k_attrSetOverride, &k_headlightTransform, &k_headlightSet, &k_lightList, &k_lightStateList, &k_lightingState, &k_lightTraversal, &k_lightOutput, &k_sceneTraversal, &k_sceneOutput, &k_disableExtension };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 76, 80, 84, 88 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 20);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igViewerParameters::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igCullFaceAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAlphaStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igShadeModelAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igPolygonModeAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igLightingStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igLightAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igLightStateAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igAttrSet::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igOverrideAttrSet::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igTransform::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igLightSet::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igLightList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igLightStateAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_metaObject = igCommonTraversal::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->_metaObject = igDisplayListAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igCommonTraversal::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 18);
        metaField->_metaObject = igDisplayListAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 19);
        metaField->_metaObject = igDisableExt::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

