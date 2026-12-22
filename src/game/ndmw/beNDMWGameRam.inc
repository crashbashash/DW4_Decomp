namespace Gap {
namespace Bec {

igMetaEnum *beNDMWGameRam::FightCom_Meta;
igMetaEnum *beNDMWGameRam::Message_Meta;
igMetaObject *beNDMWGameRam::_Meta;
igMetaField *beNDMWGameRam::k_dBShinka;
igMetaField *beNDMWGameRam::k_dBPcTech;
igMetaField *beNDMWGameRam::k_dBWeapon;
igMetaField *beNDMWGameRam::k_dBArmor1;
igMetaField *beNDMWGameRam::k_dBArmor2;
igMetaField *beNDMWGameRam::k_dBAbChip;
igMetaField *beNDMWGameRam::k_dBEnemy;
igMetaField *beNDMWGameRam::k_dBEneatk;
igMetaField *beNDMWGameRam::k_commonDataList;
igMetaField *beNDMWGameRam::k_playerDataListList;
igMetaField *beNDMWGameRam::k_isDispFightData;

igMetaEnum *beNDMWGameRam::getFightComMetaEnum()
{
    static const char *names[] = { "E2PISHITCHECK", "P2EISHITCHECK", "P2EISCRITICAL", "E2PDAMAGE", "E2PDAMAGERANK", "P2EDAMAGE", "P2EEXPUP", "E2PSTUNTIME", "E2PPOISONTIME", "E2PSLEEPTIME", "E2PBINDTIME", "E2PATKDWNTIME", "E2PPOWDWNTIME", "P2ESKILLUP", "P2ESTUNTIME", "P2EPOISONTIME", "P2ESLEEPTIME", "P2EBINDTIME", "P2EATKDWNTIME", "P2EPOWDWNTIME", "P2PKOUKAMAGIC", "GETPATKZOKUSEI" };
    static int values[] = { E2PISHITCHECK, P2EISHITCHECK, P2EISCRITICAL, E2PDAMAGE, E2PDAMAGERANK, P2EDAMAGE, P2EEXPUP, E2PSTUNTIME, E2PPOISONTIME, E2PSLEEPTIME, E2PBINDTIME, E2PATKDWNTIME, E2PPOWDWNTIME, P2ESKILLUP, P2ESTUNTIME, P2EPOISONTIME, P2ESLEEPTIME, P2EBINDTIME, P2EATKDWNTIME, P2EPOWDWNTIME, P2PKOUKAMAGIC, GETPATKZOKUSEI };

    if (FightCom_Meta == 0)
        FightCom_Meta = igMetaEnum::createMetaEnum("FightCom", names, values, 22);
    return FightCom_Meta;
}

igMetaEnum *beNDMWGameRam::getMessageMetaEnum()
{
    static const char *names[] = { "GETCOMMON", "GETPLAYER", "GETPLAYER1", "GETPLAYER2", "GETPLAYER3", "GETPLAYER4", "GAMEDATAINIT", "GAMESTART", "GAMEREMOVE", "ADDHP", "ADDMP", "RECALCPLAYER", "BASE2CURRENT", "CURRENT2BASE", "WEAPONEQUIPCHECK", "WEAPONEQUIPSTRONG", "DEADRESTART", "CTRLITEM", "FIGHTCALC", "DISPFIGHTDATA", "BKCHIPBITEXP", "CTRLPLAYER" };
    static int values[] = { GETCOMMON, GETPLAYER, GETPLAYER1, GETPLAYER2, GETPLAYER3, GETPLAYER4, GAMEDATAINIT, GAMESTART, GAMEREMOVE, ADDHP, ADDMP, RECALCPLAYER, BASE2CURRENT, CURRENT2BASE, WEAPONEQUIPCHECK, WEAPONEQUIPSTRONG, DEADRESTART, CTRLITEM, FIGHTCALC, DISPFIGHTDATA, BKCHIPBITEXP, CTRLPLAYER };

    if (Message_Meta == 0)
        Message_Meta = igMetaEnum::createMetaEnum("Message", names, values, 22);
    return Message_Meta;
}

beNDMWGameRam *beNDMWGameRam::_instantiateFromPool(igMemoryPool *pool)
{
    arkRegister();
    return (beNDMWGameRam *)_Meta->createInstance(pool);
}

igMetaObject *beNDMWGameRam::getClassTypeLazy()
{
    if (_Meta == 0)
        _Meta = igMetaObject::_instantiateFromPool(igGetMemoryPool(kIGMemoryPoolHandleMetaData));
    return _Meta;
}

igMetaObject *beNDMWGameRam::getClassTypeSafe()
{
    if ((_Meta == 0) || !_Meta->isValid())
        arkRegister();
    return _Meta;
}

void *beNDMWGameRam::retrieveVTablePointer()
{
    beNDMWGameRam temporary;
    return *(void **)(((char *)&temporary) + ArkCore->getVTableOffset());
}

void beNDMWGameRam::arkRegister()
{
    igArkRegister(arkRegisterInternal);
}

__internalFunctionList *beNDMWGameRam::arkRegisterInternal()
{
    static igDeferredFunctionPtr regFunctions[] = { beDataBase::arkRegister, beDataObjList::arkRegister, beDataObjListList::arkRegister, 0 };

    _libNdmw_Init();
    return igArkRegister(
        false,
        &_Meta,
        beBaseInfoManager::arkRegisterInternal,
        beBaseInfoManager::getClassMeta,
        getClassMetaSafe,
        "beNDMWGameRam",
        sizeof(beNDMWGameRam),
        retrieveVTablePointer,
        &arkRegisterInitialize,
        0,
        regFunctions
    );
}

void beNDMWGameRam::arkRegisterInitialize()
{
    static FieldFactory instFuncs[] = { (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igObjectRefMetaField::_instantiateFromPool, (FieldFactory)igBoolMetaField::_instantiateFromPool };
    static const char *names[] = { "_dBShinka", "_dBPcTech", "_dBWeapon", "_dBArmor1", "_dBArmor2", "_dBAbChip", "_dBEnemy", "_dBEneatk", "_commonDataList", "_playerDataListList", "_isDispFightData" };
    static igMetaField **enumStorage[] = { &k_dBShinka, &k_dBPcTech, &k_dBWeapon, &k_dBArmor1, &k_dBArmor2, &k_dBAbChip, &k_dBEnemy, &k_dBEneatk, &k_commonDataList, &k_playerDataListList, &k_isDispFightData };
    static int offsets[] = { 32, 36, 40, 44, 48, 52, 56, 60, 64, 68, 72 };
    igMetaObject *metaObject = _Meta;	// cache in a local variable
    int start = metaObject->getMetaFieldCount();

    metaObject->instantiateAndAppendFields(instFuncs, 11);
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 0);
        metaField->_metaObject = beDataBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 1);
        metaField->_metaObject = beDataBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 2);
        metaField->_metaObject = beDataBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 3);
        metaField->_metaObject = beDataBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 4);
        metaField->_metaObject = beDataBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 5);
        metaField->_metaObject = beDataBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 6);
        metaField->_metaObject = beDataBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 7);
        metaField->_metaObject = beDataBase::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 8);
        metaField->_metaObject = beDataObjList::getClassTypeLazy();
    }
    {
        igObjectRefMetaField *metaField = (igObjectRefMetaField *)metaObject->getIndexedMetaField(start + 9);
        metaField->_metaObject = beDataObjListList::getClassTypeLazy();
    }
    metaObject->setMetaFieldBasicPropertiesAndValidateAll(names, enumStorage, offsets, start);
}
}
}

