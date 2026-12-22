namespace Gap {
namespace Bec {

igMetaObject *beNDMWLoadCtrl2CommonIntf::_Meta;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_name;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_messenger;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_system;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_inforam;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_insight;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_slotSaveData;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_gameUseData;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_flagWork;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_nextStat;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_intfStat;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_mcUtilCtrl;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_kindHard;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_difficultMode;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_isTitle;
igMetaField *beNDMWLoadCtrl2CommonIntf::k_utilUsePlNo;

beNDMWLoadCtrl2CommonIntf *beNDMWLoadCtrl2CommonIntf::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWLoadCtrl2CommonIntf *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWLoadCtrl2CommonIntf::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWLoadCtrl2CommonIntf::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWLoadCtrl2CommonIntf::retrieveVTablePointer()
{
    beNDMWLoadCtrl2CommonIntf temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}
}
}

namespace Gap {
namespace Bec {

void beNDMWLoadCtrl2CommonIntf::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWLoadCtrl2CommonIntf::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beMessenger::arkRegister, beSystem::arkRegister, beBaseInfoRam::arkRegister, igInsightCore::arkRegister, beNDMWLoadSlotPlayerList::arkRegister, beNDMWDegiDataList::arkRegister, beNDMWLoadSavePlWorkList::arkRegister, beNDMWMcUtilCtrl::arkRegister, 0 };

    NdmwLibrary_MarkRegistered();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoData::arkRegisterInternal,
        beBaseInfoData::getClassMeta,
        getClassMetaSafe,
        "beNDMWLoadCtrl2CommonIntf",
        sizeof(beNDMWLoadCtrl2CommonIntf),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWLoadCtrl2CommonIntf::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool, (FieldFactory)igIntMetaField::_instantiateFromPool };
    static const char *names[] = { "_messenger", "_system", "_inforam", "_insight", "_slotSaveData", "_gameUseData", "_flagWork", "_nextStat", "_intfStat", "_mcUtilCtrl", "_kindHard", "_difficultMode", "_isTitle", "_utilUsePlNo" };
    static igMetaField **enumStorage[] = { &k_messenger, &k_system, &k_inforam, &k_insight, &k_slotSaveData, &k_gameUseData, &k_flagWork, &k_nextStat, &k_intfStat, &k_mcUtilCtrl, &k_kindHard, &k_difficultMode, &k_isTitle, &k_utilUsePlNo };
    static int offsets[] = { 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 14);
    {
        igStringMetaField *metaField = (igStringMetaField *)metaObject->getMetaField("_name");
        int metaIndex = metaObject->_metaFields->find(metaField);
        metaField = (igStringMetaField *)metaField->cloneViaMetadata(1);
        metaField->setDefault("COMMONINTF");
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
        metaField->_metaObject = beSystem::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beBaseInfoRam::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = igInsightCore::getClassTypeLazy();
        metaField->_refCounted = 0;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beNDMWLoadSlotPlayerList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beNDMWDegiDataList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = beNDMWLoadSavePlWorkList::getClassTypeLazy();
        metaField->_construct = 1;
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = beNDMWMcUtilCtrl::getClassTypeLazy();
        metaField->_construct = 1;
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

