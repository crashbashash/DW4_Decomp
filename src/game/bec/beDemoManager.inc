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

beDemoManager *beDemoManager::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beDemoManager *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beDemoManager::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}
}
}

namespace Gap {
namespace Bec {

void beDemoManager::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beDemoManager::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::beMessenger::arkRegister, beLua_EnsureRegistered, Gap::Bec::beDemoManagerWork::arkRegister, Gap::Bec::beDemoManagerWorkList::arkRegister, 0 };

    BecLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Insight::igInfoManager::arkRegisterInternal,
        Gap::Insight::igInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beDemoManager",
        sizeof(beDemoManager),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beDemoManager::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_lua", "_buildData", "_activeDataList", "_turningOK", "_disableRemoveAll", "_calledRemoveAll" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_lua, &k_buildData, &k_activeDataList, &k_turningOK, &k_disableRemoveAll, &k_calledRemoveAll };
    static int offsets[] = { 16, 20, 24, 28, 32, 33, 34 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 7);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)beLua_GetOrCreateMetaObject();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Bec::beDemoManagerWork::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 3);
        metaField->_metaObject = (int)Gap::Bec::beDemoManagerWorkList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

