namespace Gap {
namespace Gfx {

igMetaObject *igVertexData::_Meta;
igMetaField *igVertexData::k_data;
igMetaField *igVertexData::k_componentType;
igMetaField *igVertexData::k_componentIndex;
igMetaField *igVertexData::k_componentSize;
igMetaField *igVertexData::k_userID;
igMetaField *igVertexData::k_componentFraction;
}
}

static const char *g_igVertexData_vertexComponentTypeNames[] = {
    "IG_VERTEX_COMPONENT_NONE", "IG_VERTEX_COMPONENT_POSITION", "IG_VERTEX_COMPONENT_COLOR", "IG_VERTEX_COMPONENT_NORMAL",
    "IG_VERTEX_COMPONENT_TEXCOORD", "IG_VERTEX_COMPONENT_WEIGHT", "IG_VERTEX_COMPONENT_INDEX", "IG_VERTEX_COMPONENT_BINORMAL",
    "IG_VERTEX_COMPONENT_TANGENT", "IG_VERTEX_COMPONENT_SIZE", "IG_VERTEX_COMPONENT_CUSTOM",
};

static int g_igVertexData_vertexComponentTypeValues[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 0xa,
};

namespace Gap {
namespace Gfx {

igMetaEnum *igVertexData::IG_VERTEX_COMPONENT_TYPE_Meta;

igMetaEnum *igVertexData::getIG_VERTEX_COMPONENT_TYPEMetaEnum()
{
    if (IG_VERTEX_COMPONENT_TYPE_Meta == 0) {
        IG_VERTEX_COMPONENT_TYPE_Meta = igMetaEnum::createMetaEnum(
            "IG_VERTEX_COMPONENT_TYPE", g_igVertexData_vertexComponentTypeNames,
            g_igVertexData_vertexComponentTypeValues, 11);
    }
    return IG_VERTEX_COMPONENT_TYPE_Meta;
}

igVertexData *igVertexData::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igVertexData *)_Meta->createInstance(pool);
}

igMetaObject *igVertexData::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igVertexData::retrieveVTablePointer()
{
    igVertexData temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igVertexData::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igVertexData::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDataList::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igVertexData",
        sizeof(igVertexData),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVertexData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_data", "_componentType", "_componentIndex", "_componentSize", "_userID", "_componentFraction" };
    static igMetaField **enumStorage[] = { &k_data, &k_componentType, &k_componentIndex, &k_componentSize, &k_userID, &k_componentFraction };
    static int offsets[] = { 12, 16, 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igDataList::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->setDefault(0);
        metaField->_getMetaEnumFunction = igVertexData::getIG_VERTEX_COMPONENT_TYPEMetaEnum;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
