namespace Gap {
namespace Bec {

igMetaObject *beDemoManager::_Meta;
igMetaField *beDemoManager::k_messenger;
igMetaField *beDemoManager::k_lua;
igMetaField *beDemoManager::k_buildData;
igMetaField *beDemoManager::k_activeDataList;
igMetaField *beDemoManager::k_turningOK;
igMetaField *beDemoManager::k_disableRemoveAll;
igMetaField *beDemoManager::k_calledRemoveAll;

beDemoManager *beDemoManager::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beDemoManager *)_Meta->createInstance(pool);
}

igMetaObject *beDemoManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beDemoManager::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beDemoManager::retrieveVTablePointer()
{
    beDemoManager temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beDemoManager::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beDemoManager::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessenger::arkRegister, beLua::arkRegister, beDemoManagerWork::arkRegister, beDemoManagerWorkList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "beDemoManager",
        sizeof(beDemoManager),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beDemoManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_lua", "_buildData", "_activeDataList", "_turningOK", "_disableRemoveAll", "_calledRemoveAll" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_lua, &k_buildData, &k_activeDataList, &k_turningOK, &k_disableRemoveAll, &k_calledRemoveAll };
    static int offsets[] = { 16, 20, 24, 28, 32, 33, 34 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beLua::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beDemoManagerWork::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beDemoManagerWorkList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

