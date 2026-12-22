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

beNDMWLogo *beNDMWLogo::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLogo *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLogo::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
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
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLogo::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLogo::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { bePadManager::arkRegister, beSystem::arkRegister, beNDMWMcUtilCtrl::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWLogo",
        sizeof(beNDMWLogo),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLogo::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_padManager", "_system", "_mcUtilCtrl", "_connect", "_reCheck", "_retryCount", "_isUseSave", "_isMtap", "_select", "_errTarget", "_errType" };
    static igMetaField **enumStorage[] = { &k_padManager, &k_system, &k_mcUtilCtrl, &k_connect, &k_reCheck, &k_retryCount, &k_isUseSave, &k_isMtap, &k_select, &k_errTarget, &k_errType };
    static int offsets[] = { 36, 32, 40, 44, 48, 52, 56, 57, 60, 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 11);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beNDMWMcUtilCtrl::getClassTypeLazy();
    }
    {
        igBoolMetaField *metaField = (igBoolMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->setDefault(1);
    }
    {
        igIntMetaField *metaField = (igIntMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->setDefault(-1);
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

