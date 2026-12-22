namespace Gap {
namespace Bec {

igMetaObject *beFileListInfoManager::_Meta;
igMetaField *beFileListInfoManager::k_system;
igMetaField *beFileListInfoManager::k_messenger;
igMetaField *beFileListInfoManager::k_sceneInfoManager;
igMetaField *beFileListInfoManager::k_isReadOnetime;
igMetaField *beFileListInfoManager::k_onetimeCount;
igMetaField *beFileListInfoManager::k_fnames;
igMetaField *beFileListInfoManager::k_infoList;
igMetaField *beFileListInfoManager::k_dirList;
igMetaField *beFileListInfoManager::k_readInfoList;
igMetaField *beFileListInfoManager::k_importantInfoList;
igMetaField *beFileListInfoManager::k_loaded;
igMetaField *beFileListInfoManager::k_proc;

beFileListInfoManager *beFileListInfoManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beFileListInfoManager *)_Meta->createInstance(pool);
}

igMetaObject *beFileListInfoManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beFileListInfoManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beFileListInfoManager::retrieveVTablePointer()
{
    beFileListInfoManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beFileListInfoManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beFileListInfoManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSystem::arkRegister, beMessenger::arkRegister, igViewerSceneInfoManager::arkRegister, igStringRefList::arkRegister, igInfoList::arkRegister, igDirectoryList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "beFileListInfoManager",
        sizeof(beFileListInfoManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beFileListInfoManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_system", "_messenger", "_sceneInfoManager", "_isReadOnetime", "_onetimeCount", "_fnames", "_infoList", "_dirList", "_readInfoList", "_importantInfoList", "_loaded", "_proc" };
    static igMetaField **enumStorage[] = { &k_system, &k_messenger, &k_sceneInfoManager, &k_isReadOnetime, &k_onetimeCount, &k_fnames, &k_infoList, &k_dirList, &k_readInfoList, &k_importantInfoList, &k_loaded, &k_proc };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 12);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igViewerSceneInfoManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->setDefault(-1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igStringRefList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igDirectoryList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

