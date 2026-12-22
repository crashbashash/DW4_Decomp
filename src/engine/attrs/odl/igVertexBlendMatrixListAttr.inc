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

igVertexBlendMatrixListAttr *igVertexBlendMatrixListAttr::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igVertexBlendMatrixListAttr *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igVertexBlendMatrixListAttr::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igVertexBlendMatrixListAttr::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Utils::igMatrixObjectList::arkRegister, 0 };

    AttrsLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Attrs::igVisualAttribute::arkRegisterInternal,
        Gap::Attrs::igVisualAttribute::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igVertexBlendMatrixListAttr",
        sizeof(igVertexBlendMatrixListAttr),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVertexBlendMatrixListAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Math::igMatrix44fMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igRawRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_matrixList", "_skeletonTransform", "_skeletonInverseTransform", "_matrixCache", "_isSkeletonTransformIdentity", "_isSkeletonTransformSet", "_currentMatrixCount" };
    static igMetaField **enumStorage[] = { &k_matrixList, &k_skeletonTransform, &k_skeletonInverseTransform, &k_matrixCache, &k_isSkeletonTransformIdentity, &k_isSkeletonTransformSet, &k_currentMatrixCount };
    static int offsets[] = { 24, 28, 92, 16, 12, 13, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Utils::igMatrixObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igRawRefMetaField *metaField = (igRawRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_persistent = 0;
        metaField->_isAlikeShallowMethod = 3;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 5);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
