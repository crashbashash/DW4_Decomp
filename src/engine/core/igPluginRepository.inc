static const char *g_locationTypeNames[] = {
    "ABSOLUTE_BASE", "ALCHEMY_BASE", "APPLICATION_BASE",
};
static int g_locationTypeValues[] = {
    0, 1, 2,
};

namespace Gap {
namespace Core {

igMetaEnum *igPluginRepository::getLOCATION_TYPEMetaEnum()
{
    static const char *names[] = { "ABSOLUTE_BASE", "ALCHEMY_BASE", "APPLICATION_BASE" };
    static int values[] = { ABSOLUTE_BASE, ALCHEMY_BASE, APPLICATION_BASE };
    if (LOCATION_TYPE_Meta == 0) {
        LOCATION_TYPE_Meta = igMetaEnum::createMetaEnum("LOCATION_TYPE", names, values, 3);
    }
    return LOCATION_TYPE_Meta;
}

igMetaObject *igPluginRepository::_Meta;
igMetaField *igPluginRepository::k_location;
igMetaField *igPluginRepository::k_locationType;

igPluginRepository *igPluginRepository::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igPluginRepository *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *igPluginRepository::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPluginRepository::retrieveVTablePointer()
{
    igPluginRepository temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void igPluginRepository::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPluginRepository::arkRegisterInternal()
{
    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igNamedObject::arkRegisterInternal,
        Gap::Core::igNamedObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPluginRepository",
        sizeof(igPluginRepository),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPluginRepository::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_location", "_locationType" };
    static igMetaField **enumStorage[] = { &k_location, &k_locationType };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 2);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        *(void (**)())&metaField->_getMetaEnumFunction = (void (*)())Gap::Core::igPluginRepository::getLOCATION_TYPEMetaEnum;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

