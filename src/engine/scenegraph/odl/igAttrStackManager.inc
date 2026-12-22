namespace Gap {
namespace Sg {

igMetaObject *igAttrStackManager::_Meta;
igMetaField *igAttrStackManager::k_numAttrStacks;
igMetaField *igAttrStackManager::k_attrStacks;
igMetaField *igAttrStackManager::k_attrDefaults;
igMetaField *igAttrStackManager::k_attrIncrementalUpdateList;
igMetaField *igAttrStackManager::k_attrRootUpdateList;
igMetaField *igAttrStackManager::k_nextAttrUpdateList;
igMetaField *igAttrStackManager::k_lightAttrAddrs;
igMetaField *igAttrStackManager::k_lightAttrStackAddrs;
igMetaField *igAttrStackManager::k_updateLightAttrs;
igMetaField *igAttrStackManager::k_popProcData;
igMetaField *igAttrStackManager::k_capabilityManager;
igMetaField *igAttrStackManager::k_defaultManager;
igMetaField *igAttrStackManager::k_simpleLightMgr;
igMetaField *igAttrStackManager::k_lightDisableAttrPool;
igMetaField *igAttrStackManager::k_stackChanged;
igMetaField *igAttrStackManager::k_attrStackIndexTable;
igMetaField *igAttrStackManager::k_attrStackIndexTableSize;

igMetaObject *igAttrStackManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *igAttrStackManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *igAttrStackManager::retrieveVTablePointer()
{
    igAttrStackManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void igAttrStackManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *igAttrStackManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { igAttrStackList::arkRegister, igAttrList::arkRegister, igIntList::arkRegister, igNonRefCountedAttrList::arkRegister, igIntList::arkRegister, igCapabilityManager::arkRegister, igAttrDefaultManager::arkRegister, igLightStateAttrPool::arkRegister, 0 };

    SceneGraphLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igObject::arkRegisterInternal,
        igObject::getClassMeta,
        getClassMetaSafe,
        "igAttrStackManager",
        sizeof(igAttrStackManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        igAttrStackManager::userRegister,
        regFunctions
    );
}

void igAttrStackManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igRawRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igMemoryRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_numAttrStacks", "_attrStacks", "_attrDefaults", "_attrIncrementalUpdateList", "_attrRootUpdateList", "_nextAttrUpdateList", "_lightAttrAddrs", "_lightAttrStackAddrs", "_updateLightAttrs", "_popProcData", "_capabilityManager", "_defaultManager", "_simpleLightMgr", "_lightDisableAttrPool", "_stackChanged", "_attrStackIndexTable", "_attrStackIndexTableSize" };
    static igMetaField **enumStorage[] = { &k_numAttrStacks, &k_attrStacks, &k_attrDefaults, &k_attrIncrementalUpdateList, &k_attrRootUpdateList, &k_nextAttrUpdateList, &k_lightAttrAddrs, &k_lightAttrStackAddrs, &k_updateLightAttrs, &k_popProcData, &k_capabilityManager, &k_defaultManager, &k_simpleLightMgr, &k_lightDisableAttrPool, &k_stackChanged, &k_attrStackIndexTable, &k_attrStackIndexTableSize };
    static int offsets[] = { 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 8, 68, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 17);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = igAttrStackList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = igAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = igNonRefCountedAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = igIntList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = igNonRefCountedAttrList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 10);
        metaField->_metaObject = igCapabilityManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 11);
        metaField->_metaObject = igAttrDefaultManager::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 13);
        metaField->_metaObject = igLightStateAttrPool::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igMemoryRefMetaField *metaField = (igMemoryRefMetaField *)metaObject->getIndexedMetaField(start + 15);
        metaField->_memType = igIntMetaField::getMetaField();
        metaField->_destruct = 1;
        metaField->_releaseOnCopy = 1;
        metaField->_releaseOnReset = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
    igMetaObject::registerClassDestructor(igAttrStackManager::_classDestructor);
}

void igAttrStackManager::userRegister() {
    igMetaObject::registerClassRegistrationCallback(registerClass);
}

void igAttrStackManager::_classDestructor() {
    userUnregister();
}
}
}
