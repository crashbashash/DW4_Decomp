namespace Gap {
namespace Attrs {

igMetaObject *igVertexBlendMatrixListAttr::_Meta;
igMetaField *igVertexBlendMatrixListAttr::k_matrixList;
igMetaField *igVertexBlendMatrixListAttr::k_skeletonTransform;
igMetaField *igVertexBlendMatrixListAttr::k_skeletonInverseTransform;
igMetaField *igVertexBlendMatrixListAttr::k_matrixCache;
igMetaField *igVertexBlendMatrixListAttr::k_isSkeletonTransformIdentity;
igMetaField *igVertexBlendMatrixListAttr::k_isSkeletonTransformSet;
igMetaField *igVertexBlendMatrixListAttr::k_currentMatrixCount;

igVertexBlendMatrixListAttr *igVertexBlendMatrixListAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVertexBlendMatrixListAttr *)_Meta->createInstance(pool);
}

igMetaObject *igVertexBlendMatrixListAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVertexBlendMatrixListAttr::retrieveVTablePointer()
{
    igVertexBlendMatrixListAttr temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVertexBlendMatrixListAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexBlendMatrixListAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igMatrixObjectList::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igVertexBlendMatrixListAttr",
        sizeof(igVertexBlendMatrixListAttr),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVertexBlendMatrixListAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_matrixList", "_skeletonTransform", "_skeletonInverseTransform", "_matrixCache", "_isSkeletonTransformIdentity", "_isSkeletonTransformSet", "_currentMatrixCount" };
    static igMetaField **enumStorage[] = { &k_matrixList, &k_skeletonTransform, &k_skeletonInverseTransform, &k_matrixCache, &k_isSkeletonTransformIdentity, &k_isSkeletonTransformSet, &k_currentMatrixCount };
    static int offsets[] = { 24, 28, 92, 16, 12, 13, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igMatrixObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_persistent = 0;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
