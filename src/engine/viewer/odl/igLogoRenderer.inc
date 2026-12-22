namespace Gap {
namespace Viewer {

igMetaObject *igLogoRenderer::_Meta;
igMetaField *igLogoRenderer::k_time;
igMetaField *igLogoRenderer::k_geometryAttr;
igMetaField *igLogoRenderer::k_colorAttr;
igMetaField *igLogoRenderer::k_attrList;

igLogoRenderer *igLogoRenderer::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igLogoRenderer *)_Meta->createInstance(pool);
}

igMetaObject *igLogoRenderer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igLogoRenderer::retrieveVTablePointer()
{
    igLogoRenderer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igLogoRenderer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igLogoRenderer::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igGeometryAttr::arkRegister, igColorAttr::arkRegister, igAttrList::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igRenderer::arkRegisterInternal,
        igRenderer::getClassMeta,
        getClassMetaSafe,
        "igLogoRenderer",
        sizeof(igLogoRenderer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igLogoRenderer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_time", "_geometryAttr", "_colorAttr", "_attrList" };
    static igMetaField **enumStorage[] = { &k_time, &k_geometryAttr, &k_colorAttr, &k_attrList };
    static int offsets[] = { 16, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igGeometryAttr::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igColorAttr::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

