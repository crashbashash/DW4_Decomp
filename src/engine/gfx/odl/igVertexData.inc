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
        IG_VERTEX_COMPONENT_TYPE_Meta = (igMetaEnum *)Gap::Core::igMetaEnum::createMetaEnum(
            "IG_VERTEX_COMPONENT_TYPE", g_igVertexData_vertexComponentTypeNames,
            g_igVertexData_vertexComponentTypeValues, 11);
    }
    return IG_VERTEX_COMPONENT_TYPE_Meta;
}

igVertexData *igVertexData::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igVertexData *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igVertexData::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igVertexData::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igDataList::arkRegister, 0 };

    GfxLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igVertexData",
        sizeof(igVertexData),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igVertexData::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igUnsignedIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_data", "_componentType", "_componentIndex", "_componentSize", "_userID", "_componentFraction" };
    static igMetaField **enumStorage[] = { &k_data, &k_componentType, &k_componentIndex, &k_componentSize, &k_userID, &k_componentFraction };
    static int offsets[] = { 12, 16, 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 6);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Core::igDataList::getClassTypeLazy();
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->setDefault(0);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Gfx::igVertexData::getIG_VERTEX_COMPONENT_TYPEMetaEnum;
    }
    {
        igUnsignedIntMetaField *metaField = (igUnsignedIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->setDefault(1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}
