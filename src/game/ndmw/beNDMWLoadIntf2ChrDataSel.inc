namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadIntf2ChrDataSel::_Meta;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_name;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_messenger;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_padManager;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_comMdlCtrl;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_commonIntf;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_kindHard;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_oldPadData;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_selMax;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_ramNo;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_isCansel;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_isEnd;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_selPoint;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_mcSelPoint;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_st0;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_st1;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_st2;
igMetaField *beNDMWLoadIntf2ChrDataSel::k_st3;

igMetaObject *beNDMWLoadIntf2ChrDataSel::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadIntf2ChrDataSel::retrieveVTablePointer()
{
    beNDMWLoadIntf2ChrDataSel temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWLoadIntf2ChrDataSel::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadIntf2ChrDataSel::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessenger::arkRegister, bePadManager::arkRegister, beNDMWLoadIntf2ComMdlCtrl::arkRegister, beNDMWLoadCtrl2CommonIntf::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadIntf2ChrDataSel",
        sizeof(beNDMWLoadIntf2ChrDataSel),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadIntf2ChrDataSel::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_padManager", "_comMdlCtrl", "_commonIntf", "_kindHard", "_oldPadData", "_selMax", "_ramNo", "_isCansel", "_isEnd", "_selPoint", "_mcSelPoint", "_st0", "_st1", "_st2", "_st3" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_padManager, &k_comMdlCtrl, &k_commonIntf, &k_kindHard, &k_oldPadData, &k_selMax, &k_ramNo, &k_isCansel, &k_isEnd, &k_selPoint, &k_mcSelPoint, &k_st0, &k_st1, &k_st2, &k_st3 };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 49, 52, 56, 60, 64, 68, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 16);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("CHRDATASEL");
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
        metaField->_metaObject = beNDMWLoadIntf2ComMdlCtrl::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beNDMWLoadCtrl2CommonIntf::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

