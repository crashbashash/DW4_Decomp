namespace Gap {
namespace Viewer {

igMetaObject *igViewerDataPumpManager::_Meta;
igMetaField *igViewerDataPumpManager::k_name;
igMetaField *igViewerDataPumpManager::k_dataPumpManager;

igViewerDataPumpManager *igViewerDataPumpManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igViewerDataPumpManager *)_Meta->createInstance(pool);
}

igMetaObject *igViewerDataPumpManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igViewerDataPumpManager::retrieveVTablePointer()
{
    igViewerDataPumpManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igViewerDataPumpManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igViewerDataPumpManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDataPumpManager::arkRegister, 0 };

    ViewerLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "igViewerDataPumpManager",
        sizeof(igViewerDataPumpManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igViewerDataPumpManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_dataPumpManager" };
    static igMetaField **enumStorage[] = { &k_dataPumpManager };
    static int offsets[] = { 16 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 1);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("Viewer data pump manager");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igDataPumpManager::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

