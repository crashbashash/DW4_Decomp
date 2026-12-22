namespace Gap {
namespace Core {

igMetaEnum *igPluginRepository::LOCATION_TYPE_Meta;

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

igPluginRepository *igPluginRepository::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPluginRepository *)_Meta->createInstance(pool);
}

igMetaObject *igPluginRepository::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPluginRepository::retrieveVTablePointer()
{
    igPluginRepository temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igPluginRepository::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPluginRepository::arkRegisterInternal()
{
    _libIGCore_Init();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igPluginRepository",
        sizeof(igPluginRepository),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        0
    );
}

void igPluginRepository::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_location", "_locationType" };
    static igMetaField **enumStorage[] = { &k_location, &k_locationType };
    static int offsets[] = { 12, 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 2);
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_getMetaEnumFunction = igPluginRepository::getLOCATION_TYPEMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
