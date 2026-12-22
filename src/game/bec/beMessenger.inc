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

beMessenger *beMessenger::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beMessenger *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beMessenger::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beMessenger::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beMessenger::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beMessengerArgData::arkRegister, Gap::Bec::beMessengerGroupList::arkRegister, Gap::Bec::beMessengerWorkList::arkRegister, Gap::Bec::beMessengerDelayList::arkRegister, Gap::Bec::beMessengerArgDataList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInfoManager::arkRegisterInternal,
        Gap::Insight::igInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beMessenger",
        sizeof(beMessenger),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beMessenger::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igLongMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_argData", "_groupList", "_workStack", "_delayStack", "_pushPopStack", "_pushPopCount", "_freezeTime", "_isMemoryAssign" };
    static igMetaField **enumStorage[] = { &k_argData, &k_groupList, &k_workStack, &k_delayStack, &k_pushPopStack, &k_pushPopCount, &k_freezeTime, &k_isMemoryAssign };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 48 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 8);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beMessengerArgData::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beMessengerGroupList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Bec::beMessengerWorkList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Bec::beMessengerDelayList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 4);
        metaField->_metaObject = (int)Gap::Bec::beMessengerArgDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

