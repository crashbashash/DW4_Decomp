static const char *g_igShaderFactory_fileCachingModeNames[] = {
    "NO_CACHING", "NON_PERSISTENT_CACHE", "PERSISTENT_CACHE", "GLOBAL_CACHE",
};

static int g_igShaderFactory_fileCachingModeValues[] = {
    0, 1, 2, 3,
};

namespace Gap {
namespace Sg {

igMetaEnum *igShaderFactory::FILE_CACHING_MODE_Meta;

igMetaEnum *igShaderFactory::getFILE_CACHING_MODEMetaEnum()
{
    if (FILE_CACHING_MODE_Meta == 0) {
        FILE_CACHING_MODE_Meta = igMetaEnum::createMetaEnum("FILE_CACHING_MODE", g_igShaderFactory_fileCachingModeNames, g_igShaderFactory_fileCachingModeValues, 4);
    }
    return FILE_CACHING_MODE_Meta;
}

igMetaObject *igShaderFactory::_Meta;
igMetaField *igShaderFactory::k_attrNames;
igMetaField *igShaderFactory::k_attrTypes;
igMetaField *igShaderFactory::k_fileCachingMode;

igMetaObject *igShaderFactory::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igShaderFactory::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igShaderFactory::retrieveVTablePointer()
{
    igShaderFactory temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Sg {

void igShaderFactory::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igShaderFactory::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igNamedObjectList::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igNamedObject::arkRegisterInternal,
        igNamedObject::getClassMeta,
        getClassMetaSafe,
        "igShaderFactory",
        sizeof(igShaderFactory),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igShaderFactory::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igEnumMetaField::_instantiateFromPool };
    static const char *names[] = { "_attrNames", "_attrTypes", "_fileCachingMode" };
    static igMetaField **enumStorage[] = { &k_attrNames, &k_attrTypes, &k_fileCachingMode };
    static int offsets[] = { 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 3);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igNamedObjectList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igEnumMetaField *metaField = (igEnumMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(3);
        metaField->_getMetaEnumFunction = igShaderFactory::getFILE_CACHING_MODEMetaEnum;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
