namespace Gap {
namespace Attrs {

extern "C" igMetaObject *g_igGeometryAttr2_metaObject;
igMetaObject *g_igGeometryAttr2_metaObject;

igMetaObject *igGeometryAttr::_Meta;
igMetaField *igGeometryAttr::k_vertexArray;
igMetaField *igGeometryAttr::k_indexArray;
igMetaField *igGeometryAttr::k_primType;
igMetaField *igGeometryAttr::k_numPrims;
igMetaField *igGeometryAttr::k_offset;
igMetaField *igGeometryAttr::k_primLengths;
igMetaField *igGeometryAttr::k_handle;
igMetaField *igGeometryAttr::k_dPds;
igMetaField *igGeometryAttr::k_dPdt;

/* The class is abstract; what comes of it is the platform's. */
igGeometryAttr *igGeometryAttr::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igGeometryAttr *)_Meta->createInstance(pool);
}

igMetaObject *igGeometryAttr::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igGeometryAttr::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void igGeometryAttr::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igGeometryAttr::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igVertexArray::arkRegister, igIndexArray::arkRegister, igUnsignedIntList::arkRegister, igVec3fList::arkRegister, 0 };

    _libIGAttrs_Init();
    return igArkRegister(
        true,
        &_Meta,
        igVisualAttribute::arkRegisterInternal,
        igVisualAttribute::getClassMeta,
        getClassMetaSafe,
        "igGeometryAttr",
        sizeof(igGeometryAttr),
        0,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igGeometryAttr::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_vertexArray", "_indexArray", "_primType", "_numPrims", "_offset", "_primLengths", "_handle", "_dPds", "_dPdt" };
    static igMetaField **enumStorage[] = { &k_vertexArray, &k_indexArray, &k_primType, &k_numPrims, &k_offset, &k_primLengths, &k_handle, &k_dPds, &k_dPdt };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igVertexArray::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igIndexArray::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = IG_GFX_DRAW_GetMetaEnum;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igUnsignedIntList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igVec3fList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    _Meta->_abstractProxy = igGeometryAttr1_5::getClassMetaSafe;
}
}
}
