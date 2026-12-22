#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igMetaEnum.h"
#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjBoolList.h"
#include "dw4/game/beDataObjFloatList.h"
#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjObjectList.h"
#include "dw4/game/beDataObjString.h"
#include "dw4/game/beDataObjStringList.h"
#include "dw4/game/beFont.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/beSystem.h"
#include "dw4/game/beUnicodeObj.h"
#include "dw4/game/ndmw/beNDMWGameRamInfo.h"
#include "dw4/game/ndmw/beNDMWGameRamInfoRam.h"
#include "dw4/game/ndmw/beNDMWItemAbilityChip.h"
#include "dw4/game/ndmw/beNDMWItemBlueArmor.h"
#include "dw4/game/ndmw/beNDMWItemDisk.h"
#include "dw4/game/ndmw/beNDMWItemWaza.h"
#include "dw4/game/ndmw/beNDMWItemWeapon.h"
#include "dw4/game/ndmw/beNDMWItemYellowArmor.h"
#include "dw4/game/ndmw/beNDMWMdlPEBaseInfoWork.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/game/beBaseInfoDataList.h"
#include "dw4/game/country.h"
#include "dw4/game/gameLimits.h"
#include "dw4/game/ndmw/beNDMWGameRam.h"
#include "dw4/game/ndmw/itemKind.h"
#include "dw4/game/ndmw/playerLists.h"
#include "dw4/game/stateSteps.h"
#include "dw4/maths/igMathConstants.h"
#include <string.h>

/* The `absolute` argument of changeHp that applies the delta instead. */
#define NO_ABSOLUTE_HP (-1)
#define NEARBY_RADIUS_SQUARED 900.0f
#define CLAMP_ATTR(v) if ((v) <= 0) (v) = 1; if ((v) > MAX_ATTRIBUTE) (v) = MAX_ATTRIBUTE;

namespace Gap {
namespace Bec {

enum {
    PLAYER_NAME_LENGTH = 8,
    MAX_DELAY = 70
};

enum Skill { SKILL_HEAL = 7, SKILL_FORCE = 8 };
/* An attack's code is its group times 10000 plus its number: a technique's base number, or a row of the eneatk table. */
enum { BULLET_KIND_GROUP_SIZE = 10000, BULLET_KIND_TECHNIQUE_GROUP = 4 };

/* One row of a data-list layout: the value type, the element count of a list and the name. */
enum DataObjType {
    DATA_END = -1,
    DATA_INT,
    DATA_INT_LIST,
    DATA_BOOL,
    DATA_BOOL_LIST,
    DATA_STRING,
    DATA_STRING_LIST,
    DATA_OBJECT_LIST,
    DATA_FLOAT_LIST
};
struct DataLayoutEntry { int type; int count; const char *name; };

extern "C" {
DataLayoutEntry g_commonDataLayout[] = {
    {DATA_INT, 0, "NINZU"},
    {DATA_INT, 0, "DIFFICULTY"},
    {DATA_INT, 0, "CAMERAMODE"},
    {DATA_INT, 0, "LIGHTMODE"},
    {DATA_BOOL_LIST, 1024, "FLAG"},
    {DATA_BOOL_LIST, 12, "FLAGFOLDER"},
    {DATA_INT_LIST, 16, "COUNTER"},
    {DATA_STRING_LIST, 4, "BKCHIPSTAGE"},
    {DATA_FLOAT_LIST, 12, "BKCHIPPOS"},
    {DATA_INT_LIST, 8, "BKCHIPDATA"},
    {DATA_STRING_LIST, 4, "BKCHIPNAME"},
    {DATA_STRING, 0, "GATESTAGENAME"},
    {DATA_INT, 0, "GATESTAGENO"},
    {DATA_END, 0, ""}
};
DataLayoutEntry g_playerDataLayout[] = {
    {DATA_INT, 0, "UNIQUE"},
    {DATA_OBJECT_LIST, 0, "PLAYERNAME"},
    {DATA_INT, 0, "XDATA"},
    {DATA_INT, 0, "BIT"},
    {DATA_INT, 0, "DIGIMONNO"},
    {DATA_INT, 0, "LEVEL"},
    {DATA_INT_LIST, 9, "SKILL"},
    {DATA_INT_LIST, 11, "UPCNT"},
    {DATA_STRING, 0, "DIGIMONNAME"},
    {DATA_INT, 0, "EXP"},
    {DATA_BOOL, 0, "ISUSE"},
    {DATA_INT, 0, "HP"},
    {DATA_INT, 0, "MHP"},
    {DATA_INT, 0, "MP"},
    {DATA_INT, 0, "MMP"},
    {DATA_INT, 0, "TSUYOSA"},
    {DATA_INT, 0, "MAMORI"},
    {DATA_INT, 0, "KASHIKOSA"},
    {DATA_INT, 0, "SEISHIN"},
    {DATA_INT, 0, "SUBAYASA"},
    {DATA_INT, 0, "HONOOTEIKO"},
    {DATA_INT, 0, "KOORITEIKO"},
    {DATA_INT, 0, "KAMINARITEIKO"},
    {DATA_INT, 0, "YAMITEIKO"},
    {DATA_OBJECT_LIST, 0, "WAZALIST"},
    {DATA_INT, 0, "NEXTEXP"},
    {DATA_INT, 0, "ATTACKDELAY"},
    {DATA_INT, 0, "MEICHURITSU"},
    {DATA_INT, 0, "CHIMEIRITSU"},
    {DATA_INT, 0, "MAHIRITSU"},
    {DATA_INT, 0, "KAIHIRITSU"},
    {DATA_INT, 0, "BOUGYORITSU"},
    {DATA_INT, 0, "MAHITEIKOU"},
    {DATA_INT, 0, "DOKUTEIKOU"},
    {DATA_INT, 0, "BITRITSU"},
    {DATA_INT, 0, "EXPRITSU"},
    {DATA_INT, 0, "LUCKRITSU"},
    {DATA_INT, 0, "ATTACKZOKUSEI"},
    {DATA_INT, 0, "HPDRAIN"},
    {DATA_INT, 0, "MPDRAIN"},
    {DATA_INT, 0, "CHOHATURITSU"},
    {DATA_INT, 0, "WEAPONRECNO"},
    {DATA_INT, 0, "WEAPONSKILLNO"},
    {DATA_OBJECT_LIST, 0, "DEVICEFOLDER"},
    {DATA_OBJECT_LIST, 0, "DISKFOLDER"},
    {DATA_BOOL_LIST, 50, "CARDLIST"},
    {DATA_OBJECT_LIST, 0, "BANKDEVICE"},
    {DATA_INT, 0, "BANKBIT"},
    {DATA_OBJECT_LIST, 3, "POWERSOCKET"},
    {DATA_STRING_LIST, 0, "POWERSOCKETNAME"},
    {DATA_OBJECT_LIST, 5, "POWERPOCKET"},
    {DATA_OBJECT_LIST, 1, "MAINSLOT"},
    {DATA_OBJECT_LIST, 5, "MAINPOCKET"},
    {DATA_OBJECT_LIST, 1, "SUBSLOT"},
    {DATA_BOOL_LIST, 1024, "BASE_FLAG"},
    {DATA_BOOL_LIST, 12, "BASE_FLAGFOLDER"},
    {DATA_INT_LIST, 16, "BASE_COUNTER"},
    {DATA_BOOL_LIST, 16, "BASE_ISUSE"},
    {DATA_INT_LIST, 16, "BASE_LEVEL"},
    {DATA_INT_LIST, 16, "BASE_EXP"},
    {DATA_INT_LIST, 144, "BASE_SKILL"},
    {DATA_INT_LIST, 176, "BASE_UPCNT"},
    {DATA_INT_LIST, 11, "UPDATA"},
    {DATA_INT_LIST, 7, "DOWNDATA"},
    {DATA_END, 0, ""}
};
const char *g_initialWeaponFields[3] = { "INI_WEAPON1", "INI_WEAPON2", "INI_WEAPON3" };
/* Growth comes in ten bands of levels, a column each: the band's last level, its first, and for points (HP and MP) and
 * attributes what a level of the band adds and what all bands before it have added. A Digimon's own growth is per 100. */
int g_growthBandMaxLevel[10] = { 5, 10, 20, 30, 50, 70, 110, 150, 230, 999 };
int g_pointGrowthBandBase[10] = { 0, 40, 140, 640, 1440, 3840, 7440, 17840, 25040, 34640 };
int g_growthBandStartLevel[10] = { 1, 5, 10, 20, 30, 50, 70, 110, 150, 230 };
int g_pointGrowthBandRate[10] = { 10, 20, 50, 80, 120, 180, 260, 180, 120, 80 };
int g_attributeGrowthBandBase[10] = { 0, 40, 85, 165, 235, 355, 455, 615, 735, 895 };
int g_attributeGrowthBandRate[10] = { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
const char *g_attributeInitialFields[5] = { "STR_INI", "AC_INI", "INT_INI", "MND_INI", "DEX_INI" };
const char *g_attributeGrowthFields[5] = { "STR_GROW", "AC_GROW", "INT_GROW", "MND_GROW", "DEX_GROW" };
const char *g_techniqueFields[6] = { "TECH1", "TECH2", "TECH3", "TECH4", "TECH5", "TECH6" };
const char *g_techniqueLevelFields[6] = { "TECH1_LEVEL", "TECH2_LEVEL", "TECH3_LEVEL", "TECH4_LEVEL", "TECH5_LEVEL", "TECH6_LEVEL" };
/* the skill a technique needs for each of its ranks */
enum { TECHNIQUE_RANKS = 5 };
const char *g_techniqueSkillFields[6][TECHNIQUE_RANKS] = {
    {"TECH1_SKILL1", "TECH1_SKILL2", "TECH1_SKILL3", "TECH1_SKILL4", "TECH1_SKILL5"},
    {"TECH2_SKILL1", "TECH2_SKILL2", "TECH2_SKILL3", "TECH2_SKILL4", "TECH2_SKILL5"},
    {"TECH3_SKILL1", "TECH3_SKILL2", "TECH3_SKILL3", "TECH3_SKILL4", "TECH3_SKILL5"},
    {"TECH4_SKILL1", "TECH4_SKILL2", "TECH4_SKILL3", "TECH4_SKILL4", "TECH4_SKILL5"},
    {"TECH5_SKILL1", "TECH5_SKILL2", "TECH5_SKILL3", "TECH5_SKILL4", "TECH5_SKILL5"},
    {"TECH6_SKILL1", "TECH6_SKILL2", "TECH6_SKILL3", "TECH6_SKILL4", "TECH6_SKILL5"}
};
const char *g_elementNames[4] = { "fire", "ice", "thunder", "dark" };
const char *g_resistanceFields[5] = { "RES_FIRE", "RES_ICE", "RES_THUNDER", "RES_DARK", "RES_POISON" };
const char *g_elementResistanceFields[4] = { "RES_FIRE", "RES_ICE", "RES_THUNDER", "RES_DARK" };
/* How likely a skill rises, by the player's level group and the skill's band: for a hit, for a blocked or useless one and for a
 * critical one. A bug of the original: the middle column is never read, so a hit that did nothing trains as well as any other. */
enum { SKILL_BANDS = 21 };
short g_skillGainTable[4][SKILL_BANDS][3] = {
    {
        {10, 5, 12}, {13, 7, 16}, {16, 9, 21}, {21, 12, 27}, {28, 15, 35}, {37, 20, 46}, {48, 26, 60},
        {62, 34, 78}, {81, 44, 101}, {106, 58, 132}, {132, 72, 165}, {165, 91, 207}, {207, 113, 258}, {258, 142, 323},
        {323, 177, 404}, {404, 222, 505}, {505, 278, 632}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}
    },
    {
        {5, 2, 6}, {6, 3, 8}, {8, 4, 10}, {10, 6, 13}, {14, 7, 17}, {18, 10, 23}, {24, 13, 30},
        {31, 17, 39}, {40, 22, 50}, {53, 29, 66}, {66, 36, 82}, {82, 45, 103}, {103, 56, 129}, {129, 71, 161},
        {161, 88, 202}, {202, 111, 252}, {252, 139, 316}, {316, 173, 395}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}
    },
    {
        {2, 1, 3}, {3, 1, 4}, {4, 2, 5}, {5, 3, 6}, {7, 4, 8}, {9, 5, 11}, {12, 7, 15},
        {15, 9, 19}, {20, 12, 25}, {26, 15, 33}, {33, 19, 41}, {41, 24, 51}, {51, 31, 64}, {64, 38, 80},
        {80, 48, 101}, {101, 60, 126}, {126, 75, 158}, {158, 94, 197}, {205, 123, 256}, {0, 0, 0}, {0, 0, 0}
    },
    {
        {1, 0, 1}, {1, 0, 2}, {2, 1, 2}, {2, 1, 3}, {3, 2, 4}, {4, 2, 5}, {6, 3, 7},
        {7, 4, 9}, {10, 6, 12}, {13, 7, 16}, {16, 9, 20}, {20, 12, 25}, {25, 15, 32}, {32, 19, 40},
        {40, 24, 50}, {50, 30, 63}, {63, 37, 79}, {79, 47, 98}, {102, 61, 128}, {128, 77, 160}, {160, 96, 200}
    }
};
/* the highest skill of each of the 21 bands above */
short g_skillGainThresholds[SKILL_BANDS] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 20, 30, 100, 300, 500, 1000, 2000, 3000, 4000, 6000, 10000 };
const char *g_weaponGrowFields[6] = { "BLUNT_GROW", "SLASH_GROW", "STAB_GROW", "BASH_GROW", "SHOT_GROW", "CRUSH_GROW" };
/* What the RAISE techniques bring a fallen player back with, by the technique's row: the share of the EXP in the backup chip,
 * in percent, and the HP. The chip's BIT come back whole. */
int g_raisePercent[5] = { 59, 68, 77, 86, 95 };
int g_raiseHp[5] = { 100, 400, 1600, 3200, 6400 };
}

/* A player's data list. */
static inline beDataObjList *playerData(beNDMWGameRam *gameRam, int playerNo)
{
    /* read as a plain object list: retail calls igObjectList's get here, not one of the players' own list type */
    return (beDataObjList *)gameRam->_playerDataListList->igObjectList::get(playerNo);
}

/* An item's value in a column of its table. */
static inline int itemInt(beNDMWItemBase *item, beNDMWGameRam *gameRam, const char *column) { return item->getRecordInt(gameRam, column); }
static inline const char *itemString(beNDMWItemBase *item, beNDMWGameRam *gameRam, const char *column) { return item->getRecordString(gameRam, column); }

