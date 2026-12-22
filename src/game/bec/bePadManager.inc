namespace Gap {
namespace Bec {

igMetaObject *bePadManager::_Meta;
igMetaField *bePadManager::k_system;
igMetaField *bePadManager::k_padList;
igMetaField *bePadManager::k_kbReceiver;
igMetaField *bePadManager::k_is1pAllDevice;
igMetaField *bePadManager::k_isPadDisable;

bePadManager *bePadManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (bePadManager *)_Meta->createInstance(pool);
}

igMetaObject *bePadManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *bePadManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *bePadManager::retrieveVTablePointer()
{
    bePadManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void bePadManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *bePadManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beSystem::arkRegister, bePadDataList::arkRegister, beKeyboardReceiver::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "bePadManager",
        sizeof(bePadManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void bePadManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_system", "_padList", "_kbReceiver", "_is1pAllDevice", "_isPadDisable" };
    static igMetaField **enumStorage[] = { &k_system, &k_padList, &k_kbReceiver, &k_is1pAllDevice, &k_isPadDisable };
    static int offsets[] = { 16, 20, 24, 28, 29 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 5);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beSystem::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = bePadDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beKeyboardReceiver::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

