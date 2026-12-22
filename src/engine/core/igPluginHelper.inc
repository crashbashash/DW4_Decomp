namespace Gap {
namespace Core {

igMetaObject *igPluginHelper::_Meta;
igMetaField *igPluginHelper::k_pluginExtension;
igMetaField *igPluginHelper::k_repositoryList;
igMetaField *igPluginHelper::k_libraryLoader;
igMetaField *igPluginHelper::k_loadedPlugins;

igPluginHelper *igPluginHelper::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (igPluginHelper *)igMetaObject_CreateInstance(_Meta, pool);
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Core {

void igPluginHelper::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *igPluginHelper::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Core::igPluginRepositoryList::arkRegister, Gap::Core::igLibraryLoader::arkRegister, Gap::Core::igLibraryList::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Core::igObject::arkRegisterInternal,
        Gap::Core::igObject::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "igPluginHelper",
        sizeof(igPluginHelper),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igPluginHelper::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igStringMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_pluginExtension", "_repositoryList", "_libraryLoader", "_loadedPlugins" };
    static igMetaField **enumStorage[] = { &k_pluginExtension, &k_repositoryList, &k_libraryLoader, &k_loadedPlugins };
    static int offsets[] = { 8, 12, 16, 20 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 4);
    {
        igStringMetaField *metaField = (igStringMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->setDefault(".so");
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Core::igPluginRepositoryList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Core::igLibraryLoader::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Core::igLibraryList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

