namespace Gap {
namespace Bec {

igMetaObject *beNDMWLogo::_Meta;
igMetaField *beNDMWLogo::k_padManager;
igMetaField *beNDMWLogo::k_system;
igMetaField *beNDMWLogo::k_mcUtilCtrl;
igMetaField *beNDMWLogo::k_connect;
igMetaField *beNDMWLogo::k_reCheck;
igMetaField *beNDMWLogo::k_retryCount;
igMetaField *beNDMWLogo::k_isUseSave;
igMetaField *beNDMWLogo::k_isMtap;
igMetaField *beNDMWLogo::k_select;
igMetaField *beNDMWLogo::k_errTarget;
igMetaField *beNDMWLogo::k_errType;

beNDMWLogo *beNDMWLogo::_instantiateFromPool(igMemoryPoolView *pool)
{
    arkRegister();
    return (beNDMWLogo *)igMetaObject_CreateInstance(_Meta, pool);
}

igMetaObject *beNDMWLogo::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject_Create(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLogo::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLogo::retrieveVTablePointer()
{
    beNDMWLogo temporary;
    return *(void **)(((char *)&temporary) + g_objectSystem->vtableProbeOffset);
}

void beNDMWLogo::arkRegister()
{
    igMetaObject_RunStaticInit(arkRegisterInternal);
}

CallbackArray *beNDMWLogo::arkRegisterInternal()
{
    static igMetaObjectCallback regFunctions[] = { Gap::Bec::bePadManager::arkRegister, Gap::Bec::beSystem::arkRegister, Gap::Bec::beNDMWMcUtilCtrl::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igMetaObject_RegisterClass(
        false,
        &_Meta,
        Gap::Bec::beBaseInfoManager::arkRegisterInternal,
        Gap::Bec::beBaseInfoManager::getClassMeta,
        (igMetaObjectCallback)getClassMetaSafe,
        "beNDMWLogo",
        sizeof(beNDMWLogo),
        (igMetaObjectGetVTableFunction)retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLogo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igObjectRefMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igBoolMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool, (FieldFactory)Gap::Core::igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_padManager", "_system", "_mcUtilCtrl", "_connect", "_reCheck", "_retryCount", "_isUseSave", "_isMtap", "_select", "_errTarget", "_errType" };
    static igMetaField **enumStorage[] = { &k_padManager, &k_system, &k_mcUtilCtrl, &k_connect, &k_reCheck, &k_retryCount, &k_isUseSave, &k_isMtap, &k_select, &k_errTarget, &k_errType };
    static int offsets[] = { 36, 32, 40, 44, 48, 52, 56, 57, 60, 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = igMetaObject_GetFieldCount(metaObject);

    igMetaObject_CreateFields(metaObject, instFuncs, 11);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 0);
        metaField->_metaObject = (int)Gap::Bec::bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 1);
        metaField->_metaObject = (int)Gap::Bec::beSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)igMetaObject_GetFieldAt(metaObject, start + 2);
        metaField->_metaObject = (int)Gap::Bec::beNDMWMcUtilCtrl::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)igMetaObject_GetFieldAt(metaObject, start + 6);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)igMetaObject_GetFieldAt(metaObject, start + 9);
        metaField->setDefault(-1);
    }
    igMetaObject_NameFields(metaObject, names, enumStorage, offsets, start);
}
}
}

