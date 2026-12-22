namespace Gap {
namespace Sg {

igMetaObject *igIniShaderFactory::_Meta;
igMetaField *igIniShaderFactory::k_implementationName;
igMetaField *igIniShaderFactory::k_fileCache;
igMetaField *igIniShaderFactory::k_implementation;
igMetaField *igIniShaderFactory::k_interface;
igMetaField *igIniShaderFactory::k_interfaceFileName;
igMetaField *igIniShaderFactory::k_interfaceSection;
igMetaField *igIniShaderFactory::k_mp;
igMetaField *igIniShaderFactory::k_data;
igMetaField *igIniShaderFactory::k_cachedObjects;

igMetaObject *igIniShaderFactory::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igIniShaderFactory::retrieveVTablePointer()
{
    igIniShaderFactory temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igIniShaderFactory::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igIniShaderFactory::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igObjectStringMap::arkRegister, igRegistry::arkRegister, igMemoryPool::arkRegister, igInterpretedShaderData::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igShaderFactory::arkRegisterInternal,
        igShaderFactory::getClassMeta,
        getClassMetaSafe,
        "igIniShaderFactory",
        sizeof(igIniShaderFactory),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igIniShaderFactory::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_implementationName", "_fileCache", "_implementation", "_interface", "_interfaceFileName", "_interfaceSection", "_mp", "_data", "_cachedObjects" };
    static igMetaField **enumStorage[] = { &k_implementationName, &k_fileCache, &k_implementation, &k_interface, &k_interfaceFileName, &k_interfaceSection, &k_mp, &k_data, &k_cachedObjects };
    static int offsets[] = { 24, 56, 28, 32, 36, 40, 44, 48, 52 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 9);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igObjectStringMap::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igRegistry::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igRegistry::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(0);
        metaField->_persistent = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(-1);
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igInterpretedShaderData::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igObjectStringMap::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}
