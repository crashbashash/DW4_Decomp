namespace Gap {
namespace Bec {

igMetaObject *beTimer::_Meta;
igMetaField *beTimer::k_system;
igMetaField *beTimer::k_padManager;
igMetaField *beTimer::k_luaManager;
igMetaField *beTimer::k_dataList;
igMetaField *beTimer::k_oldWorldTime;

beTimer *beTimer::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beTimer *)_Meta->createInstance(pool);
}

igMetaObject *beTimer::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beTimer::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beTimer::retrieveVTablePointer()
{
    beTimer temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beTimer::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beTimer::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSystem::arkRegister, bePadManager::arkRegister, beLua::arkRegister, beTimerDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "beTimer",
        sizeof(beTimer),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beTimer::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool };
    static const char *names[] = { "_system", "_padManager", "_luaManager", "_dataList", "_oldWorldTime" };
    static igMetaField **enumStorage[] = { &k_system, &k_padManager, &k_luaManager, &k_dataList, &k_oldWorldTime };
    static int offsets[] = { 16, 20, 24, 28, 32 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beLua::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beTimerDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

