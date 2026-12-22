namespace Gap {
namespace Core {

igMetaObject *igPluginHelper::_Meta;
igMetaField *igPluginHelper::k_pluginExtension;
igMetaField *igPluginHelper::k_repositoryList;
igMetaField *igPluginHelper::k_libraryLoader;
igMetaField *igPluginHelper::k_loadedPlugins;

igPluginHelper *igPluginHelper::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igPluginHelper *)_Meta->createInstance(pool);
}

igMetaObject *igPluginHelper::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igPluginHelper::retrieveVTablePointer()
{
    igPluginHelper temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Core {

void igPluginHelper::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igPluginHelper::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igPluginRepositoryList::arkRegister, igLibraryLoader::arkRegister, igLibraryList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igPluginHelper",
        sizeof(igPluginHelper),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPluginHelper::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_pluginExtension", "_repositoryList", "_libraryLoader", "_loadedPlugins" };
    static igMetaField **enumStorage[] = { &k_pluginExtension, &k_repositoryList, &k_libraryLoader, &k_loadedPlugins };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(".so");
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igPluginRepositoryList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igLibraryLoader::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igLibraryList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

