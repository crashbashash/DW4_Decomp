namespace Gap {
namespace Bec {

igMetaObject *beMessenger::_Meta;
igMetaField *beMessenger::k_argData;
igMetaField *beMessenger::k_groupList;
igMetaField *beMessenger::k_workStack;
igMetaField *beMessenger::k_delayStack;
igMetaField *beMessenger::k_pushPopStack;
igMetaField *beMessenger::k_pushPopCount;
igMetaField *beMessenger::k_freezeTime;
igMetaField *beMessenger::k_isMemoryAssign;

beMessenger *beMessenger::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beMessenger *)_Meta->createInstance(pool);
}

igMetaObject *beMessenger::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beMessenger::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beMessenger::retrieveVTablePointer()
{
    beMessenger temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beMessenger::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beMessenger::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessengerArgData::arkRegister, beMessengerGroupList::arkRegister, beMessengerWorkList::arkRegister, beMessengerDelayList::arkRegister, beMessengerArgDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        igInfoManager::arkRegisterInternal,
        igInfoManager::getClassMeta,
        getClassMetaSafe,
        "beMessenger",
        sizeof(beMessenger),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMessenger::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igLongMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_argData", "_groupList", "_workStack", "_delayStack", "_pushPopStack", "_pushPopCount", "_freezeTime", "_isMemoryAssign" };
    static igMetaField **enumStorage[] = { &k_argData, &k_groupList, &k_workStack, &k_delayStack, &k_pushPopStack, &k_pushPopCount, &k_freezeTime, &k_isMemoryAssign };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beMessengerArgData::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beMessengerGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beMessengerWorkList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beMessengerDelayList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beMessengerArgDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

