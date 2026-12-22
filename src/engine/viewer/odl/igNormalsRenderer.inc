namespace Gap {
namespace Viewer {

igMetaObject *igNormalsRenderer::_Meta;
igMetaField *igNormalsRenderer::k_parameters;
igMetaField *igNormalsRenderer::k_attrList;
igMetaField *igNormalsRenderer::k_defaultAttrList;
igMetaField *igNormalsRenderer::k_modelViewAttr;
igMetaField *igNormalsRenderer::k_colorAttr;
igMetaField *igNormalsRenderer::k_normals;
igMetaField *igNormalsRenderer::k_invalidStoredNormals;
igMetaField *igNormalsRenderer::k_path;
igMetaField *igNormalsRenderer::k_draw;

igMetaObject *igNormalsRenderer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igNormalsRenderer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igNormalsRenderer::retrieveVTablePointer()
{
    igNormalsRenderer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igNormalsRenderer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igNormalsRenderer::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igViewerParameters::arkRegister, igAttrList::arkRegister, igModelViewMatrixAttr::arkRegister, igColorAttr::arkRegister, igGeometryAttrList::arkRegister, igGraphPath::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igRenderer::arkRegisterInternal,
        igRenderer::getClassMeta,
        getClassMetaSafe,
        "igNormalsRenderer",
        sizeof(igNormalsRenderer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igNormalsRenderer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_parameters", "_attrList", "_defaultAttrList", "_modelViewAttr", "_colorAttr", "_normals", "_invalidStoredNormals", "_path", "_draw" };
    static igMetaField **enumStorage[] = { &k_parameters, &k_attrList, &k_defaultAttrList, &k_modelViewAttr, &k_colorAttr, &k_normals, &k_invalidStoredNormals, &k_path, &k_draw };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igViewerParameters::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igModelViewMatrixAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igColorAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igGeometryAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igGraphPath::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

