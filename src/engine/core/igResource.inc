namespace Gap {
namespace Core {

igMetaObject *igResource::_Meta;
igMetaField *igResource::k_imageDirectory;
igMetaField *igResource::k_directoryList;
igMetaField *igResource::k_relativeFilePath;
igMetaField *igResource::k_absoluteFilePath;
igMetaField *igResource::k_asyncLoadState;
igMetaField *igResource::k_loadQueue;
igMetaField *igResource::k_loadThread;
igMetaField *igResource::k_autoCompatibility;
igMetaField *igResource::k_alignmentStrings;
igMetaField *igResource::k_alignmentValues;
igMetaField *igResource::k_postProcessAsyncronousFilesState;
igMetaField *igResource::k_temporaryMemoryPool;
igMetaField *igResource::k_dataMemoryPool;
igMetaField *igResource::k_objectMemoryPool;
igMetaField *igResource::k_IGBSharingState;
igMetaField *igResource::k_IGBChunkSize;
igMetaField *igResource::k_useMemoryPoolAssignmentsState;

igResource *igResource::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igResource *)_Meta->createInstance(pool);
}

igMetaObject *igResource::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igResource::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igResource::retrieveVTablePointer()
{
    igResource temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igResource::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igResource::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDirectory::arkRegister, igDirectoryList::arkRegister, igQueue::arkRegister, igThread::arkRegister, igStringObjList::arkRegister, igIntList::arkRegister, igMemoryPool::arkRegister, 0 };

    CoreLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igResource",
        sizeof(igResource),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void igResource::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_imageDirectory", "_directoryList", "_relativeFilePath", "_absoluteFilePath", "_asyncLoadState", "_loadQueue", "_loadThread", "_autoCompatibility", "_alignmentStrings", "_alignmentValues", "_postProcessAsyncronousFilesState", "_temporaryMemoryPool", "_dataMemoryPool", "_objectMemoryPool", "_IGBSharingState", "_IGBChunkSize", "_useMemoryPoolAssignmentsState" };
    static igMetaField **enumStorage[] = { &k_imageDirectory, &k_directoryList, &k_relativeFilePath, &k_absoluteFilePath, &k_asyncLoadState, &k_loadQueue, &k_loadThread, &k_autoCompatibility, &k_alignmentStrings, &k_alignmentValues, &k_postProcessAsyncronousFilesState, &k_temporaryMemoryPool, &k_dataMemoryPool, &k_objectMemoryPool, &k_IGBSharingState, &k_IGBChunkSize, &k_useMemoryPoolAssignmentsState };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72, 8 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 17);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = igDirectory::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igDirectoryList::getClassTypeLazy();
        metaField->_construct = 1;
        metaField->_persistent = 0;
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->setDefault(0);
    }
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->setDefault(0);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igQueue::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igThread::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igStringObjList::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igMemoryPool::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->setDefault(131072);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 16);
        metaField->setDefault(1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

