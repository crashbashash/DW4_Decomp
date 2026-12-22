namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2MesWin::_Meta;
igMetaField *beNDMWLoadIntf2MesWin::k_name;
igMetaField *beNDMWLoadIntf2MesWin::k_messenger;
igMetaField *beNDMWLoadIntf2MesWin::k_padManager;
igMetaField *beNDMWLoadIntf2MesWin::k_textOrder;
igMetaField *beNDMWLoadIntf2MesWin::k_isWinOpen;
igMetaField *beNDMWLoadIntf2MesWin::k_isWinClose;
igMetaField *beNDMWLoadIntf2MesWin::k_isSelect;
igMetaField *beNDMWLoadIntf2MesWin::k_isSystemMes;
igMetaField *beNDMWLoadIntf2MesWin::k_isMesErase;
igMetaField *beNDMWLoadIntf2MesWin::k_isMesCom;
igMetaField *beNDMWLoadIntf2MesWin::k_isCtrl;
igMetaField *beNDMWLoadIntf2MesWin::k_isDisp;
igMetaField *beNDMWLoadIntf2MesWin::k_kindCtrl;
igMetaField *beNDMWLoadIntf2MesWin::k_statCtrl;
igMetaField *beNDMWLoadIntf2MesWin::k_ramNo;
igMetaField *beNDMWLoadIntf2MesWin::k_curPoint;
igMetaField *beNDMWLoadIntf2MesWin::k_mesNo;
igMetaField *beNDMWLoadIntf2MesWin::k_sysMesNo;
igMetaField *beNDMWLoadIntf2MesWin::k_sysStat;

beNDMWLoadIntf2MesWin *beNDMWLoadIntf2MesWin::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadIntf2MesWin *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadIntf2MesWin::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadIntf2MesWin::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2MesWin::retrieveVTablePointer()
{
    beNDMWLoadIntf2MesWin temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2MesWin::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2MesWin::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessenger::arkRegister, bePadManager::arkRegister, beNDMWLoadIntf2TextOrder::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2MesWin",
        sizeof(beNDMWLoadIntf2MesWin),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2MesWin::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_padManager", "_textOrder", "_isWinOpen", "_isWinClose", "_isSelect", "_isSystemMes", "_isMesErase", "_isMesCom", "_isCtrl", "_isDisp", "_kindCtrl", "_statCtrl", "_ramNo", "_curPoint", "_mesNo", "_sysMesNo", "_sysStat" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_padManager, &k_textOrder, &k_isWinOpen, &k_isWinClose, &k_isSelect, &k_isSystemMes, &k_isMesErase, &k_isMesCom, &k_isCtrl, &k_isDisp, &k_kindCtrl, &k_statCtrl, &k_ramNo, &k_curPoint, &k_mesNo, &k_sysMesNo, &k_sysStat };
    static int offsets[] = { 16, 20, 24, 28, 29, 30, 31, 32, 33, 34, 35, 36, 40, 44, 48, 52, 56, 60 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 18);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("MESWIN");
        metaField->_externalEnumStorage = &k_name;
        metaObject->validateAndSetMetaField(metaIndex, metaField);
        metaField->release();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beMessenger::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = bePadManager::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beNDMWLoadIntf2TextOrder::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

