namespace Gap {
namespace Attrs {

igMetaObject *igVertexBlendMatrixAttr::_Meta;
igMetaField *igVertexBlendMatrixAttr::k_m;
igMetaField *igVertexBlendMatrixAttr::k_blendMatID;

igVertexBlendMatrixAttr *igVertexBlendMatrixAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVertexBlendMatrixAttr *)_Meta->createInstance(pool);
}

igMetaObject *igVertexBlendMatrixAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVertexBlendMatrixAttr::retrieveVTablePointer()
{
    igVertexBlendMatrixAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVertexBlendMatrixAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexBlendMatrixAttr::arkRegisterInternal()
{
    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igVertexBlendMatrixAttr",
        sizeof(igVertexBlendMatrixAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igVertexBlendMatrixAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igUnsignedShortMetaField::_instantiateFromPool };
    static const char *names[] = { "_m", "_blendMatID" };
    static igMetaField **enumStorage[] = { &k_m, &k_blendMatID };
    static int offsets[] = { 12, 76 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igMatrix44fMetaField *metaField = (igMatrix44fMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(igMatrix44f(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f),
                                          igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    {
        igUnsignedShortMetaField *metaField = (igUnsignedShortMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_invarianceFunction = igVertexBlendMatrixAttr::synchronizeCachedUnitID;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