void beNDMWGameRam::buildDataList(beDataObjList *list, const DataLayoutEntry *layout)
{
    bool done = false;

    for (int i = 0; done == false; i++) {
        const DataLayoutEntry *entry = &layout[i];
        switch (entry->type) {
        case DATA_INT: {
            igSmartPointer<beDataObjInt> record(beDataObjInt::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
            record->setName(entry->name);
            list->append(record.p);
            break;
        }
        case DATA_INT_LIST: {
            igSmartPointer<beDataObjIntList> record(beDataObjIntList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
            record->setName(entry->name);
            record->_data->setCapacity(entry->count);
            record->_data->setCount(entry->count);
            record->_data->setAll(0);
            list->append(record.p);
            break;
        }
        case DATA_BOOL: {
            igSmartPointer<beDataObjBool> record(beDataObjBool::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
            record->setName(entry->name);
            list->append(record.p);
            break;
        }
        case DATA_BOOL_LIST: {
            igSmartPointer<beDataObjBoolList> record(beDataObjBoolList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
            record->setName(entry->name);
            record->_data->setCapacity(entry->count);
            record->_data->setCount(entry->count);
            record->_data->setAll(false);
            list->append(record.p);
            break;
        }
        case DATA_STRING: {
            igSmartPointer<beDataObjString> record(beDataObjString::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
            record->setName(entry->name);
            list->append(record.p);
            break;
        }
        case DATA_STRING_LIST: {
            igSmartPointer<beDataObjStringList> record(beDataObjStringList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
            record->setName(entry->name);
            record->_data->setCapacity(entry->count);
            record->_data->setCount(entry->count);
            record->_data->setAll(0);
            list->append(record.p);
            break;
        }
        case DATA_OBJECT_LIST: {
            igSmartPointer<beDataObjObjectList> record(beDataObjObjectList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
            record->setName(entry->name);
            record->_data->setCapacity(entry->count);
            record->_data->setCount(entry->count);
            record->_data->setAll(0);
            list->append(record.p);
            break;
        }
        case DATA_FLOAT_LIST: {
            igSmartPointer<beDataObjFloatList> record(beDataObjFloatList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
            record->setName(entry->name);
            record->_data->setCapacity(entry->count);
            record->_data->setCount(entry->count);
            record->_data->setAll(0.0f);
            list->append(record.p);
            break;
        }
        case DATA_END:
            done = true;
            break;
        }
    }
    list->setCapacity(list->getCount());
}

/* While it is set, most of the people are missing from the developers' stage, from which any other can be reached. */
enum { FLAG_CLOSE_DEV_STAGE = 960 };

void beNDMWGameRam::resetPlayer(int playerNo)
{
    if (playerNo == 0) {
        _commonDataList->removeAll();
        buildDataList(_commonDataList, g_commonDataLayout);
    }
    if (_playerDataListList->getCount() != MAX_PLAYERS) {
        _playerDataListList->setCapacity(MAX_PLAYERS);
        _playerDataListList->setCount(MAX_PLAYERS);
    }
    igSmartPointer<beDataObjList> data(beDataObjList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
    buildDataList(data, g_playerDataLayout);
    for (int species = 0; species < SPECIES_COUNT; species++) {
        data->searchIntList("BASE_LEVEL")->getData()->set(species, 1);
    }
    for (int species = 0; species < SPECIES_COUNT; species++) {
        for (int skill = 0; skill < SKILL_COUNT; skill++) {
            data->searchIntList("BASE_SKILL")->getData()->set(skill + species * SKILL_COUNT, 1);
        }
    }
    for (int disk = 0; disk < DISK_COUNT; disk++) {
        igSmartPointer<beNDMWItemDisk> item(beNDMWItemDisk::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
        item->set(disk);
        data->searchObjectList("DISKFOLDER")->getData()->append(item);
    }
    if (g_country == COUNTRY_USA) data->searchBoolList("BASE_FLAG")->getData()->set(FLAG_CLOSE_DEV_STAGE, true);
    _playerDataListList->set(playerNo, data.p);
}

void beNDMWGameRam::begin()
{
    beBaseInfoManager::begin();
    {
        igSmartPointer<beDataObjList> common(beDataObjList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
        _commonDataList = common;
    }
    {
        igSmartPointer<beDataObjListList> players(beDataObjListList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
        _playerDataListList = players;
    }
    for (int player = 0; player < MAX_PLAYERS; player++) {
        resetPlayer(player);
    }
}

void beNDMWGameRam::end()
{
    _commonDataList->removeAll();
    _commonDataList->setCapacity(0);
    _playerDataListList->removeAll();
    _playerDataListList->setCapacity(0);
}

/* Forgets the database tables: their getters look each one up again when it is first needed. */
void beNDMWGameRam::prepare()
{
    _dBShinka = 0;
    _dBPcTech = 0;
    _dBWeapon = 0;
    _dBArmor1 = 0;
    _dBArmor2 = 0;
    _dBAbChip = 0;
    _dBEnemy = 0;
    _dBEneatk = 0;
}

/* The game's data comes from no file, so `info` is not looked at: the first call makes the only info with its only row,
 * which takes the messages of the group "GAMERAM". */
bool beNDMWGameRam::appendInfo(igInfo *info)
{
    if (_infoList->_count == 0) {
        igSmartPointer<beNDMWGameRamInfo> gameRamInfo(beNDMWGameRamInfo::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser1, getMemoryPool())));
        igSmartPointer<beNDMWGameRamInfoRam> ram(beNDMWGameRamInfoRam::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser1, getMemoryPool())));
        gameRamInfo->setName("gameram");
        ram->_parentInfo = gameRamInfo;
        ram->_parentManager = this;
        beNDMWGameRamInfoRam *created = ram;
        setState(created, 0);
        ram->_ramNo = 0;
        ram->_isRun = 1;
        gameRamInfo->_ramList->append(ram.p);
        _infoList->append(gameRamInfo.p);
        _messenger->registerReceiverFromInfo(ram, "GAMERAM");
    }
    return false;
}

/* The base class calls this every frame and leaves it to each manager. This one has nothing to do then: it keeps the players'
 * records and works when a message asks it to. */
void beNDMWGameRam::updateRam(beBaseInfoRam *ram)
{
}

int beNDMWGameRam::findSpecies(const char *modelName)
{
    igStringRef name(modelName);
    for (int species = 0; species < SPECIES_COUNT; species++) {
        if (getDBShinka()->getRecordString(species, "MODEL_NAME") == name) {
            return species;
        }
    }
    return 0;
}

void beNDMWGameRam::selectSpecies(int playerNo, int species)
{
    beDataObjList *player = _playerDataListList->get(playerNo);
    player->searchInt("LEVEL");
    player->searchInt("DIGIMONNO")->setData(species);
    const char *modelName = getDBShinka()->getRecordString(species, "MODEL_NAME");
    player->searchString("DIGIMONNAME")->setData(modelName);
    int level = player->searchIntList("BASE_LEVEL")->getData()->get(species);
    player->searchInt("LEVEL")->setData(level);
    int exp = player->searchIntList("BASE_EXP")->getData()->get(species);
    player->searchInt("EXP")->setData(exp);
    int firstSkill = species * SKILL_COUNT;
    for (int skill = 0; skill < SKILL_COUNT; skill++) {
        int value = player->searchIntList("BASE_SKILL")->getData()->get(firstSkill + skill);
        player->searchIntList("SKILL")->getData()->set(skill, value);
    }
    int firstUpcnt = species * UPCNT_COUNT;
    for (int i = 0; i < UPCNT_COUNT; i++) {
        int value = player->searchIntList("BASE_UPCNT")->getData()->get(firstUpcnt + i);
        player->searchIntList("UPCNT")->getData()->set(i, value);
    }
    if (playerNo == 0) {
        igBoolList *flags = player->searchBoolList("BASE_FLAG")->getData();
        _commonDataList->searchBoolList("FLAG")->setData(flags);
        igBoolList *flagFolder = player->searchBoolList("BASE_FLAGFOLDER")->getData();
        _commonDataList->searchBoolList("FLAGFOLDER")->setData(flagFolder);
        igIntList *counter = player->searchIntList("BASE_COUNTER")->getData();
        _commonDataList->searchIntList("COUNTER")->setData(counter);
    }
}

void beNDMWGameRam::storeSpecies(int playerNo)
{
    beDataObjList *player = _playerDataListList->get(playerNo);
    int species = player->searchInt("DIGIMONNO")->getData();
    int value = player->searchInt("LEVEL")->getData();
    player->searchIntList("BASE_LEVEL")->getData()->set(species, value);
    value = player->searchInt("EXP")->getData();
    player->searchIntList("BASE_EXP")->getData()->set(species, value);
    int firstSkill = species * SKILL_COUNT;
    for (int skill = 0; skill < SKILL_COUNT; skill++) {
        int skillValue = player->searchIntList("SKILL")->getData()->get(skill);
        player->searchIntList("BASE_SKILL")->getData()->set(firstSkill + skill, skillValue);
    }
    int firstUpcnt = species * UPCNT_COUNT;
    for (int i = 0; i < UPCNT_COUNT; i++) {
        int upcnt = player->searchIntList("UPCNT")->getData()->get(i);
        player->searchIntList("BASE_UPCNT")->getData()->set(firstUpcnt + i, upcnt);
    }
}

void beNDMWGameRam::giveInitialWeapons(int playerNo)
{
    beDataObjList *player = _playerDataListList->get(playerNo);
    igObjectList *devices = player->searchObjectList("DEVICEFOLDER")->getData();
    int species = player->searchInt("DIGIMONNO")->getData();
    devices->removeAll();
    for (int slot = 0; slot < WEAPON_SLOTS; slot++) {
        igSmartPointer<beNDMWItemWeapon> weapon(beNDMWItemWeapon::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
        weapon->set(getDBShinka()->getRecordInt(species, g_initialWeaponFields[slot]), 0, 0);
        devices->append(weapon.p);
    }
}

void beNDMWGameRam::equipWeapon(int playerNo, bool strongest)
{
    beDataObjList *player = _playerDataListList->get(playerNo);
    igObjectList *devices = player->searchObjectList("DEVICEFOLDER")->getData();

    if (strongest == false) {
        igObjectList *sockets = player->searchObjectList("POWERSOCKET")->getData();
        igStringRefList *names = player->searchStringList("POWERSOCKETNAME")->getData();
        sockets->removeAll();
        names->removeAll();
        int deviceCount = devices->_count;
        for (int i = 0; i < deviceCount; i++) {
            if (sockets->_count == WEAPON_SLOTS) break;
            beNDMWItemBase *item = (beNDMWItemBase *)devices->get(i);
            if (item->_kindNo == ITEM_KIND_WEAPON) {
                sockets->append(item);
                names->append(itemString(item, this, "MODEL"));
                item->_isEquip = 1;
            }
        }
    } else {
        int species = player->searchInt("DIGIMONNO")->getData();
        igIntList *skills = player->searchIntList("SKILL")->getData();
        igObjectList *sockets = player->searchObjectList("POWERSOCKET")->getData();
        igStringRefList *names = player->searchStringList("POWERSOCKETNAME")->getData();
        int deviceCount = devices->_count;
        for (int i = 0; i < deviceCount; i++) {
            beNDMWItemBase *item = (beNDMWItemBase *)devices->get(i);
            if (item->_kindNo == ITEM_KIND_WEAPON) item->_isEquip = 0;
        }
        sockets->setAll(0);
        names->removeAll();
        int bestStrength = 0;
        int bestIndex = -1;
        int count = devices->_count;
        int speciesBit = 1 << species;
        for (int i = 0; i < count; i++) {
            beNDMWItemBase *item = (beNDMWItemBase *)devices->get(i);
            if (item->_kindNo == ITEM_KIND_WEAPON) {
                int fits = speciesBit & item->getRecordInt(this, "SOUBI");
                int skill = item->getRecordInt(this, "SKILL");
                int needed = item->getRecordInt(this, "SKILLPOINT");
                if (fits != 0 && skills->get(skill) >= needed && (bestIndex < 0 || bestStrength < item->getRecordInt(this, "TSUYOSA"))) {
                    bestStrength = item->getRecordInt(this, "TSUYOSA");
                    bestIndex = i;
                }
            }
        }
        if (bestIndex >= 0) {
            beNDMWItemBase *chosen = (beNDMWItemBase *)devices->get(bestIndex);
            sockets->set(0, chosen);
            names->append(itemString(chosen, this, "MODEL"));
            chosen->_isEquip = 1;
        }
    }
}

bool beNDMWGameRam::hasUsableWeapon(int playerNo, int species)
{
    beDataObjList *player = _playerDataListList->get(playerNo);
    igObjectList *devices = player->searchObjectList("DEVICEFOLDER")->getData();
    igIntList *skills;
    int first;
    /* matching construct: natural, compared in place: 1 word differs */
    int current = player->searchInt("DIGIMONNO")->_data;
    if (current == species) {
        skills = player->searchIntList("SKILL")->getData();
        first = 0;
    } else {
        skills = player->searchIntList("BASE_SKILL")->getData();
        first = species * SKILL_COUNT;
    }
    int speciesBit = 1 << species;
    int count = devices->getCount();
    for (int i = 0; i < count; i++) {
        beNDMWItemBase *item = (beNDMWItemBase *)devices->get(i);
        if (item->_kindNo == ITEM_KIND_WEAPON) {
            int fits = speciesBit & item->getRecordInt(this, "SOUBI");
            int skill = item->getRecordInt(this, "SKILL");
            int needed = item->getRecordInt(this, "SKILLPOINT");
            if (fits != 0 && skills->get(first + skill) >= needed) return true;
        }
    }
    return false;
}

void beNDMWGameRam::joinPlayer(int playerNo, const char *modelName)
{
    beDataObjList *common = _commonDataList;
    beDataObjList *player = _playerDataListList->get(playerNo);
    int species = findSpecies(modelName);
    selectSpecies(playerNo, species);
    giveInitialWeapons(playerNo);
    equipWeapon(playerNo, false);
    recomputeStats(playerNo, true);
    player->searchBool("ISUSE")->setData(true);
    player->searchBoolList("BASE_ISUSE")->getData()->set(species, true);
    int joined = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (_playerDataListList->get(i)->searchBool("ISUSE")->getData()) joined++;
    }
    common->searchInt("NINZU")->setData(joined);
}

void beNDMWGameRam::joinPlayerWithName(int playerNo, const char *modelName, igStringRef name)
{
    joinPlayer(playerNo, modelName);
    beDataObjList *player = _playerDataListList->get(playerNo);
    igSmartPointer<beUnicodeObj> unicodeName(beUnicodeObj::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
    unicodeName->allocateBuffer(PLAYER_NAME_LENGTH);
    {
        const char *text = name.p;
        beFont *font = (beFont *)_insight->getManagerByType(beFont::getClassMeta());
        igSmartPointer<beUnicodeObj> converted(font->convertToUnicode(text));
        const unsigned short *from = converted->_buffer;
        unsigned short *to = unicodeName->_buffer;
        int i = 0;
        for (; i < PLAYER_NAME_LENGTH; i++) {
            to[i] = from[i];
            if (from[i] == 0) break;
        }
        for (; i < PLAYER_NAME_LENGTH; i++) to[i] = 0;
    }
    igObjectList *names = player->searchObjectList("PLAYERNAME")->getData();
    if (names->getCount() != 0) names->removeAll();
    names->append(unicodeName.p);
}

void beNDMWGameRam::joinPlayerWithUnicodeName(int playerNo, const char *modelName, igSmartPointer<igObject> name)
{
    joinPlayer(playerNo, modelName);
    igObjectList *names = _playerDataListList->get(playerNo)->searchObjectList("PLAYERNAME")->getData();
    if (names->getCount() != 0) names->removeAll();
    names->append(name.p);
}

void beNDMWGameRam::leavePlayer(int playerNo)
{
    beDataObjList *common = _commonDataList;
    _playerDataListList->get(playerNo)->searchBool("ISUSE")->setData(0);
    int joined = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (_playerDataListList->get(i)->searchBool("ISUSE")->getData()) joined++;
    }
    common->searchInt("NINZU")->setData(joined);
}

/* Changes a player's HP by `delta`, or sets it to `absolute` unless that is NO_ABSOLUTE_HP. False when a delta meets a player
 * without HP. */
bool beNDMWGameRam::changeHp(int playerNo, int delta, int absolute)
{
    beDataObjList *player = playerData(this, playerNo);
    int maxHp = player->searchInt("MHP")->getData();
    int hp = player->searchInt("HP")->getData();
    if (absolute == NO_ABSOLUTE_HP) {
        if (hp == 0) return false;
        hp += delta;
    } else {
        hp = absolute;
    }
    if (hp < 0) hp = 0;
    if (hp > maxHp) hp = maxHp;
    player->searchInt("HP")->setData(hp);
    _messenger->selectReceivers("METERCTRL", "hpmt", playerNo);
    _messenger->appendFloat(100.0f * (float)hp / (float)maxHp);
    _messenger->dispatchSelected("SETPERCENT");
    _messenger->selectReceivers("NUMBERCTRL", "hpnm", playerNo);
    _messenger->appendInt(hp);
    _messenger->dispatchSelected("SETVALUE");
    return true;
}

void beNDMWGameRam::changeMp(int playerNo, int delta)
{
    beDataObjList *player = playerData(this, playerNo);
    int maxMp = player->searchInt("MMP")->getData();
    int mp = player->searchInt("MP")->getData();
    mp += delta;
    if (mp < 0) mp = 0;
    if (mp > maxMp) mp = maxMp;
    player->searchInt("MP")->setData(mp);
    _messenger->selectReceivers("METERCTRL", "mpmt", playerNo);
    _messenger->appendFloat(100.0f * (float)mp / (float)maxMp);
    _messenger->dispatchSelected("SETPERCENT");
    _messenger->selectReceivers("NUMBERCTRL", "mpnm", playerNo);
    _messenger->appendInt(mp);
    _messenger->dispatchSelected("SETVALUE");
}

void beNDMWGameRam::addPowerSocketBonus(beDataObjList *player, int *total, const char *name, bool withRevision)
{
    if (player->searchObjectList("POWERSOCKET")->getData()->_count != 0) {
        beNDMWItemWeapon *item = (beNDMWItemWeapon *)player->searchObjectList("POWERSOCKET")->getData()->get(0);
        if (item != 0) {
            *total += itemInt(item, this, name);
            if (withRevision) *total += item->getRevision();
        }
    }
}

void beNDMWGameRam::addPowerPocketBonus(beDataObjList *player, int *total, const char *name)
{
    int count = player->searchObjectList("POWERPOCKET")->getData()->_count;
    for (int i = 0; i < count; i++) {
        beNDMWItemBase *item = (beNDMWItemBase *)player->searchObjectList("POWERPOCKET")->getData()->get(i);
        if (item != 0) *total += itemInt(item, this, name);
    }
}

void beNDMWGameRam::addMainSlotBonus(beDataObjList *player, int *total, const char *name, bool withRevision)
{
    if (player->searchObjectList("MAINSLOT")->getData()->_count != 0) {
        beNDMWItemBlueArmor *item = (beNDMWItemBlueArmor *)player->searchObjectList("MAINSLOT")->getData()->get(0);
        if (item != 0) {
            *total += itemInt(item, this, name);
            if (withRevision) *total += item->getRevision();
        }
    }
}

void beNDMWGameRam::addMainPocketBonus(beDataObjList *player, int *total, const char *name)
{
    int count = player->searchObjectList("MAINPOCKET")->getData()->_count;
    for (int i = 0; i < count; i++) {
        beNDMWItemBase *item = (beNDMWItemBase *)player->searchObjectList("MAINPOCKET")->getData()->get(i);
        if (item != 0) *total += itemInt(item, this, name);
    }
}

void beNDMWGameRam::addSubSlotBonus(beDataObjList *player, int *total, const char *name, bool withRevision)
{
    if (player->searchObjectList("SUBSLOT")->getData()->_count != 0) {
        beNDMWItemYellowArmor *item = (beNDMWItemYellowArmor *)player->searchObjectList("SUBSLOT")->getData()->get(0);
        if (item != 0) {
            *total += itemInt(item, this, name);
            if (withRevision && strcmp(itemString(item, this, "SHUSEINOURYOKU"), name) == 0) *total += item->getRevision();
        }
    }
}

int beNDMWGameRam::calcMaxPoints(int playerNo, int species, bool isHp)
{
    beDataObjList *player = _playerDataListList->get(playerNo);
    igIntList *upcnts;
    int first;
    int level;
    if (species < 0) {
        species = player->searchInt("DIGIMONNO")->getData();
        upcnts = player->searchIntList("UPCNT")->getData();
        first = 0;
        level = player->searchInt("LEVEL")->getData();
    } else {
        upcnts = player->searchIntList("BASE_UPCNT")->getData();
        first = species * UPCNT_COUNT;
        level = player->searchIntList("BASE_LEVEL")->getData()->get(species);
    }
    int initial;
    int growth;
    int bonus;
    if (isHp) {
        initial = getDBShinka()->getRecordInt(species, "MHP_INI");
        growth = getDBShinka()->getRecordInt(species, "MHP_GROW");
        bonus = upcnts->get(first + UPCNT_HP);
    } else {
        initial = getDBShinka()->getRecordInt(species, "MMP_INI");
        growth = getDBShinka()->getRecordInt(species, "MMP_GROW");
        bonus = upcnts->get(first + UPCNT_MP);
    }
    int band;
    for (band = 0;; band++) {
        if (g_growthBandMaxLevel[band] >= level) break;
    }
    int result = bonus + (initial + growth * (g_pointGrowthBandBase[band] + g_pointGrowthBandRate[band] * (level - g_growthBandStartLevel[band])) / 100);
    if (result > MAX_POINTS) result = MAX_POINTS;
    return result;
}

int beNDMWGameRam::calcAttribute(int playerNo, int species, Attribute attribute)
{
    beDataObjList *player = _playerDataListList->get(playerNo);
    igIntList *upcnts;
    int first;
    int level;
    if (species < 0) {
        species = player->searchInt("DIGIMONNO")->getData();
        upcnts = player->searchIntList("UPCNT")->getData();
        first = 0;
        level = player->searchInt("LEVEL")->getData();
    } else {
        upcnts = player->searchIntList("BASE_UPCNT")->getData();
        first = species * UPCNT_COUNT;
        level = player->searchIntList("BASE_LEVEL")->getData()->get(species);
    }
    int initial = getDBShinka()->getRecordInt(species, g_attributeInitialFields[attribute]);
    int growth = getDBShinka()->getRecordInt(species, g_attributeGrowthFields[attribute]);
    int bonus = upcnts->get(first + UPCNT_ATTRIBUTES + attribute);
    int band;
    for (band = 0;; band++) {
        if (g_growthBandMaxLevel[band] >= level) break;
    }
    int result = bonus + (initial + growth * (g_attributeGrowthBandBase[band] + g_attributeGrowthBandRate[band] * (level - g_growthBandStartLevel[band])) / 100);
    if (result > MAX_ATTRIBUTE) result = MAX_ATTRIBUTE;
    return result;
}

/* Works out a player's derived values, with or without what the equipment adds. */
void beNDMWGameRam::recomputeStats(int playerNo, bool withEquipment)
{
    beDataObjList *player = _playerDataListList->get(playerNo);
    int species = player->searchInt("DIGIMONNO")->getData();
    int level = player->searchInt("LEVEL")->getData();
    bool revived = false;

    int mhp = calcMaxPoints(playerNo, -1, true);
    mhp += player->searchIntList("UPDATA")->getData()->get(UP_MHP);
    if (withEquipment) {
        addMainSlotBonus(player, &mhp, "MAXHP", false);
        addSubSlotBonus(player, &mhp, "MAXHP", false);
    }
    if (mhp > MAX_POINTS) mhp = MAX_POINTS;
    player->searchInt("MHP")->setData(mhp);
    int curHp = player->searchInt("HP")->getData();
    if (curHp == 0) revived = true;
    if (curHp == 0 || mhp < curHp) player->searchInt("HP")->setData(mhp);

    int mmp = calcMaxPoints(playerNo, -1, false);
    if (withEquipment) {
        addMainSlotBonus(player, &mmp, "MAXMP", false);
        addSubSlotBonus(player, &mmp, "MAXMP", false);
    }
    if (mmp > MAX_POINTS) mmp = MAX_POINTS;
    player->searchInt("MMP")->setData(mmp);
    int curMp = player->searchInt("MP")->getData();
    if (revived || mmp < curMp) player->searchInt("MP")->setData(mmp);

    int tsuyosa = calcAttribute(playerNo, -1, ATTRIBUTE_TSUYOSA);
    tsuyosa += player->searchIntList("UPDATA")->getData()->get(UP_TSUYOSA);
    tsuyosa -= player->searchIntList("DOWNDATA")->getData()->get(DOWN_TSUYOSA);
    if (withEquipment) {
        addPowerSocketBonus(player, &tsuyosa, "TSUYOSA", true);
        addPowerPocketBonus(player, &tsuyosa, "TSUYOSA");
        addSubSlotBonus(player, &tsuyosa, "TSUYOSA", true);
    }
    CLAMP_ATTR(tsuyosa)
    player->searchInt("TSUYOSA")->setData(tsuyosa);

    int mamori = calcAttribute(playerNo, -1, ATTRIBUTE_MAMORI);
    mamori += player->searchIntList("UPDATA")->getData()->get(UP_MAMORI);
    mamori -= player->searchIntList("DOWNDATA")->getData()->get(DOWN_MAMORI);
    if (withEquipment) {
        addMainSlotBonus(player, &mamori, "MAMORI", true);
        addSubSlotBonus(player, &mamori, "MAMORI", true);
    }
    CLAMP_ATTR(mamori)
    player->searchInt("MAMORI")->setData(mamori);

    int kashikosa = calcAttribute(playerNo, -1, ATTRIBUTE_KASHIKOSA);
    if (withEquipment) {
        addPowerSocketBonus(player, &kashikosa, "KASHIKOSA", false);
        addPowerPocketBonus(player, &kashikosa, "KASHIKOSA");
        addMainSlotBonus(player, &kashikosa, "KASHIKOSA", false);
        addMainPocketBonus(player, &kashikosa, "KASHIKOSA");
        addSubSlotBonus(player, &kashikosa, "KASHIKOSA", true);
    }
    CLAMP_ATTR(kashikosa)
    player->searchInt("KASHIKOSA")->setData(kashikosa);

    int seishin = calcAttribute(playerNo, -1, ATTRIBUTE_SEISHIN);
    if (withEquipment) {
        addPowerSocketBonus(player, &seishin, "SEISHIN", false);
        addPowerPocketBonus(player, &seishin, "SEISHIN");
        addMainSlotBonus(player, &seishin, "SEISHIN", false);
        addMainPocketBonus(player, &seishin, "SEISHIN");
        /* A bug of the original: the other attributes a board can raise pass true here, for its revision; so the Mana Boards'
         * revisions do nothing. */
        addSubSlotBonus(player, &seishin, "SEISHIN", false);
    }
    CLAMP_ATTR(seishin)
    player->searchInt("SEISHIN")->setData(seishin);

    int subayasa = calcAttribute(playerNo, -1, ATTRIBUTE_SUBAYASA);
    subayasa += player->searchIntList("UPDATA")->getData()->get(UP_SUBAYASA);
    subayasa -= player->searchIntList("DOWNDATA")->getData()->get(DOWN_SUBAYASA);
    if (withEquipment) {
        addPowerSocketBonus(player, &subayasa, "SUBAYASA", false);
        addPowerPocketBonus(player, &subayasa, "SUBAYASA");
        addMainSlotBonus(player, &subayasa, "SUBAYASA", false);
        addMainPocketBonus(player, &subayasa, "SUBAYASA");
        addSubSlotBonus(player, &subayasa, "SUBAYASA", true);
    }
    CLAMP_ATTR(subayasa)
    player->searchInt("SUBAYASA")->setData(subayasa);

    int fire = getDBShinka()->getRecordInt(species, "RES_FIRE");
    fire += player->searchIntList("UPCNT")->getData()->get(UPCNT_FIRE);
    fire += player->searchIntList("UPDATA")->getData()->get(UP_FIRE);
    if (withEquipment) {
        addMainSlotBonus(player, &fire, "RES_FIRE", false);
        addMainPocketBonus(player, &fire, "RES_FIRE");
        addSubSlotBonus(player, &fire, "RES_FIRE", true);
    }
    CLAMP_ATTR(fire)
    player->searchInt("HONOOTEIKO")->setData(fire);
    int ice = getDBShinka()->getRecordInt(species, "RES_ICE");
    ice += player->searchIntList("UPCNT")->getData()->get(UPCNT_ICE);
    ice += player->searchIntList("UPDATA")->getData()->get(UP_ICE);
    if (withEquipment) {
        addMainSlotBonus(player, &ice, "RES_ICE", false);
        addMainPocketBonus(player, &ice, "RES_ICE");
        addSubSlotBonus(player, &ice, "RES_ICE", true);
    }
    CLAMP_ATTR(ice)
    player->searchInt("KOORITEIKO")->setData(ice);
    int thunder = getDBShinka()->getRecordInt(species, "RES_THUNDER");
    thunder += player->searchIntList("UPCNT")->getData()->get(UPCNT_THUNDER);
    thunder += player->searchIntList("UPDATA")->getData()->get(UP_THUNDER);
    if (withEquipment) {
        addMainSlotBonus(player, &thunder, "RES_THUNDER", false);
        addMainPocketBonus(player, &thunder, "RES_THUNDER");
        addSubSlotBonus(player, &thunder, "RES_THUNDER", true);
    }
    CLAMP_ATTR(thunder)
    player->searchInt("KAMINARITEIKO")->setData(thunder);
    int dark = getDBShinka()->getRecordInt(species, "RES_DARK");
    dark += player->searchIntList("UPCNT")->getData()->get(UPCNT_DARK);
    dark += player->searchIntList("UPDATA")->getData()->get(UP_DARK);
    if (withEquipment) {
        addMainSlotBonus(player, &dark, "RES_DARK", false);
        addMainPocketBonus(player, &dark, "RES_DARK");
        addSubSlotBonus(player, &dark, "RES_DARK", true);
    }
    CLAMP_ATTR(dark)
    player->searchInt("YAMITEIKO")->setData(dark);

    /* the techniques the level and the skills allow, each in the highest rank */
    {
        igObjectList *techniques = player->searchObjectList("WAZALIST")->getData();
        techniques->removeAll();
        for (int slot = 0; slot < TECHNIQUE_COUNT; slot++) {
            int technique = getDBShinka()->getRecordInt(species, g_techniqueFields[slot]);
            int skill = getDBPcTech()->getRecordInt(technique, "SKILL");
            int skillPoints = player->searchIntList("SKILL")->getData()->get(skill);
            if (getDBShinka()->getRecordInt(species, g_techniqueLevelFields[slot]) <= level) {
                for (int rank = TECHNIQUE_RANKS - 1; rank >= 0; rank--) {
                    if (getDBShinka()->getRecordInt(species, g_techniqueSkillFields[slot][rank]) <= skillPoints) {
                        igSmartPointer<beNDMWItemWaza> item(beNDMWItemWaza::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
                        item->set(technique + rank, technique);
                        techniques->append(item.p);
                        break;
                    }
                }
            }
        }
    }
    /* the experience of the next level: 200 for each level so far, and level + 140 times its square */
    int nextExp = level == MAX_LEVEL ? 0 : level * 200 + (level + 140) * (level * level);
    player->searchInt("NEXTEXP")->setData(nextExp);

    /* the rates of the fight, which only the equipment and techniques give */
    if (withEquipment) {
        int delay, hitRate, critRate, paralysisRate, evadeRate, guardRate;
        int paralysisResist, poisonResist, bitRate, expRate;
        bool found;
        int luckRate;
        delay = player->searchIntList("DOWNDATA")->getData()->get(DOWN_DELAY);
        addPowerSocketBonus(player, &delay, "DELAY", false);
        if (delay > MAX_DELAY) delay = MAX_DELAY;
        player->searchInt("ATTACKDELAY")->setData(delay);
        hitRate = 0;
        addPowerSocketBonus(player, &hitRate, "MEICHURITSU", false);
        player->searchInt("MEICHURITSU")->setData(hitRate);
        critRate = 0;
        critRate += player->searchIntList("UPDATA")->getData()->get(UP_CHIMEIRITSU);
        critRate -= player->searchIntList("DOWNDATA")->getData()->get(DOWN_CHIMEIRITSU);
        addPowerSocketBonus(player, &critRate, "CHIMEIRITSU", false);
        addPowerPocketBonus(player, &critRate, "CHIMEIRITSU");
        if (critRate <= 0) critRate = 1;
        player->searchInt("CHIMEIRITSU")->setData(critRate);
        paralysisRate = 0;
        addPowerSocketBonus(player, &paralysisRate, "MAHIRITSU", false);
        player->searchInt("MAHIRITSU")->setData(paralysisRate);
        evadeRate = 0;
        evadeRate += player->searchIntList("UPDATA")->getData()->get(UP_KAIHIRITSU);
        evadeRate -= player->searchIntList("DOWNDATA")->getData()->get(DOWN_KAIHIRITSU);
        addMainPocketBonus(player, &evadeRate, "CHOHATURITSU");
        if (evadeRate <= 0) evadeRate = 1;
        player->searchInt("KAIHIRITSU")->setData(evadeRate);
        guardRate = 0;
        addMainSlotBonus(player, &guardRate, "BOUGYORITSU", false);
        player->searchInt("BOUGYORITSU")->setData(guardRate);
        paralysisResist = 0;
        /* A bug of the original: a stun raises both its chance and its time by this value. So the Speed techniques' UP_MAHI makes
         * the player easier to stun, and the armour's values, all below 0, are thrown away by the test. */
        paralysisResist += player->searchIntList("UPDATA")->getData()->get(UP_MAHI);
        paralysisResist -= player->searchIntList("DOWNDATA")->getData()->get(DOWN_MAHI);
        addMainSlotBonus(player, &paralysisResist, "MAHITEIKOU", false);
        if (paralysisResist <= 0) paralysisResist = 1;
        player->searchInt("MAHITEIKOU")->setData(paralysisResist);
        poisonResist = 0;
        addMainSlotBonus(player, &poisonResist, "DOKUTEIKOU", false);
        player->searchInt("DOKUTEIKOU")->setData(poisonResist);
        bitRate = 0;
        addSubSlotBonus(player, &bitRate, "BITRITSU", false);
        player->searchInt("BITRITSU")->setData(bitRate);
        expRate = 0;
        addSubSlotBonus(player, &expRate, "EXPRITSU", false);
        player->searchInt("EXPRITSU")->setData(expRate);
        /* A bug of the original: nothing reads LUCKRITSU, which only the Talis of Chaos raises. */
        luckRate = 0;
        addSubSlotBonus(player, &luckRate, "LUCKRITSU", false);
        player->searchInt("LUCKRITSU")->setData(luckRate);

        /* the element of the attack: the first chip in the weapon that has one */
        player->searchInt("ATTACKZOKUSEI")->setData(ELEMENT_NONE);
        found = false;
        int pocketCount = player->searchObjectList("POWERPOCKET")->getData()->_count;
        for (int i = 0; i < pocketCount; i++) {
            beNDMWItemBase *item = (beNDMWItemBase *)player->searchObjectList("POWERPOCKET")->getData()->get(i);
            if (item != 0) {
                const char *attribute = itemString(item, this, "ZOKUSEI");
                for (int element = ELEMENT_FIRE; element < 4; element++) {
                    if (strcmp(attribute, g_elementNames[element]) == 0) {
                        player->searchInt("ATTACKZOKUSEI")->setData(element);
                        found = true;
                        break;
                    }
                }
                if (found) break;
            }
        }
        {
            int hpDrain, mpDrain;
            hpDrain = 0;
            addPowerPocketBonus(player, &hpDrain, "HPDRAIN");
            player->searchInt("HPDRAIN")->setData(hpDrain);
            mpDrain = 0;
            addPowerPocketBonus(player, &mpDrain, "MPDRAIN");
            player->searchInt("MPDRAIN")->setData(mpDrain);
        }
        player->searchInt("CHOHATURITSU")->setData(player->searchInt("KAIHIRITSU")->getData());
    }

    /* the weapon's number and skill, and the models of what the hands hold */
    if (withEquipment) {
        beNDMWItemBase *weapon = (beNDMWItemBase *)player->searchObjectList("POWERSOCKET")->getData()->get(0);
        int weaponRecNo = 0;
        int weaponSkill = 0;
        if (weapon != 0) {
            weaponRecNo = weapon->_recNo;
            weaponSkill = itemInt(weapon, this, "SKILL");
        }
        player->searchInt("WEAPONRECNO")->setData(weaponRecNo);
        player->searchInt("WEAPONSKILLNO")->setData(weaponSkill);

        igObjectList *sockets = player->searchObjectList("POWERSOCKET")->getData();
        igStringRefList *names = player->searchStringList("POWERSOCKETNAME")->getData();
        names->removeAll();
        int count = sockets->_count;
        for (int i = 0; i < count; i++) {
            beNDMWItemBase *item = (beNDMWItemBase *)sockets->get(i);
            if (item != 0) names->append(itemString(item, this, "MODEL"));
        }
    }
}

/* The database row of the technique with base number `baseNo` among the player's; without it `row` keeps its value. */
void beNDMWGameRam::findTechniqueRow(beDataObjList *player, int baseNo, int *row)
{
    igObjectList *techniques = player->searchObjectList("WAZALIST")->getData();
    int i;
    beNDMWItemWaza *technique;
    int count = techniques->_count;
    for (i = 0; i < count; i++) {
        technique = (beNDMWItemWaza *)techniques->get(i);
        if (baseNo == technique->_baseNo) {
            *row = technique->_recNo;
            return;
        }
    }
}

/* The members of messenger group `group` within 30 units of `center` that have HP, without `excluded`. */
igSmartPointer<igIntList> beNDMWGameRam::collectNearbyNonzeroHp(const char *group, int excluded, const igVec3f *center)
{
    igSmartPointer<igIntList> nearby(igIntList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser1, getMemoryPool())));
    _messenger->sendGroup(group, "GETMATRIX");
    int count = _messenger->getIntCount();
    for (int i = 0; i < count; i++) {
        int member = _messenger->getInt(i);
        if (member != excluded) {
            igVec3f offset;
            _messenger->getMatrix(i).getTranslation(offset);
            offset -= *center;
            if (offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2] < NEARBY_RADIUS_SQUARED) {
                _messenger->pushArgContext();
                _messenger->selectReceivers(group, 0, member);
                _messenger->setRunCheck(1);
                _messenger->dispatchSelected("GETHP");
                if (_messenger->getInt(0) != 0) nearby->append(member);
                _messenger->popArgContext();
            }
        }
    }
    return nearby;
}


/* The amounts an enemy's down effects take off its values. */
static inline igIntList *downData(beNDMWMdlPEBaseInfoWork *work) { return work->_downDataList; }

/* The list of moves of the model behind `ram`, found in its part "ONE", where a model keeps its work. This is
 * ram->getData("ONE") written out: a row without parts first gets an empty list.
 * matching construct: with the call itself onMessage comes out 104 bytes shorter */
static inline beModelCtrlMoveObjectList *moveObjects(beBaseInfoRam *ram)
{
    if (ram->_dataList == 0) {
        igSmartPointer<beBaseInfoDataList> dataList(beBaseInfoDataList::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser1, ram->getMemoryPool())));
        ram->_dataList = dataList;
    }
    beModelCtrlInfoWork *work = ((beModelCtrlInfoRamData *)ram->_dataList->search((igStringMetaField *)igNamedObject::k_name, "ONE"))->_work;
    return work->_moveObjectList;
}

/* Whether move `index` of a model is running. */
static inline unsigned char isMoveRunning(beModelCtrlMoveObjectList *moves, int index) { return moves->get(index)->_isRun; }

/* The disk with record number `recNo` in a disk folder. */
static inline beNDMWItemDisk *findDisk(igObjectList *disks, int recNo)
{
    return (beNDMWItemDisk *)disks->get(beNDMWItemBase::indexOfRecNo(disks, recNo));
}

/* A skill rises by attacks only while it is below this limit. Each level adds 30 to the limit up to level 36, 20 up to 107, 10 up to
 * 227 and 8 from there on; the numbers added at the end only make each piece go on where the last one stopped. */
static inline int skillLimit(int level)
{
    return level < 37 ? level * 30
                   : level < 108 ? level * 20 + 360
                   : level < 228 ? level * 10 + 1430
                   : level * 8 + 1884;
}
/* The same four ranges of levels, as the row of the skill gain table. */
static inline int levelGroupOf(int level) { return level < 37 ? 0 : level < 108 ? 1 : level < 228 ? 2 : 3; }

/* A string reference's text. */
static inline const char *textOf(const igStringRef &text) { return text; }

/* The common data list. */
static inline beDataObjList *commonDataList(beNDMWGameRam *gameRam) { return gameRam->_commonDataList; }

/* The game's random number generator. */
static inline igRandomNumber *randomNumber(beNDMWGameRam *gameRam)
{
    return gameRam->_system->_random;
}

/* The operation word of a CTRLITEM message. */
enum ItemOperation { ITEMOP_SET, ITEMOP_CLR, ITEMOP_IS, ITEMOP_ISMAX, ITEMOP_ISEQUIP, ITEMOP_GET, ITEMOP_ADD };

/* How an enemy attack record (the eneatk table's TYPE) computes its damage. */
enum EnemyAttackType { ENEATK_PHYSICAL, ENEATK_MAGIC, ENEATK_MAXHPRATIO };

/* The messages of the group "GAMERAM", in the order of the cases. `player` is a player's number, 0 to 3, `species` the
 * name of its model; -> is what the message answers.
 *
 * Data lists
 *   GETCOMMON                               -> the list all players share
 *   GETPLAYER player, GETPLAYER1 to 4       -> the player's own list
 *   RECALCPLAYER player [apply]             computes the player's values anew
 * Species and weapons
 *   BASE2CURRENT player, species            the player becomes this species, with the level, skills ... it had
 *   CURRENT2BASE player                     keeps the level, skills ... of the present species
 *   WEAPONEQUIPCHECK player, species number -> whether the player has a weapon this species can use
 *   WEAPONEQUIPSTRONG player                equips the strongest weapon
 * Coming and going
 *   GAMEDATAINIT player                     a new player's data
 *   GAMESTART player, species, name         the player joins; the name is a string or a Unicode string object
 *   GAMEREMOVE player                       the player leaves
 *   DEADRESTART                             fills the HP and MP of everyone who plays
 * Values and folders
 *   ADDHP player, amount [effect [the HP itself]]
 *   ADDMP player, amount [effect]           `effect` shows the healing effect
 *   CTRLPLAYER value, operation, player, amount
 *                                           EXP: SET, ADD; HP: GETHP, GETMHP; MP: GETMP, GETMMP -> the value
 *   CTRLITEM folder, operation, table, player, record, revision, pocket or amount
 *                                           folders DEVICE, DISK, FLAG and BIT -> whether it could be done or is so
 * Fighting
 *   DISPFIGHTDATA on
 *   FIGHTCALC command, ...                  the formulas of the fight; its commands are listed there
 * The backup chip
 *   BKCHIPBITEXP player                     moves the player's bits and a part of the experience into the chip */
bool beNDMWGameRam::onMessage(beBaseInfoRam *ram, beMessengerWork *message)
{
    unsigned int messageId = _messenger->resolveEnumValue(getMessageMetaEnum(), message->getMessage());
    switch (messageId) {

    /* --- the data lists --- */
    case GETCOMMON: {
        beDataObjList *commonData = commonDataList(this);
        _messenger->appendObject(commonData);
        return true;
    }
    case GETPLAYER: {
        int playerIndex = _messenger->getInt(0);
        beDataObjList *player = playerData(this, playerIndex);
        _messenger->appendObject(player);
        return true;
    }
    case GETPLAYER1: {
        beDataObjList *player = playerData(this, 0);
        _messenger->appendObject(player);
        return true;
    }
    case GETPLAYER2: {
        beDataObjList *player = playerData(this, 1);
        _messenger->appendObject(player);
        return true;
    }
    case GETPLAYER3: {
        beDataObjList *player = playerData(this, 2);
        _messenger->appendObject(player);
        return true;
    }
    case GETPLAYER4: {
        beDataObjList *player = playerData(this, 3);
        _messenger->appendObject(player);
        return true;
    }
    case RECALCPLAYER: {
        int playerIndex = _messenger->getInt(0);
        bool apply = true;
        if (_messenger->getBoolCount() != 0) {
            apply = _messenger->getBool(0);
        }
        recomputeStats(playerIndex, apply);
        return true;
    }

    /* --- species and weapons --- */
    case BASE2CURRENT: {
        int playerIndex = _messenger->getInt(0);
        const char *speciesName = _messenger->getString(0);
        int species = findSpecies(speciesName);
        selectSpecies(playerIndex, species);
        return true;
    }
    case CURRENT2BASE: {
        int playerIndex = _messenger->getInt(0);
        storeSpecies(playerIndex);
        return true;
    }
    case WEAPONEQUIPCHECK: {
        int playerIndex = _messenger->getInt(0);
        int species = _messenger->getInt(1);
        _messenger->appendBool(hasUsableWeapon(playerIndex, species));
        return true;
    }
    case WEAPONEQUIPSTRONG: {
        int playerIndex = _messenger->getInt(0);
        equipWeapon(playerIndex, true);
        return true;
    }

    /* --- coming and going --- */
    case GAMEDATAINIT: {
        int playerIndex = _messenger->getInt(0);
        resetPlayer(playerIndex);
        return true;
    }
    case GAMESTART: {
        int playerIndex = _messenger->getInt(0);
        const char *modelName = _messenger->getString(0);
        if (_messenger->getObjectCount() == 1) {
            igSmartPointer<igObject> unicodeName(_messenger->getObject(0));
            /* matching construct: natural, `unicodeName` itself: 2 words differ (a call to the copy constructor's retain) */
            joinPlayerWithUnicodeName(playerIndex, modelName, igSmartPointer<igObject>(unicodeName.p));
        } else if (_messenger->getStringCount() == 2) {
            const char *name = _messenger->getString(1);
            joinPlayerWithName(playerIndex, modelName, name);
        }
        return true;
    }
    case GAMEREMOVE: {
        int playerIndex = _messenger->getInt(0);
        leavePlayer(playerIndex);
        return true;
    }
    case DEADRESTART: {
        for (int playerIndex = 0; playerIndex < MAX_PLAYERS; playerIndex++) {
            beDataObjList *player = playerData(this, playerIndex);
            if (player->searchBool("ISUSE")->getData()) {
                player->searchInt("HP")->setData(player->searchInt("MHP")->getData());
                player->searchInt("MP")->setData(player->searchInt("MMP")->getData());
            }
        }
        return true;
    }

    /* --- values and folders --- */
    case ADDHP: {
        int playerIndex = _messenger->getInt(0);
        int delta = _messenger->getInt(1);
        int showEffect = _messenger->getIntCount() < 3 ? 0 : _messenger->getInt(2);
        int absoluteHp = _messenger->getIntCount() < 4 ? NO_ABSOLUTE_HP : _messenger->getInt(3);
        if (changeHp(playerIndex, delta, absoluteHp) && showEffect != 0) {
            beDataObjList *player = playerData(this, playerIndex);
            const char *digimonName = player->searchString("DIGIMONNAME")->getData();
            _messenger->prepareDelayedSelection("PLAYER", digimonName, playerIndex);
            _messenger->appendString("x_250healhit00");
            _messenger->appendString("SQ_HEALEFONLY");
            _messenger->appendFloat(1.0f);
            _messenger->appendVec3(igVec3f(g_vec3Zero));
            _messenger->appendBool(false);
            _messenger->appendBool(true);
            _messenger->enqueueSelected("SETEFFECT", 1);
        }
        return true;
    }
    case ADDMP: {
        int playerIndex = _messenger->getInt(0);
        int delta = _messenger->getInt(1);
        int showEffect = 0;
        if (_messenger->getIntCount() == 3) {
            showEffect = _messenger->getInt(2);
        }
        changeMp(playerIndex, delta);
        if (showEffect != 0) {
            beDataObjList *player = playerData(this, playerIndex);
            const char *digimonName = player->searchString("DIGIMONNAME")->getData();
            _messenger->prepareDelayedSelection("PLAYER", digimonName, playerIndex);
            _messenger->appendString("x_250healhit00");
            _messenger->appendString("SQ_HEALEFONLY");
            _messenger->appendFloat(1.0f);
            _messenger->appendVec3(igVec3f(g_vec3Zero));
            _messenger->appendBool(false);
            _messenger->appendBool(true);
            _messenger->enqueueSelected("SETEFFECT", 1);
        }
        return true;
    }
    case CTRLPLAYER: {
        const char *field = _messenger->getString(0);
        int result = 0;
        if (strcmp(field, "EXP") == 0) {
            const char *operation = _messenger->getString(1);
            int playerIndex = _messenger->getInt(0);
            int value = _messenger->getInt(1);
            beDataObjInt *exp = playerData(this, playerIndex)->searchInt("EXP");
            if (strcmp(operation, "SET") == 0) {
                exp->setData(value);
            } else if (strcmp(operation, "ADD") == 0) {
                exp->setData(value + exp->getData());
            }
        } else if (strcmp(field, "HP") == 0) {
            const char *query = _messenger->getString(1);
            int playerIndex = _messenger->getInt(0);
            beDataObjList *player = playerData(this, playerIndex);
            if (strcmp(query, "GETHP") == 0) {
                result = player->searchInt("HP")->getData();
            } else if (strcmp(query, "GETMHP") == 0) {
                result = player->searchInt("MHP")->getData();
            }
        } else if (strcmp(field, "MP") == 0) {
            const char *query = _messenger->getString(1);
            int playerIndex = _messenger->getInt(0);
            beDataObjList *player = playerData(this, playerIndex);
            if (strcmp(query, "GETMP") == 0) {
                result = player->searchInt("MP")->getData();
            } else if (strcmp(query, "GETMMP") == 0) {
                result = player->searchInt("MMP")->getData();
            }
        }
        _messenger->clearInt();
        _messenger->appendInt(result);
        return true;
    }
    case CTRLITEM: {
        const char *category = _messenger->getString(0);
        const char *operationName = _messenger->getString(1);
        const char *tableName = _messenger->getString(2);
        int playerIndex = _messenger->getInt(0);
        int recNo = _messenger->getInt(1);
        int revision = _messenger->getInt(2);
        int pocketOrAmount = _messenger->getInt(3);
        int operation;
        if (strcmp(operationName, "SET") == 0) {
            operation = ITEMOP_SET;
        } else if (strcmp(operationName, "CLR") == 0) {
            operation = ITEMOP_CLR;
        } else if (strcmp(operationName, "IS") == 0) {
            operation = ITEMOP_IS;
        } else if (strcmp(operationName, "ISMAX") == 0) {
            operation = ITEMOP_ISMAX;
        } else if (strcmp(operationName, "ISEQUIP") == 0) {
            operation = ITEMOP_ISEQUIP;
        } else if (strcmp(operationName, "GET") == 0) {
            operation = ITEMOP_GET;
        } else if (strcmp(operationName, "ADD") == 0) {
            operation = ITEMOP_ADD;
        } else {
            return true;
        }
        if (strcmp(category, "DEVICE") == 0) {
            beDataObjList *player = playerData(this, playerIndex);
            igObjectList *items = player->searchObjectList("DEVICEFOLDER")->getData();
            int itemKind = ITEM_KIND_WEAPON;
            if (operation != ITEMOP_ISMAX) {
                if (strcmp(tableName, "weapon") == 0) {
                    itemKind = ITEM_KIND_WEAPON;
                } else if (strcmp(tableName, "armor1") == 0) {
                    itemKind = ITEM_KIND_BLUE_ARMOR;
                } else if (strcmp(tableName, "armor2") == 0) {
                    itemKind = ITEM_KIND_YELLOW_ARMOR;
                } else if (strcmp(tableName, "abChip") == 0) {
                    itemKind = ITEM_KIND_ABILITY_CHIP;
                } else {
                    return true;
                }
            }
            switch (operation) {
            case ITEMOP_SET: {
                if (items->_count == MAX_DEVICES) {
                    _messenger->appendBool(false);
                } else {
                    switch (itemKind) {
                    case ITEM_KIND_WEAPON: {
                        igSmartPointer<beNDMWItemWeapon> item(beNDMWItemWeapon::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
                        item->set(recNo, pocketOrAmount, revision);
                        items->append(item.p);
                        break;
                    }
                    case ITEM_KIND_BLUE_ARMOR: {
                        igSmartPointer<beNDMWItemBlueArmor> item(beNDMWItemBlueArmor::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
                        item->set(recNo, pocketOrAmount, revision);
                        items->append(item.p);
                        break;
                    }
                    case ITEM_KIND_YELLOW_ARMOR: {
                        igSmartPointer<beNDMWItemYellowArmor> item(beNDMWItemYellowArmor::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
                        item->set(recNo, revision);
                        items->append(item.p);
                        break;
                    }
                    case ITEM_KIND_ABILITY_CHIP: {
                        igSmartPointer<beNDMWItemAbilityChip> item(beNDMWItemAbilityChip::_instantiateRefFromPool(choosePool(kIGMemoryPoolHandleUser0, getMemoryPool())));
                        item->set(recNo);
                        items->append(item.p);
                        break;
                    }
                    }
                    _messenger->appendBool(true);
                }
                break;
            }
            case ITEMOP_CLR: {
                int itemCount = items->getCount();
                bool removed = false;
                for (int i = 0; i < itemCount; i++) {
                    beNDMWItemBase *item = (beNDMWItemBase *)items->getArray()[i];
                    if (itemKind == item->_kindNo && recNo == item->_recNo && !item->_isEquip) {
                        items->remove(i);
                        removed = true;
                        break;
                    }
                }
                _messenger->appendBool(removed);
                break;
            }
            case ITEMOP_IS: {
                int itemCount = items->getCount();
                for (int i = 0; i < itemCount; i++) {
                    beNDMWItemBase *item = (beNDMWItemBase *)items->getArray()[i];
                    if (itemKind == item->_kindNo && recNo == item->_recNo) {
                        _messenger->appendBool(true);
                        return true;
                    }
                }
                _messenger->appendBool(false);
                break;
            }
            case ITEMOP_ISMAX: {
                if (items->_count == MAX_DEVICES) {
                    _messenger->appendBool(true);
                } else {
                    _messenger->appendBool(false);
                }
                break;
            }
            case ITEMOP_ISEQUIP: {
                int itemCount = items->getCount();
                bool equipped = false;
                for (int i = 0; i < itemCount; i++) {
                    beNDMWItemBase *item = (beNDMWItemBase *)items->getArray()[i];
                    if (itemKind == item->_kindNo && recNo == item->_recNo && item->_isEquip) {
                        equipped = true;
                        break;
                    }
                }
                _messenger->appendBool(equipped);
                break;
            }
            }
        } else if (strcmp(category, "DISK") == 0) {
            beDataObjList *player = playerData(this, playerIndex);
            igObjectList *disks = player->searchObjectList("DISKFOLDER")->getData();
            switch (operation) {
            case ITEMOP_SET: {
                beNDMWItemDisk *disk = findDisk(disks, recNo);
                int owned = disk->_kazu;
                if (owned == MAX_DISKS) {
                    _messenger->appendBool(false);
                } else {
                    int total = owned + pocketOrAmount;
                    if (total <= MAX_DISKS) {
                        disk->_kazu = total;
                    } else {
                        disk->_kazu = MAX_DISKS;
                    }
                    _messenger->appendBool(true);
                }
                break;
            }
            case ITEMOP_CLR: {
                beNDMWItemDisk *disk = findDisk(disks, recNo);
                int owned = disk->_kazu;
                if (owned == 0) {
                    _messenger->appendBool(false);
                } else {
                    int remaining = owned - pocketOrAmount;
                    if (remaining >= 0) {
                        disk->_kazu = remaining;
                    } else {
                        disk->_kazu = 0;
                    }
                    _messenger->appendBool(true);
                }
                break;
            }
            case ITEMOP_IS: {
                if (findDisk(disks, recNo)->_kazu != 0) {
                    _messenger->appendBool(true);
                } else {
                    _messenger->appendBool(false);
                }
                break;
            }
            case ITEMOP_ISMAX: {
                if (findDisk(disks, recNo)->_kazu == MAX_DISKS) {
                    _messenger->appendBool(true);
                } else {
                    _messenger->appendBool(false);
                }
                break;
            }
            }
        } else if (strcmp(category, "FLAG") == 0) {
            beDataObjList *commonData = commonDataList(this);
            igBoolList *flags = commonData->searchBoolList("FLAGFOLDER")->getData();
            switch (operation) {
            case ITEMOP_SET: {
                if (flags->get(recNo)) {
                    _messenger->appendBool(false);
                } else {
                    flags->set(recNo, true);
                    _messenger->appendBool(true);
                }
                break;
            }
            case ITEMOP_CLR: {
                if (!flags->get(recNo)) {
                    _messenger->appendBool(false);
                } else {
                    flags->set(recNo, false);
                    _messenger->appendBool(true);
                }
                break;
            }
            case ITEMOP_IS:
                _messenger->appendBool(flags->get(recNo));
                break;
            }
        } else if (strcmp(category, "BIT") == 0) {
            beDataObjList *player = playerData(this, playerIndex);
            switch (operation) {
            case ITEMOP_SET:
                player->searchInt("BIT")->setData(recNo);
                break;
            case ITEMOP_GET: {
                _messenger->clearInt();
                _messenger->appendInt(player->searchInt("BIT")->getData());
                break;
            }
            case ITEMOP_ADD: {
                int bit = recNo + player->searchInt("BIT")->getData();
                if (bit < 0) {
                    bit = 0;
                } else if (bit > MAX_BIT) {
                    bit = MAX_BIT;
                }
                player->searchInt("BIT")->setData(bit);
                break;
            }
            }
        } else {
            return true;
        }
        return true;
    }

    /* --- fighting --- */
    case DISPFIGHTDATA:
        _isDispFightData = _messenger->getBool(0);
        return true;
    case FIGHTCALC: {
        igStringRef commandName(_messenger->getString(0));
        unsigned int fightCommand;
        /* A bug of the original: the result is not tested, so fightCommand stays unset for an unknown name. */
        igMetaEnum *commands = getFightComMetaEnum();
        commands->getEnumValue(textOf(commandName), (int &)fightCommand);
        /* P2E is a player's attack on an enemy, E2P an enemy's on a player and P2P a technique cast on the party. Most take the
         * player's number, the enemy's record and the attack's number.
         *   ISHITCHECK, ISCRITICAL          -> whether it hits, whether it is critical
         *   DAMAGE                          -> the damage, the element, whether the roll was high
         *   DAMAGERANK                      -> how hard it hit: -1 not at all, 0 to 2, 3 when it killed
         *   GETPATKZOKUSEI                  -> the element of a player's attack
         *   P2ESKILLUP, P2EEXPUP            what the player gains by it: the skill, the experience of the whole party
         *   STUN-, POISON-, SLEEP-, BIND-, ATKDWN-, POWDWNTIME
         *                                   -> how long the status lasts, in frames; 0 or less when it does not take. The ones with
         *                                      a mode answer that to TIME, and to a value's name how much the value changes
         *   P2PKOUKAMAGIC                   heals, cures, raises and strengthens the party */
        switch (fightCommand) {

        /* --- a player's attack on an enemy --- */
        case P2EISHITCHECK: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beNDMWMdlPEBaseInfoWork *enemy = (beNDMWMdlPEBaseInfoWork *)_messenger->getObject(0);
            switch (attackId / BULLET_KIND_GROUP_SIZE) {
            case BULLET_KIND_TECHNIQUE_GROUP:
                _messenger->appendBool(true);
                break;
            default: {
                beDataObjList *player = playerData(this, playerIndex);
                int weaponSkill = player->searchInt("WEAPONSKILLNO")->getData();
                int agility = player->searchInt("SUBAYASA")->getData();
                weaponSkill = player->searchIntList("SKILL")->getData()->get(weaponSkill);
                int accuracy = player->searchInt("MEICHURITSU")->getData();
                int enemyAgility = getDBEnemy()->getRecordInt(enemyRecNo, "SUBAYASA");
                int downEvasion = downData(enemy) == 0 ? 0 : downData(enemy)->get(DOWN_KAIHIRITSU);
                int roll = randomNumber(this)->getNumber() % 10000U;
                if (roll < accuracy * (agility * 30 + weaponSkill * 20 + 6000) / (enemyAgility * (100 - downEvasion) / 100)) {
                    _messenger->appendBool(true);
                } else {
                    _messenger->appendBool(false);
                }
                break;
            }
            }
            break;
        }
        case P2EISCRITICAL: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            bool isCritical;
            if (attackId / BULLET_KIND_GROUP_SIZE != BULLET_KIND_TECHNIQUE_GROUP) {
                int critRate = player->searchInt("CHIMEIRITSU")->getData();
                int roll = randomNumber(this)->getNumber() % 200U;
                if (roll < critRate) {
                    isCritical = true;
                } else {
                    isCritical = false;
                }
            } else {
                int techniqueNo = attackId % 1000;
                int techniqueRow;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                const char *element = getDBPcTech()->getRecordString(techniqueRow, "ZOKUSEI");
                int elementIndex;
                if (strcmp(element, "fire") == 0) {
                    elementIndex = ELEMENT_FIRE;
                } else if (strcmp(element, "ice") == 0) {
                    elementIndex = ELEMENT_ICE;
                } else if (strcmp(element, "thunder") == 0) {
                    elementIndex = ELEMENT_THUNDER;
                } else if (strcmp(element, "dark") == 0) {
                    elementIndex = ELEMENT_DARK;
                } else if (strcmp(element, "poison") == 0) {
                    elementIndex = ELEMENT_POISON;
                } else {
                    elementIndex = ELEMENT_NONE;
                }
                int techCritRate = getDBPcTech()->getRecordInt(techniqueRow, "CHIMEIRITSU");
                if (elementIndex >= 0) {
                    int resistance;
                    if (elementIndex >= 0) {
                        resistance = getDBEnemy()->getRecordInt(enemyRecNo, g_resistanceFields[elementIndex]);
                    } else {
                        resistance = 0;
                    }
                    int roll = randomNumber(this)->getNumber() % 1000U;
                    if (roll < (techCritRate + 100) * (10000 / (resistance * 12 / 10 + 50)) / 100) {
                        isCritical = true;
                    } else {
                        isCritical = false;
                    }
                } else {
                    int roll = randomNumber(this)->getNumber() % 100U;
                    if (roll < techCritRate) {
                        isCritical = true;
                    } else {
                        isCritical = false;
                    }
                }
            }
            _messenger->appendBool(isCritical);
            break;
        }
        case P2EDAMAGE: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            int isCritical = _messenger->getInt(3);
            beNDMWMdlPEBaseInfoWork *enemy = (beNDMWMdlPEBaseInfoWork *)_messenger->getObject(0);
            beDataObjList *player = playerData(this, playerIndex);
            int damage;
            int element = ELEMENT_NONE;
            int skillValue;
            switch (attackId / BULLET_KIND_GROUP_SIZE) {
            default: {
                int weaponSkillNo = player->searchInt("WEAPONSKILLNO")->getData();
                int strength = player->searchInt("TSUYOSA")->getData();
                skillValue = player->searchIntList("SKILL")->getData()->get(weaponSkillNo);
                int defense = downData(enemy) == 0 ? 0 : downData(enemy)->get(DOWN_MAMORI);
                defense = getDBEnemy()->getRecordInt(enemyRecNo, "MAMORI") - defense;
                damage = (strength * 6 + skillValue * 4) / defense;
                if (damage < 0) {
                    damage = 0;
                } else if (damage > MAX_DAMAGE) {
                    damage = MAX_DAMAGE;
                }
                if (damage != 0) {
                    element = player->searchInt("ATTACKZOKUSEI")->getData();
                    if (element != ELEMENT_NONE) {
                        int elementResistance = getDBEnemy()->getRecordInt(enemyRecNo, g_elementResistanceFields[element]);
                        int resistanceRoll = randomNumber(this)->getNumber() % 1000U;
                        if (elementResistance < resistanceRoll) {
                            damage += damage * (1000 - elementResistance) / 1000;
                        }
                    }
                }
                break;
            }
            case BULLET_KIND_TECHNIQUE_GROUP: {
                int techniqueNo = attackId % 1000;
                int techniqueRow;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int techPower = -getDBPcTech()->getRecordInt(techniqueRow, "HP");
                if (techPower != 0) {
                    int techSkillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                    skillValue = player->searchIntList("SKILL")->getData()->get(techSkillNo);
                    int enemySpirit = getDBEnemy()->getRecordInt(enemyRecNo, "SEISHIN");
                    int techDmg = (skillValue * 5 + (techPower * 20 + player->searchInt("KASHIKOSA")->getData() * 10)) / enemySpirit;
                    if (techDmg < 0) {
                        techDmg = 0;
                    } else if (techDmg > MAX_DAMAGE) {
                        techDmg = MAX_DAMAGE;
                    }
                    damage = techDmg;
                } else {
                    damage = 0;
                }
                if (damage != 0) {
                    const char *elementName = getDBPcTech()->getRecordString(techniqueRow, "ZOKUSEI");
                    if (strcmp(elementName, "fire") == 0) {
                        element = ELEMENT_FIRE;
                    } else if (strcmp(elementName, "ice") == 0) {
                        element = ELEMENT_ICE;
                    } else if (strcmp(elementName, "thunder") == 0) {
                        element = ELEMENT_THUNDER;
                    } else if (strcmp(elementName, "dark") == 0) {
                        element = ELEMENT_DARK;
                    } else if (strcmp(elementName, "poison") == 0) {
                        element = ELEMENT_POISON;
                    } else {
                        element = ELEMENT_NONE;
                    }
                    int techResistance;
                    if (element >= 0) {
                        techResistance = getDBEnemy()->getRecordInt(enemyRecNo, g_resistanceFields[element]);
                    } else {
                        techResistance = 0;
                    }
                    damage = damage * (1000 - techResistance) / 1000;
                }
                break;
            }
            }
            if (damage < 0) {
                damage = 0;
            } else if (damage > MAX_DAMAGE) {
                damage = MAX_DAMAGE;
            }
            int isHighRoll = 0;
            if (damage != 0) {
                if (isCritical != 0) {
                    if (skillValue < 1001) {
                        damage += damage * (skillValue / 20 + 30) / 100;
                    } else if (skillValue < 2001) {
                        damage += damage * ((skillValue - 1000) / 50 + 80) / 100;
                    } else {
                        damage += damage * ((skillValue - 2000) / 100 + 100) / 100;
                    }
                }
                if (damage != 0) {
                    int rollKind = randomNumber(this)->getNumber() & 3;
                    int rollSpread = randomNumber(this)->getNumber() % (damage * 25);
                    switch (rollKind) {
                    case 0:
                        damage = (rollSpread + damage * 950) / 1000;
                        break;
                    case 1:
                        damage = (rollSpread + damage * 975) / 1000;
                        break;
                    case 2:
                        damage = (rollSpread + damage * 1000) / 1000;
                        break;
                    case 3: {
                        damage = (rollSpread + damage * 1025) / 1000;
                        isHighRoll = 1;
                        break;
                    }
                    }
                }
                if (damage < 0) {
                    damage = 0;
                } else if (damage > MAX_DAMAGE) {
                    damage = MAX_DAMAGE;
                }
                switch (attackId / BULLET_KIND_GROUP_SIZE) {
                default: {
                    int hpDrain = player->searchInt("HPDRAIN")->getData();
                    if (hpDrain != 0) {
                        changeHp(playerIndex, damage * hpDrain / 100, NO_ABSOLUTE_HP);
                    }
                    int mpDrain = player->searchInt("MPDRAIN")->getData();
                    if (mpDrain != 0) {
                        changeMp(playerIndex, damage * mpDrain / 100);
                    }
                    break;
                }
                case BULLET_KIND_TECHNIQUE_GROUP: break;
                }
            }
            _messenger->clearInt();
            _messenger->appendInt(damage);
            _messenger->appendInt(element);
            _messenger->appendInt(isHighRoll);
            break;
        }
        case GETPATKZOKUSEI: {
            int playerIndex = _messenger->getInt(0);
            int attackId = _messenger->getInt(1);
            beDataObjList *player = playerData(this, playerIndex);
            int element;
            switch (attackId / BULLET_KIND_GROUP_SIZE) {
            default: {
                element = player->searchInt("ATTACKZOKUSEI")->getData();
                break;
            }
            case BULLET_KIND_TECHNIQUE_GROUP: {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int techniqueRow;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                const char *elementName = getDBPcTech()->getRecordString(techniqueRow, "ZOKUSEI");
                if (strcmp(elementName, "fire") == 0) {
                    element = ELEMENT_FIRE;
                } else if (strcmp(elementName, "ice") == 0) {
                    element = ELEMENT_ICE;
                } else if (strcmp(elementName, "thunder") == 0) {
                    element = ELEMENT_THUNDER;
                } else if (strcmp(elementName, "dark") == 0) {
                    element = ELEMENT_DARK;
                } else if (strcmp(elementName, "poison") == 0) {
                    element = ELEMENT_POISON;
                } else {
                    element = ELEMENT_NONE;
                }
                break;
            }
            }
            _messenger->clearInt();
            _messenger->appendInt(element);
            break;
        }
        case P2ESKILLUP: {
            int playerIndex = _messenger->getInt(0);
            int attackId = _messenger->getInt(1);
            _messenger->getInt(2);  /* whether the attack landed: the middle column of g_skillGainTable was meant for it */
            int isCritical = _messenger->getInt(3);
            beDataObjList *player = playerData(this, playerIndex);
            int level = player->searchInt("LEVEL")->getData();
            int limit = skillLimit(level);
            int skillNo;
            int currentSkill;
            if (attackId / BULLET_KIND_GROUP_SIZE != 9 && attackId / BULLET_KIND_GROUP_SIZE != 8 && attackId / BULLET_KIND_GROUP_SIZE != BULLET_KIND_TECHNIQUE_GROUP) {
                skillNo = player->searchInt("WEAPONSKILLNO")->getData();
                currentSkill = player->searchIntList("SKILL")->getData()->get(skillNo);
            } else {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int techniqueRow;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                currentSkill = player->searchIntList("SKILL")->getData()->get(skillNo);
            }
            if (currentSkill < limit) {
                int skillBand;
                int levelGroup = levelGroupOf(level);
                int gainMode = isCritical == 1 ? 2 : 0;
                for (int bandIndex = 0; bandIndex < SKILL_BANDS; bandIndex++) {
                    if (currentSkill <= g_skillGainThresholds[bandIndex]) {
                        skillBand = bandIndex;
                        break;
                    }
                }
                int gainRate = g_skillGainTable[levelGroup][skillBand][gainMode];
                int gainChance;
                switch (attackId / BULLET_KIND_GROUP_SIZE) {
                default: {
                    int digimonNo = player->searchInt("DIGIMONNO")->getData();
                    int growRate = getDBShinka()->getRecordInt(digimonNo, g_weaponGrowFields[skillNo]);
                    gainChance = gainRate * growRate * 500 / 1000;
                    break;
                }
                case BULLET_KIND_TECHNIQUE_GROUP:
                case 8:
                case 9:
                    gainChance = gainRate * 100;
                    break;
                }
                int gainRoll = randomNumber(this)->getNumber() % 100000U;
                if (gainRoll < gainChance) {
                    int newSkill = currentSkill + 1;
                    player->searchIntList("SKILL")->getData()->set(skillNo, newSkill);
                    recomputeStats(playerIndex, true);
                    storeSpecies(playerIndex);
                    const char *digimonName = player->searchString("DIGIMONNAME")->getData();
                    _messenger->prepareDelayedSelection("MODELCTRL", digimonName, playerIndex);
                    _messenger->appendString("i_getitempnl01");
                    _messenger->appendString("SQ_TECUP");
                    _messenger->appendFloat(1.0f);
                    _messenger->appendVec3(igVec3f(g_vec3Zero));
                    _messenger->appendBool(false);
                    _messenger->appendBool(true);
                    _messenger->enqueueSelected("SETEFFECT", 1);
                }
            }
            break;
        }
        case P2EEXPUP: {
            /* matching construct: natural, declared where they are first set: 40 words differ and more */
            int i;
            beDataObjList *player;
            int level;
            int exp;
            int killerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            beDataObjList *commonData = commonDataList(this);
            int partySize = commonData->searchInt("NINZU")->getData();
            int killerExp = 0;
            for (i = 0; i < MAX_PLAYERS; i++) {
                player = playerData(this, i);
                if (player->searchBool("ISUSE")->getData()) {
                    if (player->searchInt("HP")->getData()) {
                        level = player->searchInt("LEVEL")->getData();
                        if (level != MAX_LEVEL) {
                            int baseExp = getDBEnemy()->getRecordInt(enemyRecNo, "EXP");
                            int expBonus = player->searchInt("EXPRITSU")->getData();
                            if (expBonus != 0) {
                                baseExp = baseExp * (expBonus + 100) / 100;
                            }
                            int split;
                            switch (partySize) {
                            case 1:
                            default:
                                split = baseExp * 100 / 2;
                                break;
                            case 2:
                                split = baseExp * 140 / 3;
                                break;
                            case 3:
                                split = baseExp * 160 / 4;
                                break;
                            case 4:
                                split = baseExp * 200 / 5;
                                break;
                            }
                            if (i == killerIndex) {
                                split /= 50;
                                killerExp = split;
                            } else {
                                split /= 100;
                            }
                            exp = player->searchInt("EXP")->getData();
                            exp += split;
                            player->searchInt("EXP")->setData(exp);
                            bool leveledUp = false;
                            while (player->searchInt("NEXTEXP")->getData() <= exp) {
                                level++;
                                player->searchInt("LEVEL")->setData(level);
                                recomputeStats(i, true);
                                storeSpecies(i);
                                leveledUp = true;
                                if (level == MAX_LEVEL) break;
                            }
                            if (leveledUp) {
                                int maxHp = player->searchInt("MHP")->getData();
                                int maxMp = player->searchInt("MMP")->getData();
                                const char *modelName = player->searchString("DIGIMONNAME")->getData();
                                _messenger->prepareDelayedSelection("MODELCTRL", modelName, i);
                                _messenger->appendString("i_getitempnl01");
                                _messenger->appendString("SQ_LVUP");
                                _messenger->appendFloat(1.0f);
                                _messenger->appendVec3(igVec3f(g_vec3Zero));
                                _messenger->appendBool(false);
                                _messenger->appendBool(true);
                                _messenger->enqueueSelected("SETEFFECT", 1);
                                player->searchInt("HP")->setData(maxHp);
                                player->searchInt("MP")->setData(maxMp);
                                _messenger->prepareDelayedSelection("NUMBERCTRL", "lvnm", i);
                                _messenger->appendInt(level);
                                _messenger->enqueueSelected("SETVALUE", 1);
                                _messenger->prepareDelayedSelection("METERCTRL", "hpmt", i);
                                _messenger->appendFloat(100.0f);
                                _messenger->enqueueSelected("SETPERCENT", 1);
                                _messenger->prepareDelayedSelection("NUMBERCTRL", "hpnm", i);
                                _messenger->appendInt(maxHp);
                                _messenger->enqueueSelected("SETVALUE", 1);
                                _messenger->prepareDelayedSelection("METERCTRL", "mpmt", i);
                                _messenger->appendFloat(100.0f);
                                _messenger->enqueueSelected("SETPERCENT", 1);
                                _messenger->prepareDelayedSelection("NUMBERCTRL", "mpnm", i);
                                _messenger->appendInt(maxMp);
                                _messenger->enqueueSelected("SETVALUE", 1);
                            }
                        }
                    }
                }
            }
            _messenger->clearInt();
            _messenger->appendInt(killerExp);
            break;
        }

        /* --- the statuses it can leave --- */
        case P2ESTUNTIME: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int maxHp = _messenger->getInt(2);
            int damage = _messenger->getInt(3);
            _messenger->getInt(4);  /* whether the hit was critical; never used */
            int paralysisRate = playerData(this, playerIndex)->searchInt("MAHIRITSU")->getData();
            int resist = getDBEnemy()->getRecordInt(enemyRecNo, "RES_STUN");
            int roll = randomNumber(this)->getNumber() % 100U;
            int time = 0;
            int chanceTwice = paralysisRate + damage * 50 / maxHp + 100 - resist;
            int chance = chanceTwice / 2;
            if (roll < chance) {
                time = (200 - resist) * (damage * 30 / maxHp + paralysisRate * 3) / 400;
            }
            _messenger->clearInt();
            _messenger->appendInt(time);
            break;
        }
        case P2EPOISONTIME: {
            igStringRef mode(_messenger->getString(1));
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            int result;
            if (strcmp(mode.p, "TIME") == 0) {
                int techniqueRow = 0;
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int isHit = false;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                int skill = player->searchIntList("SKILL")->getData()->get(skillNo);
                int resist = getDBEnemy()->getRecordInt(enemyRecNo, "RES_POISON");
                int chance;
                if (skill < 1001) {
                    chance = (skill / 4 + 750) * (1000 - resist) / 1000;
                } else if (skill < 2001) {
                    chance = ((skill - 1000) / 5 + 1000) * (1000 - resist) / 1000;
                } else {
                    chance = ((skill - 2000) / 10 + 1200) * (1000 - resist) / 1000;
                }
                int roll = randomNumber(this)->getNumber() % 1000U;
                if (roll < chance) {
                    isHit = true;
                }
                if (isHit) {
                    int intelligence = player->searchInt("KASHIKOSA")->getData();
                    int baseTime = getDBPcTech()->getRecordInt(techniqueRow, "TIME");
                    result = baseTime + intelligence / 2;
                } else {
                    result = 0;
                }
                if (result == 0) {
                    result = -1;
                }
                _messenger->clearInt();
                _messenger->appendInt(result);
            } else {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int techniqueRow;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                result = -(getDBPcTech()->getRecordInt(techniqueRow, "HP") / 5);

                _messenger->clearInt();
                _messenger->appendInt(result);
            }
            break;
        }
        case P2ESLEEPTIME: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            int techniqueRow = 0;
            int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
            int isHit = false;
            findTechniqueRow(player, techniqueNo, &techniqueRow);
            int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
            int skill = player->searchIntList("SKILL")->getData()->get(skillNo);
            int spirit = getDBEnemy()->getRecordInt(enemyRecNo, "SEISHIN");
            int chance;
            if (skill < 1001) {
                chance = (skill / 4 + 550) * 100 / spirit;
            } else if (skill < 2001) {
                chance = ((skill - 1000) / 5 + 800) * 100 / spirit;
            } else {
                chance = ((skill - 2000) / 10 + 1000) * 100 / spirit;
            }
            int roll = randomNumber(this)->getNumber() % 1000U;
            if (roll < chance) {
                isHit = true;
            }
            int result;
            if (isHit) {
                int intelligence = player->searchInt("KASHIKOSA")->getData();
                int baseTime = getDBPcTech()->getRecordInt(techniqueRow, "TIME");
                result = baseTime + intelligence / 2;
            } else {
                result = 0;
            }
            if (result == 0) {
                result = -1;
            }
            _messenger->clearInt();
            _messenger->appendInt(result);
            break;
        }
        case P2EBINDTIME: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            int techniqueRow = 0;
            int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
            int isHit = false;
            findTechniqueRow(player, techniqueNo, &techniqueRow);
            int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
            int skill = player->searchIntList("SKILL")->getData()->get(skillNo);
            int spirit = getDBEnemy()->getRecordInt(enemyRecNo, "SEISHIN");
            int chance;
            if (skill < 1001) {
                chance = (skill / 4 + 550) * 100 / spirit;
            } else if (skill < 2001) {
                chance = ((skill - 1000) / 5 + 800) * 100 / spirit;
            } else {
                chance = ((skill - 2000) / 10 + 1000) * 100 / spirit;
            }
            int roll = randomNumber(this)->getNumber() % 1000U;
            if (roll < chance) {
                isHit = true;
            }
            int result;
            if (isHit) {
                int intelligence = player->searchInt("KASHIKOSA")->getData();
                int baseTime = getDBPcTech()->getRecordInt(techniqueRow, "TIME");
                result = baseTime + intelligence / 2;
            } else {
                result = 0;
            }
            if (result == 0) {
                result = -1;
            }
            _messenger->clearInt();
            _messenger->appendInt(result);
            break;
        }
        case P2EATKDWNTIME: {
            igStringRef mode(_messenger->getString(1));
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            if (strcmp(mode.p, "TIME") == 0) {
                int techniqueRow = 0;
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int isHit = false;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                int skill = player->searchIntList("SKILL")->getData()->get(skillNo);
                int spirit = getDBEnemy()->getRecordInt(enemyRecNo, "SEISHIN");
                int chance;
                if (skill < 1001) {
                    chance = (skill / 4 + 550) * 100 / spirit;
                } else if (skill < 2001) {
                    chance = ((skill - 1000) / 5 + 800) * 100 / spirit;
                } else {
                    chance = ((skill - 2000) / 10 + 1000) * 100 / spirit;
                }
                int roll = randomNumber(this)->getNumber() % 1000U;
                if (roll < chance) {
                    isHit = true;
                }
                int time;
                if (isHit) {
                    int intelligence = player->searchInt("KASHIKOSA")->getData();
                    int baseTime = getDBPcTech()->getRecordInt(techniqueRow, "TIME");
                    time = baseTime + intelligence / 2;
                } else {
                    time = 0;
                }
                if (time == 0) {
                    time = -1;
                }
                _messenger->clearInt();
                _messenger->appendInt(time);
            /* A bug of the original: an enemy's lost speed is stored and never read: both hit checks take the database's, so
             * Freeze does not slow an enemy. */
            } else if (strcmp(mode.p, "SUBAYASA") == 0) {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int techniqueRow = 0;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                int skill = player->searchIntList("SKILL")->getData()->get(skillNo);
                int enemySpeed = getDBEnemy()->getRecordInt(enemyRecNo, "SUBAYASA");
                int floor = -enemySpeed * 80 / 100;
                int techSpeed = getDBPcTech()->getRecordInt(techniqueRow, "SUBAYASA");
                int penalty = techSpeed - skill / 20;
                if (penalty < floor) {
                    penalty = floor;
                }
                _messenger->clearInt();
                _messenger->appendInt(-penalty);
            } else if (strcmp(mode.p, "CHIMEIRITSU") == 0) {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int techniqueRow;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int critRate = getDBPcTech()->getRecordInt(techniqueRow, "CHIMEIRITSU");
                _messenger->clearInt();
                _messenger->appendInt(-critRate);
            } else if (strcmp(mode.p, "MAHIRITSU") == 0) {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int techniqueRow;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int paralysisRate = getDBPcTech()->getRecordInt(techniqueRow, "MHIRITSU");
                _messenger->clearInt();
                _messenger->appendInt(-paralysisRate);
            } else if (strcmp(mode.p, "KAIHIRITSU") == 0) {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int techniqueRow;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int evadeRate = getDBPcTech()->getRecordInt(techniqueRow, "KAIHIRITSU");
                _messenger->clearInt();
                _messenger->appendInt(-evadeRate);
            }
            break;
        }
        case P2EPOWDWNTIME: {
            igStringRef mode(_messenger->getString(1));
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            if (strcmp(mode.p, "TIME") == 0) {
                int techniqueRow = 0;
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int isHit = false;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                int skill = player->searchIntList("SKILL")->getData()->get(skillNo);
                int spirit = getDBEnemy()->getRecordInt(enemyRecNo, "SEISHIN");
                int chance;
                if (skill < 1001) {
                    chance = (skill / 4 + 550) * 100 / spirit;
                } else if (skill < 2001) {
                    chance = ((skill - 1000) / 5 + 800) * 100 / spirit;
                } else {
                    chance = ((skill - 2000) / 10 + 1000) * 100 / spirit;
                }
                int roll = randomNumber(this)->getNumber() % 1000U;
                if (roll < chance) {
                    isHit = true;
                }
                int time;
                if (isHit) {
                    int intelligence = player->searchInt("KASHIKOSA")->getData();
                    int baseTime = getDBPcTech()->getRecordInt(techniqueRow, "TIME");
                    time = baseTime + intelligence / 2;
                } else {
                    time = 0;
                }
                if (time == 0) {
                    time = -1;
                }
                _messenger->clearInt();
                _messenger->appendInt(time);
            } else if (strcmp(mode.p, "TSUYOSA") == 0) {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int techniqueRow = 0;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                int skill = player->searchIntList("SKILL")->getData()->get(skillNo);
                int enemyStrength = getDBEnemy()->getRecordInt(enemyRecNo, "TSUYOSA");
                int floor = -enemyStrength * 80 / 100;
                int techStrength = getDBPcTech()->getRecordInt(techniqueRow, "TSUYOSA");
                int penalty = techStrength - skill / 20;
                if (penalty < floor) {
                    penalty = floor;
                }
                _messenger->clearInt();
                _messenger->appendInt(-penalty);
            } else if (strcmp(mode.p, "MAMORI") == 0) {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                int techniqueRow = 0;
                findTechniqueRow(player, techniqueNo, &techniqueRow);
                int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                int skill = player->searchIntList("SKILL")->getData()->get(skillNo);
                int enemyDefense = getDBEnemy()->getRecordInt(enemyRecNo, "MAMORI");
                int floor = -enemyDefense * 80 / 100;
                int techDefense = getDBPcTech()->getRecordInt(techniqueRow, "MAMORI");
                int penalty = techDefense - skill / 20;
                if (penalty < floor) {
                    penalty = floor;
                }
                _messenger->clearInt();
                _messenger->appendInt(-penalty);
            }
            break;
        }

        /* --- an enemy's attack on a player --- */
        case E2PISHITCHECK: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            bool isHit = false;
            int attackNo = attackId % BULLET_KIND_GROUP_SIZE;
            int attackType = getDBEneatk()->getRecordInt(attackNo, "TYPE");
            switch (attackType) {
            case ENEATK_PHYSICAL: {
                int guardRate = player->searchInt("BOUGYORITSU")->getData();
                int guardRoll = randomNumber(this)->getNumber() % 100U;
                if (guardRate <= guardRoll) {
                    int playerSpeed = player->searchInt("SUBAYASA")->getData();
                    int evasion = player->searchInt("KAIHIRITSU")->getData();
                    int enemySpeed = getDBEnemy()->getRecordInt(enemyRecNo, "SUBAYASA");
                    int accuracy = getDBEneatk()->getRecordInt(attackNo, "MEICHURITSU");
                    int roll = randomNumber(this)->getNumber() % 100U;
                    if (roll < accuracy * enemySpeed / (playerSpeed * (evasion + 100) / 100)) {
                        isHit = true;
                    }
                }
                break;
            }
            default:
                isHit = true;
                break;
            }
            _messenger->clearBool();
            _messenger->appendBool(isHit);
            break;
        }
        case E2PDAMAGE: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beNDMWMdlPEBaseInfoWork *enemy = (beNDMWMdlPEBaseInfoWork *)_messenger->getObject(0);
            beDataObjList *player = playerData(this, playerIndex);
            int attackNo = attackId % BULLET_KIND_GROUP_SIZE;
            int attackType = getDBEneatk()->getRecordInt(attackNo, "TYPE");
            int damage = 0;
            int element = ELEMENT_NONE;
            int extraDamage;
            switch (attackType) {
            case ENEATK_PHYSICAL: {
                int defense = player->searchInt("MAMORI")->getData();
                int downStrength = downData(enemy) == 0 ? 0 : downData(enemy)->get(DOWN_TSUYOSA);
                int enemyStrength = getDBEnemy()->getRecordInt(enemyRecNo, "TSUYOSA");
                int netStrength = enemyStrength - downStrength;
                int attackStrength = getDBEneatk()->getRecordInt(attackNo, "TSUYOSA");
                damage = netStrength * attackStrength / defense;
                if (damage < 0) {
                    damage = 0;
                } else if (damage > MAX_DAMAGE) {
                    damage = MAX_DAMAGE;
                }
                const char *elementName = getDBEneatk()->getRecordString(attackNo, "ZOKUSEI");
                int resistance = 0;
                if (strcmp(elementName, "fire") == 0) {
                    resistance = player->searchInt("HONOOTEIKO")->getData();
                    element = ELEMENT_FIRE;
                } else if (strcmp(elementName, "ice") == 0) {
                    resistance = player->searchInt("KOORITEIKO")->getData();
                    element = ELEMENT_ICE;
                } else if (strcmp(elementName, "thunder") == 0) {
                    resistance = player->searchInt("KAMINARITEIKO")->getData();
                    element = ELEMENT_THUNDER;
                } else if (strcmp(elementName, "dark") == 0) {
                    resistance = player->searchInt("YAMITEIKO")->getData();
                    element = ELEMENT_DARK;
                }
                if (resistance != 0) {
                    int resistRoll = randomNumber(this)->getNumber() % 1000U;
                    if (resistance / 5 <= resistRoll) {
                        int resistBonus;
                        if (resistance < 1001) {
                            resistBonus = damage * ((1000 - resistance) / 20 + 50) / 100;
                        } else if (resistance < 5001) {
                            resistBonus = damage * ((5000 - resistance) / 80) / 100;
                        } else {
                            resistBonus = 0;
                        }
                        damage += resistBonus;
                    }
                }
                if (damage != 0) {
                    int downCrit = downData(enemy) == 0 ? 0 : downData(enemy)->get(DOWN_CHIMEIRITSU);
                    int enemyCrit = getDBEnemy()->getRecordInt(enemyRecNo, "CHIMEIRITSU");
                    int netCrit = enemyCrit - downCrit;
                    int attackCrit = getDBEneatk()->getRecordInt(attackNo, "CHIMEIRITSU");
                    int critRoll = randomNumber(this)->getNumber() % 10000U;
                    if ((100 - netCrit) * (100 - attackCrit) <= critRoll) {
                        extraDamage = damage * (attackCrit / 2 + 90) / 100;
                        damage += extraDamage;
                    }
                }
                break;
            }
            case ENEATK_MAGIC: {
                int magicPower = getDBEneatk()->getRecordInt(attackNo, "TSUYOSA");
                if (magicPower != 0) {
                    int enemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                    damage = enemyIntelligence * magicPower / player->searchInt("SEISHIN")->getData();
                    if (damage < 0) {
                        damage = 0;
                    } else if (damage > MAX_DAMAGE) {
                        damage = MAX_DAMAGE;
                    }
                    int resistance = 0;
                    const char *elementName = getDBEneatk()->getRecordString(attackNo, "ZOKUSEI");
                    if (strcmp(elementName, "fire") == 0) {
                        resistance = player->searchInt("HONOOTEIKO")->getData();
                        element = ELEMENT_FIRE;
                    } else if (strcmp(elementName, "ice") == 0) {
                        resistance = player->searchInt("KOORITEIKO")->getData();
                        element = ELEMENT_ICE;
                    } else if (strcmp(elementName, "thunder") == 0) {
                        resistance = player->searchInt("KAMINARITEIKO")->getData();
                        element = ELEMENT_THUNDER;
                    } else if (strcmp(elementName, "dark") == 0) {
                        resistance = player->searchInt("YAMITEIKO")->getData();
                        element = ELEMENT_DARK;
                    }
                    if (resistance != 0) {
                        if (resistance < 1001) {
                            damage = damage * ((1000 - resistance) / 20 + 50) / 100;
                        } else if (resistance < 4201) {
                            damage = damage * ((5000 - resistance) / 80) / 100;
                        } else {
                            damage = damage / 10;
                        }
                    }
                    if (damage != 0) {
                        int magicCrit = getDBEneatk()->getRecordInt(attackNo, "CHIMEIRITSU");
                        if (magicCrit != 0) {
                            int magicCritThreshold;
                            if (resistance < 1001) {
                                magicCritThreshold = 1000 - resistance + magicCrit * 100;
                            } else {
                                magicCritThreshold = magicCrit * 100 - (resistance - 1000) / 10;
                            }
                            int magicCritRoll = randomNumber(this)->getNumber() % 10000U;
                            /* A bug of the original: the comparison is the wrong way round, so a higher rate and a lower
                             * resistance make fewer critical hits; and the bonus adds the 90 percent where the physical hit
                             * multiplies by them, which leaves about a hundredth. */
                            if (magicCritThreshold <= magicCritRoll) {
                                extraDamage = (damage + (magicCrit / 2 + 90)) / 100;
                                damage += extraDamage;
                                break;
                            }
                        }
                    }
                }
                break;
            }
            case ENEATK_MAXHPRATIO: {
                int ratioPower = getDBEneatk()->getRecordInt(attackNo, "TSUYOSA");
                beDataObjInt *maxHpProperty = player->searchInt("MHP");
                damage = maxHpProperty->_data * ratioPower / 100;
                if (damage < 0) {
                    damage = 0;
                } else if (damage > MAX_DAMAGE) {
                    damage = MAX_DAMAGE;
                }
                int resistance = 0;
                const char *elementName = getDBEneatk()->getRecordString(attackNo, "ZOKUSEI");
                if (strcmp(elementName, "fire") == 0) {
                    resistance = player->searchInt("HONOOTEIKO")->getData();
                    element = ELEMENT_FIRE;
                } else if (strcmp(elementName, "ice") == 0) {
                    resistance = player->searchInt("KOORITEIKO")->getData();
                    element = ELEMENT_ICE;
                } else if (strcmp(elementName, "thunder") == 0) {
                    resistance = player->searchInt("KAMINARITEIKO")->getData();
                    element = ELEMENT_THUNDER;
                } else if (strcmp(elementName, "dark") == 0) {
                    resistance = player->searchInt("YAMITEIKO")->getData();
                    element = ELEMENT_DARK;
                }
                if (resistance != 0) {
                    if (resistance < 1001) {
                        extraDamage = damage * ((1000 - resistance) / 20 + 50) / 100;
                        damage += extraDamage;
                        break;
                    }
                    if (resistance < 5001) {
                        extraDamage = damage * ((5000 - resistance) / 80) / 100;
                        damage += extraDamage;
                        break;
                    }
                }
                break;
            }
            }
            if (damage < 0) {
                damage = 0;
            } else if (damage > MAX_DAMAGE) {
                damage = MAX_DAMAGE;
            }
            int isHighRoll = 0;
            if (damage != 0) {
                int rollKind = randomNumber(this)->getNumber() & 3;
                int spread = randomNumber(this)->getNumber() % (damage * 25);
                switch (rollKind) {
                case 0:
                    damage = (spread + damage * 950) / 1000;
                    break;
                case 1:
                    damage = (spread + damage * 975) / 1000;
                    break;
                case 2:
                    damage = (spread + damage * 1000) / 1000;
                    break;
                case 3: {
                    damage = (spread + damage * 1025) / 1000;
                    isHighRoll = 1;
                    break;
                }
                }
            }
            if (damage < 0) {
                damage = 0;
            } else if (damage > MAX_DAMAGE) {
                damage = MAX_DAMAGE;
            }
            _messenger->clearInt();
            _messenger->appendInt(damage);
            _messenger->appendInt(element);
            _messenger->appendInt(isHighRoll);
            break;
        }
        case E2PDAMAGERANK: {
            int playerIndex = _messenger->getInt(0);
            int attackId = _messenger->getInt(1);
            int hpLeft = _messenger->getInt(2);
            int damage = _messenger->getInt(3);
            beBaseInfoRam *enemy = (beBaseInfoRam *)_messenger->getObject(0);
            int rank = 0;
            if (hpLeft <= 0) {
                rank = 3;
            } else {
                beDataObjList *player = playerData(this, playerIndex);
                int attackNo = attackId % BULLET_KIND_GROUP_SIZE;
                int power = getDBEneatk()->getRecordInt(attackNo, "TSUYOSA");
                int sequence = getDBEneatk()->getRecordInt(attackNo, "SEQUENCE");
                int maxHp = player->searchInt("MHP")->getData();
                switch (sequence) {
                case 0: {
                    if (power == 0) {
                        rank = -1;
                    } else {
                        int damagePercent = damage * 100 / maxHp;
                        if (damagePercent < 10) {
                            rank = 0;
                        } else if (damagePercent < 40) {
                            rank = 1;
                        } else {
                            rank = 2;
                        }
                    }
                    break;
                }
                case 1:
                    rank = -1;
                    break;
                case 2:
                    rank = 0;
                    break;
                case 3:
                    rank = 2;
                    break;
                case 4:
                    rank = 1;
                    break;
                }
            }
            if (rank == 2) {
                beModelCtrlMoveObjectList *moves = moveObjects(enemy);
                if (moves->_count != 0 && isMoveRunning(moves, 1)) rank = 1;
            }
            _messenger->clearInt();
            _messenger->appendInt(rank);
            break;
        }

        /* --- the statuses it can leave --- */
        case E2PSTUNTIME: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            int damage = _messenger->getInt(3);
            int hitKind = _messenger->getInt(4);
            beNDMWMdlPEBaseInfoWork *enemy = (beNDMWMdlPEBaseInfoWork *)_messenger->getObject(0);
            beDataObjList *player = playerData(this, playerIndex);
            int attackNo = attackId % BULLET_KIND_GROUP_SIZE;
            int attackType = getDBEneatk()->getRecordInt(attackNo, "TYPE");
            int enemyParalysis = 0;
            int attackParalysis = 0;
            bool applies = false;
            switch (attackType) {
            case ENEATK_PHYSICAL: {
                /* A bug of the original: only a magic attack's own MAHIRITSU is read, so the stun attacks of the other two types
                 * stun no better than any other. */
                switch (hitKind) {
                case 1:
                case 2: {
                    int downValue = downData(enemy) == 0 ? 0 : downData(enemy)->get(DOWN_MAHI);
                    int enemyParalysisRate = getDBEnemy()->getRecordInt(enemyRecNo, "MAHIRITSU");
                    enemyParalysis = enemyParalysisRate - downValue;
                    applies = true;
                    break;
                }
                }
                break;
            }
            case ENEATK_MAGIC: {
                attackParalysis = getDBEneatk()->getRecordInt(attackNo, "MAHIRITSU");
                if (attackParalysis > 0) {
                    applies = true;
                }
                break;
            }
            case ENEATK_MAXHPRATIO:
                switch (hitKind) {
                case 1:
                case 2:
                    applies = true;
                    break;
                }
                break;
            }
            int time = 0;
            if (applies) {
                int maxHp = player->searchInt("MHP")->getData();
                int resist = player->searchInt("MAHITEIKOU")->getData();
                int roll = randomNumber(this)->getNumber() % 100U;
                int paralysis = attackParalysis + enemyParalysis;
                int halfDamagePercent = damage * 50 / maxHp;
                int chanceTwice = resist + (halfDamagePercent + 100 + paralysis);
                int chance = chanceTwice / 2;
                if (roll < chance) {
                    int timeSum = resist + (halfDamagePercent + 30 + paralysis);
                    time = timeSum / 4;
                }
                if (time == 0) {
                    time = -1;
                }
            }
            _messenger->clearInt();
            _messenger->appendInt(time);
            break;
        }
        case E2PPOISONTIME: {
            igStringRef mode(_messenger->getString(1));
            int playerIndex = _messenger->getInt(0);
            int attackId = _messenger->getInt(1);
            beDataObjList *player = playerData(this, playerIndex);
            int attackNo = attackId % BULLET_KIND_GROUP_SIZE;
            if (strcmp(mode.p, "TIME") == 0) {
                int time = 0;
                const char *effectName = getDBEneatk()->getRecordString(attackNo, "KOUKA");
                if (strcmp(effectName, "doku") == 0) {
                    int effectRank = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                    int poisonResist = player->searchInt("DOKUTEIKOU")->getData();
                    int roll = randomNumber(this)->getNumber() % 100U;
                    if (roll < poisonResist + (effectRank * 15 + 30)) {
                        int baseTime = getDBEneatk()->getRecordInt(attackNo, "KOUKATIME");
                        time = poisonResist / 2 + baseTime;
                    }
                    if (time == 0) {
                        time = -1;
                    }
                }
                _messenger->clearInt();
                _messenger->appendInt(time);
            } else if (strcmp(mode.p, "DAMAGE") == 0) {
                int maxHp = player->searchInt("MHP")->getData();
                int rate = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                _messenger->clearInt();
                _messenger->appendInt(maxHp * rate / 100);
            } else if (strcmp(mode.p, "GEDOKU") == 0) {
                int cure = getDBEneatk()->getRecordInt(attackNo, "GEDOKU");
                _messenger->clearInt();
                _messenger->appendInt(cure);
            }
            break;
        }
        case E2PSLEEPTIME: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            int attackNo = attackId % BULLET_KIND_GROUP_SIZE;
            const char *effectName = getDBEneatk()->getRecordString(attackNo, "KOUKA");
            int time = 0;
            if (strcmp(effectName, "sleep") == 0) {
                int rank = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                int enemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                int spirit = player->searchInt("SEISHIN")->getData();
                int roll = randomNumber(this)->getNumber() % 10000U;
                int chanceBase = enemyIntelligence * 3 / spirit + 100 - spirit / 40;
                int hitBase = rank * 5;
                if (roll < hitBase * chanceBase) {
                    int baseTime = getDBEneatk()->getRecordInt(attackNo, "KOUKATIME");
                    time = baseTime * chanceBase / 100;
                }
                if (time == 0) {
                    time = -1;
                }
            }
            _messenger->clearInt();
            _messenger->appendInt(time);
            break;
        }
        case E2PBINDTIME: {
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            int attackNo = attackId % BULLET_KIND_GROUP_SIZE;
            const char *effectName = getDBEneatk()->getRecordString(attackNo, "KOUKA");
            int time = 0;
            if (strcmp(effectName, "ashidome") == 0) {
                int rank = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                int attackType = getDBEneatk()->getRecordInt(attackNo, "TYPE");
                bool applies = true;
                if (attackType != ENEATK_MAXHPRATIO) {
                    int enemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                    int spirit = player->searchInt("SEISHIN")->getData();
                    int roll = randomNumber(this)->getNumber() % 10000U;
                    if (rank * 5 * (enemyIntelligence * 3 / spirit + 100 - spirit / 40) <= roll) {
                        applies = false;
                    }
                }
                if (applies) {
                    if (attackType == ENEATK_MAXHPRATIO) {
                        time = getDBEneatk()->getRecordInt(attackNo, "KOUKATIME");
                    } else {
                        int baseTime = getDBEneatk()->getRecordInt(attackNo, "KOUKATIME");
                        int timeEnemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                        beDataObjInt *spiritProperty = player->searchInt("SEISHIN");
                        time = baseTime * (timeEnemyIntelligence * 3 / spiritProperty->_data + 100 - spiritProperty->_data / 40) / 100;
                    }
                }
                if (time == 0) {
                    time = -1;
                }
            }
            _messenger->clearInt();
            _messenger->appendInt(time);
            break;
        }
        case E2PATKDWNTIME: {
            igStringRef mode(_messenger->getString(1));
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            int attackNo = attackId % BULLET_KIND_GROUP_SIZE;
            if (strcmp(mode.p, "TIME") == 0) {
                const char *effectName = getDBEneatk()->getRecordString(attackNo, "KOUKA");
                int time = 0;
                if (strcmp(effectName, "freeze") == 0) {
                    int rank = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                    int enemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                    int spirit = player->searchInt("SEISHIN")->getData();
                    int roll = randomNumber(this)->getNumber() % 10000U;
                    int chanceBase = enemyIntelligence * 3 / spirit + 100 - spirit / 40;
                    int hitBase = rank * 160 / 100;
                    if (roll < hitBase * chanceBase) {
                        int baseTime = getDBEneatk()->getRecordInt(attackNo, "KOUKATIME");
                        time = baseTime * chanceBase / 100;
                    }
                    if (time == 0) {
                        time = -1;
                    }
                }
                _messenger->clearInt();
                _messenger->appendInt(time);
            } else if (strcmp(mode.p, "SUBAYASA") == 0) {
                player->searchIntList("DOWNDATA")->getData()->set(DOWN_SUBAYASA, 0);
                recomputeStats(playerIndex, true);
                int rank = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                int enemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                beDataObjInt *spirit = player->searchInt("SEISHIN");
                int penalty = rank + enemyIntelligence * 150 / spirit->getData() / 100 - spirit->getData() / 80;
                if (penalty < 20) {
                    penalty = 20;
                }
                if (penalty > 80) {
                    penalty = 80;
                }
                int speed = player->searchInt("SUBAYASA")->getData();
                _messenger->clearInt();
                _messenger->appendInt(speed * penalty / 100);
            /* A bug of the original: the player's script takes the answer off the critical rate, for which the player's own Freeze
             * asks with "CHIMEIRITSU"; from the hit rate it is far too much, and the hit rate itself never falls. */
            } else if (strcmp(mode.p, "MEICHURITSU") == 0) {
                player->searchIntList("DOWNDATA")->getData()->set(DOWN_CHIMEIRITSU, 0);
                recomputeStats(playerIndex, true);
                int rank = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                int enemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                beDataObjInt *spirit = player->searchInt("SEISHIN");
                int penalty = rank + enemyIntelligence * 150 / spirit->getData() / 100 - spirit->getData() / 80;
                if (penalty < 20) {
                    penalty = 20;
                }
                if (penalty > 80) {
                    penalty = 80;
                }
                int accuracy = player->searchInt("MEICHURITSU")->getData();
                _messenger->clearInt();
                _messenger->appendInt(accuracy * penalty / 100);
            }
            break;
        }
        case E2PPOWDWNTIME: {
            igStringRef mode(_messenger->getString(1));
            int playerIndex = _messenger->getInt(0);
            int enemyRecNo = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *player = playerData(this, playerIndex);
            int attackNo = attackId % BULLET_KIND_GROUP_SIZE;
            if (strcmp(mode.p, "TIME") == 0) {
                const char *effectName = getDBEneatk()->getRecordString(attackNo, "KOUKA");
                int time = 0;
                if (strcmp(effectName, "powerdown") == 0) {
                    int rank = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                    int enemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                    int spirit = player->searchInt("SEISHIN")->getData();
                    int roll = randomNumber(this)->getNumber() % 10000U;
                    int chanceBase = enemyIntelligence * 3 / spirit + 100 - spirit / 40;
                    int hitBase = rank * 160 / 100;
                    if (roll < hitBase * chanceBase) {
                        int baseTime = getDBEneatk()->getRecordInt(attackNo, "KOUKATIME");
                        time = baseTime * chanceBase / 100;
                    }
                    if (time == 0) {
                        time = -1;
                    }
                }
                _messenger->clearInt();
                _messenger->appendInt(time);
            } else if (strcmp(mode.p, "TSUYOSA") == 0) {
                player->searchIntList("DOWNDATA")->getData()->set(DOWN_TSUYOSA, 0);
                recomputeStats(playerIndex, true);
                int rank = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                int enemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                beDataObjInt *spirit = player->searchInt("SEISHIN");
                int penalty = rank + enemyIntelligence * 150 / spirit->getData() / 100 - spirit->getData() / 80;
                if (penalty < 20) {
                    penalty = 20;
                }
                if (penalty > 80) {
                    penalty = 80;
                }
                int strength = player->searchInt("TSUYOSA")->getData();
                _messenger->clearInt();
                _messenger->appendInt(strength * penalty / 100);
            } else if (strcmp(mode.p, "MAMORI") == 0) {
                player->searchIntList("DOWNDATA")->getData()->set(DOWN_MAMORI, 0);
                recomputeStats(playerIndex, true);
                int rank = getDBEneatk()->getRecordInt(attackNo, "KOUKARANK");
                int enemyIntelligence = getDBEnemy()->getRecordInt(enemyRecNo, "KASHIKOSA");
                beDataObjInt *spirit = player->searchInt("SEISHIN");
                int penalty = rank + enemyIntelligence * 150 / spirit->getData() / 100 - spirit->getData() / 80;
                if (penalty < 20) {
                    penalty = 20;
                }
                if (penalty > 80) {
                    penalty = 80;
                }
                int defense = player->searchInt("MAMORI")->getData();
                _messenger->clearInt();
                _messenger->appendInt(defense * penalty / 100);
            }
            break;
        }

        /* --- a technique for the party --- */
        case P2PKOUKAMAGIC: {
            int casterIndex = _messenger->getInt(0);
            int targetIndex = _messenger->getInt(1);
            int attackId = _messenger->getInt(2);
            beDataObjList *caster = playerData(this, casterIndex);
            if (casterIndex == targetIndex) {
                int techniqueNo = attackId % BULLET_KIND_GROUP_SIZE;
                if (techniqueNo == TECHNIQUE_HEAL || techniqueNo == TECHNIQUE_HEAL_ALL) {
                    int techniqueRow;
                    findTechniqueRow(caster, techniqueNo, &techniqueRow);
                    int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                    int skill;
                    if (skillNo != SKILL_FORCE) {
                        if (skillNo != SKILL_HEAL) {
                            skill = caster->searchIntList("SKILL")->getData()->get(skillNo);
                        } else {
                            skill = caster->searchIntList("SKILL")->getData()->get(SKILL_HEAL);
                        }
                    } else {
                        skill = caster->searchIntList("SKILL")->getData()->get(SKILL_FORCE);
                    }
                    int baseHp = getDBPcTech()->getRecordInt(techniqueRow, "HP");
                    int baseAmount = baseHp + skill;
                    int amount = baseAmount + caster->searchInt("KASHIKOSA")->getData();
                    changeHp(casterIndex, amount, NO_ABSOLUTE_HP);
                    if (techniqueNo == TECHNIQUE_HEAL_ALL) {
                        igVec3f center;
                        _messenger->sendNamed("PLAYER", caster->searchString("DIGIMONNAME")->getData(), casterIndex, "GETMATRIX");
                        _messenger->getMatrix(0).getTranslation(center);
                        igSmartPointer<igIntList> nearby = collectNearbyNonzeroHp("PLAYER", casterIndex, &center);
                        int count = nearby->_count;
                        for (int i = 0; i < count; i++) {
                            int target = nearby->get(i);
                            changeHp(target, amount, NO_ABSOLUTE_HP);
                            _messenger->prepareDelayedSelection("PLAYER", playerData(this, target)->searchString("DIGIMONNAME")->getData(), target);
                            _messenger->appendString("x_250healhit00");
                            _messenger->appendString("SQ_HEALEFONLY");
                            _messenger->appendFloat(1.0f);
                            _messenger->appendVec3(igVec3f(g_vec3Zero));
                            _messenger->appendBool(false);
                            _messenger->appendBool(true);
                            _messenger->enqueueSelected("SETEFFECT", 1);
                        }
                    }
                } else if (techniqueNo == TECHNIQUE_CURE || techniqueNo == TECHNIQUE_CURE_ALL) {
                    int techniqueRow;
                    findTechniqueRow(caster, techniqueNo, &techniqueRow);
                    int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                    int skill;  /* read, never used */
                    switch (skillNo) {
                    default: skill = caster->searchIntList("SKILL")->getData()->get(skillNo); break;
                    case SKILL_HEAL: skill = caster->searchIntList("SKILL")->getData()->get(SKILL_HEAL); break;
                    case SKILL_FORCE: skill = caster->searchIntList("SKILL")->getData()->get(SKILL_FORCE); break;
                    }
                    _messenger->sendNamed("PLAYER", caster->searchString("DIGIMONNAME")->getData(), casterIndex, "GETPEBASEWORK");
                    void *casterRam = _messenger->getObject(0);
                    beNDMWMdlPEBaseInfoWork *casterWork = (beNDMWMdlPEBaseInfoWork *)_messenger->getObject(1);
                    if (casterWork->isPoisoned()) {
                        int chance = techniqueRow - techniqueNo + 5 - casterWork->_poisonEndurance;
                        int roll = randomNumber(this)->getNumber() % 10U;
                        if (chance >= roll) {
                            casterWork->curePoison((beBaseInfoRam *)casterRam);
                        }
                    }
                    if (techniqueNo == TECHNIQUE_CURE_ALL) {
                        igVec3f center;
                        _messenger->sendNamed("PLAYER", caster->searchString("DIGIMONNAME")->getData(), casterIndex, "GETMATRIX");
                        _messenger->getMatrix(0).getTranslation(center);
                        igSmartPointer<igIntList> nearby = collectNearbyNonzeroHp("PLAYER", casterIndex, &center);
                        int count = nearby->_count;
                        for (int i = 0; i < count; i++) {
                            int target = nearby->get(i);
                            beDataObjList *player = playerData(this, target);
                            _messenger->sendNamed("PLAYER", player->searchString("DIGIMONNAME")->getData(), target, "GETPEBASEWORK");
                            void *targetRam = _messenger->getObject(0);
                            beNDMWMdlPEBaseInfoWork *targetWork = (beNDMWMdlPEBaseInfoWork *)_messenger->getObject(1);
                            if (targetWork->isPoisoned()) {
                                int targetChance = techniqueRow - techniqueNo + 5 - targetWork->_poisonEndurance;
                                int targetRoll = randomNumber(this)->getNumber() % 10U;
                                if (targetChance >= targetRoll) {
                                    targetWork->curePoison((beBaseInfoRam *)targetRam);
                                }
                            }
                            _messenger->prepareDelayedSelection("PLAYER", player->searchString("DIGIMONNAME")->getData(), target);
                            _messenger->appendString("x_250curehit00");
                            _messenger->appendString("SQ_CUREEFONLY");
                            _messenger->appendFloat(1.0f);
                            _messenger->appendVec3(igVec3f(g_vec3Zero));
                            _messenger->appendBool(false);
                            _messenger->appendBool(true);
                            _messenger->enqueueSelected("SETEFFECT", 1);
                        }
                    }
                } else if (techniqueNo == TECHNIQUE_RAISE || techniqueNo == -TECHNIQUE_RAISE) {
                    int percent;
                    int hp;
                    igVec3f center;
                    if (techniqueNo >= 0) {
                        int techniqueRow;
                        findTechniqueRow(caster, techniqueNo, &techniqueRow);
                        percent = g_raisePercent[techniqueRow - TECHNIQUE_RAISE];
                        hp = g_raiseHp[techniqueRow - TECHNIQUE_RAISE];
                    } else {
                        percent = g_raisePercent[0];
                        hp = g_raiseHp[0];
                    }
                    igMatrix44f matrix;
                    _messenger->sendNamed("PLAYER", caster->searchString("DIGIMONNAME")->getData(), casterIndex, "GETMATRIX");
                    matrix = _messenger->getMatrix(0);
                    matrix.getTranslation(center);
                    igSmartPointer<igIntList> nearby = collectNearbyNonzeroHp("PLAYER2", -1, &center);
                    int count = nearby->_count;
                    for (int i = 0; i < count; i++) {
                        _messenger->selectReceivers("PLAYER2", 0, nearby->get(i));
                        _messenger->appendMatrix(matrix);
                        _messenger->appendInt(percent);
                        _messenger->appendInt(hp);
                        _messenger->dispatchSelected("RAISE");
                    }
                } else if (techniqueNo == TECHNIQUE_SPEED_UP) {
                    igVec3f center;
                    int techniqueRow;
                    findTechniqueRow(caster, techniqueNo, &techniqueRow);
                    int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                    int intelligence = caster->searchInt("KASHIKOSA")->getData();
                    int timeBase = getDBPcTech()->getRecordInt(techniqueRow, "TIME");
                    int duration = timeBase + intelligence;
                    int skill = caster->searchIntList("SKILL")->getData()->get(skillNo);
                    int techSpeed = getDBPcTech()->getRecordInt(techniqueRow, "SUBAYASA");
                    int boost = skill / 5 + techSpeed;
                    _messenger->sendNamed("PLAYER", caster->searchString("DIGIMONNAME")->getData(), casterIndex, "GETMATRIX");
                    _messenger->getMatrix(0).getTranslation(center);
                    igSmartPointer<igIntList> nearby = collectNearbyNonzeroHp("PLAYER", casterIndex, &center);
                    nearby->append(casterIndex);
                    int count = nearby->_count;
                    for (int i = 0; i < count; i++) {
                        int target = nearby->get(i);
                        beDataObjList *player = playerData(this, target);
                        int crit = getDBPcTech()->getRecordInt(techniqueRow, "CHIMEIRITSU");
                        int paralysis = getDBPcTech()->getRecordInt(techniqueRow, "MHIRITSU");
                        int evade = getDBPcTech()->getRecordInt(techniqueRow, "KAIHIRITSU");
                        _messenger->pushArgContext();
                        _messenger->selectReceivers("PLAYER", player->searchString("DIGIMONNAME")->getData(), target);
                        _messenger->appendInt(duration);
                        _messenger->appendInt(boost);
                        _messenger->appendInt(crit);
                        _messenger->appendInt(paralysis);
                        _messenger->appendInt(evade);
                        _messenger->dispatchSelected("SETSPEEDUP");
                        if (target != casterIndex) {
                            _messenger->prepareDelayedSelection("PLAYER", player->searchString("DIGIMONNAME")->getData(), target);
                            _messenger->appendString("x_250uphit00");
                            _messenger->appendString("SQ_UPEFONLY");
                            _messenger->appendFloat(1.0f);
                            _messenger->appendVec3(igVec3f(g_vec3Zero));
                            _messenger->appendBool(false);
                            _messenger->appendBool(true);
                            _messenger->enqueueSelected("SETEFFECT", 1);
                        }
                        _messenger->popArgContext();
                    }
                } else if (techniqueNo == TECHNIQUE_POWER_UP) {
                    igVec3f center;
                    int techniqueRow;
                    findTechniqueRow(caster, techniqueNo, &techniqueRow);
                    int intelligence = caster->searchInt("KASHIKOSA")->getData();
                    int timeBase = getDBPcTech()->getRecordInt(techniqueRow, "TIME");
                    int duration = timeBase + intelligence;
                    int skillNo = getDBPcTech()->getRecordInt(techniqueRow, "SKILL");
                    int skill = caster->searchIntList("SKILL")->getData()->get(skillNo);
                    beDataBase *techTable = getDBPcTech();
                    int skillBonus = skill / 5;
                    int maxHp = techTable->getRecordInt(techniqueRow, "MAXHP");
                    int maxHpBonus = skillBonus + maxHp;
                    int strength = getDBPcTech()->getRecordInt(techniqueRow, "TSUYOSA");
                    int strengthBonus = skillBonus + strength;
                    int defense = getDBPcTech()->getRecordInt(techniqueRow, "MAMORI");
                    int defenseBonus = skillBonus + defense;
                    _messenger->sendNamed("PLAYER", caster->searchString("DIGIMONNAME")->getData(), casterIndex, "GETMATRIX");
                    _messenger->getMatrix(0).getTranslation(center);
                    igSmartPointer<igIntList> nearby = collectNearbyNonzeroHp("PLAYER", casterIndex, &center);
                    nearby->append(casterIndex);
                    int count = nearby->_count;
                    for (int i = 0; i < count; i++) {
                        int target = nearby->get(i);
                        beDataObjList *player = playerData(this, target);
                        _messenger->pushArgContext();
                        _messenger->selectReceivers("PLAYER", player->searchString("DIGIMONNAME")->getData(), target);
                        _messenger->appendInt(duration);
                        _messenger->appendInt(strengthBonus);
                        _messenger->appendInt(defenseBonus);
                        _messenger->appendInt(maxHpBonus);
                        _messenger->dispatchSelected("SETPOWERUP");
                        if (target != casterIndex) {
                            _messenger->prepareDelayedSelection("PLAYER", player->searchString("DIGIMONNAME")->getData(), target);
                            _messenger->appendString("x_250uphit00");
                            _messenger->appendString("SQ_UPEFONLY");
                            _messenger->appendFloat(1.0f);
                            _messenger->appendVec3(igVec3f(g_vec3Zero));
                            _messenger->appendBool(false);
                            _messenger->appendBool(true);
                            _messenger->enqueueSelected("SETEFFECT", 1);
                        }
                        _messenger->popArgContext();
                    }
                } else if (techniqueNo == TECHNIQUE_REFRACT) {
                    igVec3f center;
                    int techniqueRow;
                    findTechniqueRow(caster, techniqueNo, &techniqueRow);
                    int time = getDBPcTech()->getRecordInt(techniqueRow, "TIME");
                    int fire = getDBPcTech()->getRecordInt(techniqueRow, "FIRE");
                    int ice = getDBPcTech()->getRecordInt(techniqueRow, "ICE");
                    int thunder = getDBPcTech()->getRecordInt(techniqueRow, "THUNDER");
                    int dark = getDBPcTech()->getRecordInt(techniqueRow, "DARK");
                    _messenger->sendNamed("PLAYER", caster->searchString("DIGIMONNAME")->getData(), casterIndex, "GETMATRIX");
                    _messenger->getMatrix(0).getTranslation(center);
                    igSmartPointer<igIntList> nearby = collectNearbyNonzeroHp("PLAYER", casterIndex, &center);
                    nearby->append(casterIndex);
                    int count = nearby->_count;
                    for (int i = 0; i < count; i++) {
                        int target = nearby->get(i);
                        beDataObjList *player = playerData(this, target);
                        _messenger->pushArgContext();
                        _messenger->selectReceivers("PLAYER", player->searchString("DIGIMONNAME")->getData(), target);
                        _messenger->appendInt(time);
                        _messenger->appendInt(fire);
                        _messenger->appendInt(ice);
                        _messenger->appendInt(thunder);
                        _messenger->appendInt(dark);
                        _messenger->dispatchSelected("SETREFRACT");
                        if (target != casterIndex) {
                            _messenger->prepareDelayedSelection("PLAYER", player->searchString("DIGIMONNAME")->getData(), target);
                            _messenger->appendString("x_250uphit00");
                            _messenger->appendString("SQ_UPEFONLY");
                            _messenger->appendFloat(1.0f);
                            _messenger->appendVec3(igVec3f(g_vec3Zero));
                            _messenger->appendBool(false);
                            _messenger->appendBool(true);
                            _messenger->enqueueSelected("SETEFFECT", 1);
                        }
                        _messenger->popArgContext();
                    }
                }
                _messenger->clearInt();
                _messenger->appendInt(1);
            }
            break;
        }
        }
        return true;
    }

    /* --- the backup chip --- */
    case BKCHIPBITEXP: {
        int playerIndex = _messenger->getInt(0);
        beDataObjList *commonData = commonDataList(this);
        beDataObjList *player = playerData(this, playerIndex);
        const char *modelName = player->searchString("DIGIMONNAME")->getData();
        commonData->searchStringList("BKCHIPNAME")->getData()->set(playerIndex, modelName);
        /* matching construct: natural, set in its declaration or read through getData(): 7 words differ */
        int bitAmount;
        int bitSlot = playerIndex * 2;
        bitAmount = player->searchInt("BIT")->_data;
        /* A bug of the original: at level 1 and at the highest one the chip's EXP is not written, so what an earlier chip that
         * nobody picked up held stays in it and is given to whoever raises this one. */
        commonData->searchIntList("BKCHIPDATA")->getData()->set(bitSlot, bitAmount);
        player->searchInt("BIT")->setData(0);
        int expSlot = bitSlot + 1;
        int level = player->searchInt("LEVEL")->getData();
        if (level != MAX_LEVEL && level != 1) {
            int currentExp = player->searchInt("EXP")->getData();
            /* The chip takes a fifth of the experience the previous level needed, but never the level itself. A level starts at 200
             * per level below it plus (level + 139) per square of those levels. */
            int levelBaseExp = (level - 1) * 200 + (level + 139) * ((level - 1) * (level - 1));
            int newExp = currentExp - (levelBaseExp - ((level - 2) * 200 + (level - 1 + 139) * ((level - 2) * (level - 2)))) * 2 / 10;
            if (newExp < levelBaseExp) {
                newExp = levelBaseExp;
            }
            int expLost = currentExp - newExp;
            commonData->searchIntList("BKCHIPDATA")->getData()->set(expSlot, expLost);
            player->searchInt("EXP")->setData(newExp);
        }
        return true;
    }
    default:
        return false;
    }
    return true;
}
}
}
