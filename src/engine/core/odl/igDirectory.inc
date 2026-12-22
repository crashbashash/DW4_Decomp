namespace Gap {
namespace Core {
igMetaObject *igDirectory::_Meta;
igMetaField *igDirectory::k_name;
igMetaField *igDirectory::k_externalDirectoryList;
igMetaField *igDirectory::k_infoList;
igMetaField *igDirectory::k_managingResource;
igMetaField *igDirectory::k_loadPendingState;
igMetaField *igDirectory::k_validState;
igMetaField *igDirectory::k_compatibleState;
igMetaField *igDirectory::k_loadedRefCount;
igMetaField *igDirectory::k_metaFieldPerObjectIndices;
igMetaField *igDirectory::k_concreteState;
igMetaField *igDirectory::k_sharingState;
igMetaField *igDirectory::k_trackUniqueEntries;
igMetaField *igDirectory::k_uniqueEntryList;
igMetaField *igDirectory::k_refList;
igMetaField *igDirectory::k_autoWriteFilePreProcessState;
igMetaField *igDirectory::k_useMemoryPoolAssignmentsState;
igMetaField *igDirectory::k_forceWriteMemoryPoolInfoFromMetaState;
igMetaField *igDirectory::k_loadingSemaphore;

igDirectory *igDirectory::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (igDirectory *)_Meta->createInstance(pool);
}

igMetaObject *igDirectory::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igDirectory::getClassTypeSafe()
{
    if (_Meta == 0 || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igDirectory::retrieveVTablePointer()
{
    igDirectory temporary;
    return *(void **)((char *)&temporary + ArkCore->getVTableOffset());
}

void igDirectory::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igDirectory::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igDirEntry::arkRegister, igDirectoryList::arkRegister, igInfoList::arkRegister, igResource::arkRegister, igShortListList::arkRegister, igPointerList::arkRegister, igSemaphore::arkRegister, 0 };

    _libIGCore_Init();
    return igArkRegister(
        false,
        &_Meta,
        igObjectList::arkRegisterInternal,
        igObjectList::getClassMeta,
        getClassMetaSafe,
        "igDirectory",
        sizeof(igDirectory),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        igDirectory::arkRegisterUser,
        regFunctions
    );
}

void igDirectory::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igStringMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool };
    static const char *names[] = { "_name", "_externalDirectoryList", "_infoList", "_managingResource", "_loadPendingState", "_validState", "_compatibleState", "_loadedRefCount", "_metaFieldPerObjectIndices", "_concreteState", "_sharingState", "_trackUniqueEntries", "_uniqueEntryList", "_refList", "_autoWriteFilePreProcessState", "_useMemoryPoolAssignmentsState", "_forceWriteMemoryPoolInfoFromMetaState", "_loadingSemaphore" };
    static igMetaField **enumStorage[] = { &k_name, &k_externalDirectoryList, &k_infoList, &k_managingResource, &k_loadPendingState, &k_validState, &k_compatibleState, &k_loadedRefCount, &k_metaFieldPerObjectIndices, &k_concreteState, &k_sharingState, &k_trackUniqueEntries, &k_uniqueEntryList, &k_refList, &k_autoWriteFilePreProcessState, &k_useMemoryPoolAssignmentsState, &k_forceWriteMemoryPoolInfoFromMetaState, &k_loadingSemaphore };
    static int offsets[] = { 20, 24, 28, 32, 48, 49, 50, 52, 60, 56, 36, 37, 40, 44, 64, 65, 66, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 18);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->setDefault(0);
        metaField->_destruct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igDirectoryList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igInfoList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igResource::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igShortListList::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 12);
        metaField->_metaObject = getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igPointerList::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 14);
        metaField->setDefault(1);
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->setDefault(1);
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 17);
        metaField->_metaObject = igSemaphore::getClassTypeLazy();
        metaField->_persistent = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}

void igDirectory::arkRegisterUser() {
    userRegister();
}
}
}
