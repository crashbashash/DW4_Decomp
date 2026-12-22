namespace Gap {
namespace Attrs {

igMetaObject *igPixelPipelineModeAttr::_Meta;
igMetaField *igPixelPipelineModeAttr::k_pipelineMode;

igPixelPipelineModeAttr *igPixelPipelineModeAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPixelPipelineModeAttr *)_Meta->createInstance(pool);
}

igMetaObject *igPixelPipelineModeAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPixelPipelineModeAttr::retrieveVTablePointer()
{
    igPixelPipelineModeAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igPixelPipelineModeAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPixelPipelineModeAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igPixelPipelineModeAttr",
        sizeof(igPixelPipelineModeAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPixelPipelineModeAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_pipelineMode" };
    static igMetaField **enumStorage[] = { &k_pipelineMode };
    static int offsets[] = { 12 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_PIXEL_PIPELINE_MODE_GetMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
