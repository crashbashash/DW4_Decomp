igMetaEnum *g_FightCom_metaEnum;
igMetaEnum *g_GameRamMessage_metaEnum;
namespace Gap {
namespace Bec {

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
}
}

static const char *g_FightCom_commandNames[] = {
    "E2PISHITCHECK",
    "P2EISHITCHECK",
    "P2EISCRITICAL",
    "E2PDAMAGE",
    "E2PDAMAGERANK",
    "P2EDAMAGE",
    "P2EEXPUP",
    "E2PSTUNTIME",
    "E2PPOISONTIME",
    "E2PSLEEPTIME",
    "E2PBINDTIME",
    "E2PATKDWNTIME",
    "E2PPOWDWNTIME",
    "P2ESKILLUP",
    "P2ESTUNTIME",
    "P2EPOISONTIME",
    "P2ESLEEPTIME",
    "P2EBINDTIME",
    "P2EATKDWNTIME",
    "P2EPOWDWNTIME",
    "P2PKOUKAMAGIC",
    "GETPATKZOKUSEI",
};
static int g_FightCom_commandIds[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    0xa,
    0xb,
    0xc,
    0xd,
    0xe,
    0xf,
    0x10,
    0x11,
    0x12,
    0x13,
    0x14,
    0x15,
};

igMetaEnum *FightCom_GetMetaEnum(void) {
    if (g_FightCom_metaEnum == 0) {
        g_FightCom_metaEnum = igMetaEnum::createMetaEnum("FightCom", g_FightCom_commandNames, g_FightCom_commandIds, 22);
    }
    return g_FightCom_metaEnum;
}

static const char *g_GameRamMessage_commandNames[] = {
    "GETCOMMON",
    "GETPLAYER",
    "GETPLAYER1",
    "GETPLAYER2",
    "GETPLAYER3",
    "GETPLAYER4",
    "GAMEDATAINIT",
    "GAMESTART",
    "GAMEREMOVE",
    "ADDHP",
    "ADDMP",
    "RECALCPLAYER",
    "BASE2CURRENT",
    "CURRENT2BASE",
    "WEAPONEQUIPCHECK",
    "WEAPONEQUIPSTRONG",
    "DEADRESTART",
    "CTRLITEM",
    "FIGHTCALC",
    "DISPFIGHTDATA",
    "BKCHIPBITEXP",
    "CTRLPLAYER",
};
static int g_GameRamMessage_commandIds[] = {
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    0xa,
    0xb,
    0xc,
    0xd,
    0xe,
    0xf,
    0x10,
    0x11,
    0x12,
    0x13,
    0x14,
    0x15,
};

igMetaEnum *GameRamMessage_GetMetaEnum(void) {
    if (g_GameRamMessage_metaEnum == 0) {
        g_GameRamMessage_metaEnum = igMetaEnum::createMetaEnum("Message", g_GameRamMessage_commandNames, g_GameRamMessage_commandIds, 22);
    }
    return g_GameRamMessage_metaEnum;
}

namespace Gap {
namespace Bec {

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

    NdmwLibrary_MarkRegistered();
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

