/* be: the game object scripts call as `be:<function>(...)`. The Lua class `be` binds the 116
 * native functions below to one dispatcher; the C++ class `be` is the insight manager that
 * finds the other managers those functions talk to. */
#include "dw4/lua/igLuaGlue.h"
#include "dw4/game/beDataObjBool.h"
#include "dw4/game/beDataObjBoolList.h"
#include "dw4/game/beDataObjIntList.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beDataObjString.h"
#include "dw4/game/beDataObjStringList.h"
#include "dw4/game/beMatCtrl.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beModelCtrlInfoRamData.h"
#include "dw4/game/beSystem.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/lua/igLuaState.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/game/beDemoManager.h"
#include "dw4/support/ClassRegistration.h"
#include "dw4/game/be.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/country.h"
#include "dw4/maths/igMathConstants.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/core/igMemory.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igStringObj.h"
#include "dw4/datapump/igUtils.h"
#include "dw4/maths/igMath.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "dw4/game/receivers.h"

/* bePlayer_GetStruct's record slots: the shared record, then one per player (index + 1). */
#define PLAYER_SLOT_COMMON 0
#define PLAYER_SLOT_FIRST 1

/* A bullet kind is group * 10000 + sub-kind. */
#define BULLET_KIND_GROUP_SIZE 10000
#define BULLET_KIND_TECHNIQUE_GROUP 4
#define BULLET_KIND_RANK_BONUS_GROUP_A 2
#define BULLET_KIND_RANK_BONUS_GROUP_B 3
#define BULLET_SUBKIND_POISON 20
#define BULLET_SUBKIND_ATTACK_DOWN 70
#define BULLET_SUBKIND_POWER_DOWN 85
#define BULLET_SUBKIND_SLEEP 90
#define BULLET_SUBKIND_BIND 95
#define PLAYER_BULLET_WEAPON_END 1000
#define PLAYER_BULLET_RANGE_A_END 60000
#define PLAYER_BULLET_RANGE_B_BEGIN 80000
#define PLAYER_BULLET_RANGE_B_END 90000
#define DAMAGE_RANK2_FRACTION 0.5f
#define DAMAGE_RANK1_FRACTION 0.25f

/* FLGisOn's pseudo-flag: on while any player has joined. */
#define FLAG_PLAYERS_JOINED 1000


/* A floating number: the MODELCTRL info that finds it a free slot and plays its sequence, the
 * NUMBERCTRL info that shows the value, and the sequence for each digit count (1 to 5). */
struct FloatingNumberStyleData {
    const char *modelInfoName;
    const char *numberInfoName;
    const char *digitSequences[5];
};

namespace Gap {
namespace Bec {
/* The Lua class `be`, the object scripts call the native API through. */
struct beLuaWrapper : igLuaGlue::Class {
    static void *operator new(unsigned int size, igMemoryPool *pool) {
        return Gap::Core::igMemory::igMallocFromPool(size, pool);
    }
    static void operator delete(void *memory, igMemoryPool *) {
        Gap::Core::igMemory::igFreeToPool(memory, igLuaGlue::_MemPool);
    }
    beLuaWrapper();
    void registerMethods();
};
}

/* The Lua class `Bec`, the namespace the game's classes are bound under. */
struct BecLuaWrapper : igLuaGlue::Class {
    static void *operator new(unsigned int size, igMemoryPool *pool) {
        return Gap::Core::igMemory::igMallocFromPool(size, pool);
    }
    static void operator delete(void *memory, igMemoryPool *) {
        Gap::Core::igMemory::igFreeToPool(memory, igLuaGlue::_MemPool);
    }
    BecLuaWrapper();
};
}

extern "C" {
/* This file. */
int LuaAPI_Dispatch(lua_State *L);
igLuaGlue::Class *beLuaWrapper_Create(void);
igLuaGlue::Class *BecLuaWrapper_Create(void);
beDataObjList *bePlayer_GetStruct(int slot);
bool SYSisJoinPlayer(int playerIndex);
const char *SYSgetPlayerName(int playerIndex);
const char *SYSgetWeaponName(int playerIndex, int slot);
int SYSgetPlayerNinzu(void);
int SYSgetDifficulty(void);
void SYSsetDifficulty(int difficulty);
int SYSgetCameraMode(void);
int SYSgetLightMode(void);
int SYSgetArea(void);
int SYSgetCountry(void);
int SYSgetTarget(void);
int SYSgetIsPackOnly(void);
unsigned int SYSgetRandom(unsigned int range);
const char *SYSgetGateStageName(void);
int SYSgetGateStageNo(void);
bool SYSctlDeviceFolder(const char *command, int index, const char *itemDb, int itemId, int extra0, int extra1);
bool SYSctlDiskFolder(const char *command, int index, int itemId, int count);
bool SYSctlFlagFolder(const char *command, int index);
int SYSctlBit(const char *command, int index, int value);
int SYSgetPlayerLevel(int playerIndex);
int SYSgetPlayerDigimon(int playerIndex);
bool SYSisGetShinkaDigimon(int playerIndex, int species);
int SYSctlCardFolder(const char *command, int index);
int SYSctlShinka(const char *command, int playerIndex, int species);
int SYSctlPlayer(const char *property, const char *command, int playerIndex, int value);
void CFLclear(void);
void CFLsetName(const char *name);
const char *CFLgetFolderName(void);
void sd_29(const char *group, const char *infoName, int ramNo, const char *message, const char *args);
void sd_30(const char *group, const char *infoName, int ramNo, const char *message);
void sd_31(const char *group, const char *infoName, int ramNo, const char *message, const char *args, long long delay);
void sd_32(const char *group, const char *infoName, int ramNo, const char *message, long long delay);
bool MATisPlayer(void);
bool MATisAllPlayer(void);
int MATgetPlayerNo(void);
bool MATisRidePlayer(int player);
bool MATisRideOffPlayer(int player);
int MATgetPlayerMatStat(int player);
void MATsetRun(bool run);
void DMsetSD_40(const char *group, const char *infoName, int ramNo, const char *message, const char *param, long long sendTime);
void DMsetSD_41(const char *group, const char *infoName, int ramNo, const char *message, const char *param);
void DMsetSD_42(const char *group, const char *infoName, int ramNo, const char *message, long long sendTime);
void DMsetSD_43(const char *group, const char *infoName, int ramNo, const char *message);
void DMchkSD_44(const char *group, const char *infoName, int ramNo, const char *message, const char *param, const char *condition);
void DMchkSD_45(const char *group, const char *infoName, int ramNo, const char *message, const char *condition);
void DMsetLua(const char *chunk);
void DMmsgBox(const char *text, int ramNo);
void DMswtSD_46(const char *group, const char *infoName, int ramNo, const char *message, const char *param);
void DMswtSD_47(const char *group, const char *infoName, int ramNo, const char *message);
void DMswtEnd(void);
void DMcase(int ramNo);
void DMrun(void);
int DMgetCount(void);
bool FLGisOn(int flagNo);
void FLGset(int flagNo, bool on);
void FLGflip(int flagNo);
void COUNTERset(int counterNo, int value);
int COUNTERget(int counterNo);
int MDLgetRamNo(void);
const char *MDLgetInfoName(void);
char *MDLgetPosStr(float x, float y, float z);
char *MDLgetRotStr(float x, float y, float z);
int MDLgetMHp(void);
int MDLgetHp(void);
void MDLaddHp(int amount);
void MDLsetSeq(const char *sequence);
void MDLsetSD(const char *message, const char *args);
bool MDLisLive(const char *infoName, int ramNo);
int MDLgetBulletKind(void);
const char *MDLgetBulletName(void);
int MDLgetBulletBoxNo(void);
void MDLdspDamage(int damage);
void MDLdspDamageP(int damage);
void MDLdspExp(int exp);
void MDLsetDMGTurn(int isOn);
bool MDLisCallName(const char *name);
void MDLsetWorldPosTarget_78(float x, float y, float z);
void MDLsetWorldPosTarget_79(const char *text);
float MDLgetKyoriSquare(float x, float y, float z);
int MDLgetRecNo(void);
bool MDLisSeqName(const char *sequence);
bool MDLisStatus(const char *infoName, int ramNo, const char *status);
int PLAYERgetPos(void);
char *PLAYERgetDataStr(int point, int index, float yaw);
char *PLAYERgetPosStr(int ramNo, float x, float y, float z);
void MsgBox(const char *text, int ramNo);
void ShutDown(void);
int TXTgetCallNo(void);
bool BLTisPlayerBullet(void);
int BLTgetShootRamNo(void);
bool BLTisHitCheck(void);
bool BLTisCritical(void);
int BLTgetDamageValue(bool critical);
int BLTgetDamageRank(int currentHp, bool isCritical);
const char *BLTgetAttributeStr(void);
int BLTgetStunTime(int damage, bool isCritical);
int BLTgetPoisonTime(const char *effectKey);
int BLTgetSleepTime(void);
int BLTgetBindTime(void);
int BLTgetAttackDownTime(const char *effectKey);
int BLTgetPowerDownTime(const char *effectKey);
void BLTcalcSkillUp(bool landed, bool isCritical);
int BLTcalcEXPUp(void);
bool BLPisHitCheck(void);
int BLPgetDamageValue(void);
const char *BLPgetAttackZokusei(void);
int BLPgetDamageRank(int hpLeft, int damage);
int BLPgetStunTime(int damage, int hitKind);
int BLPgetPoisonTime(const char *effectKey);
int BLPgetSleepTime(void);
int BLPgetBindTime(void);
int BLPgetAttackDownTime(const char *effectKey);
int BLPgetPowerDownTime(const char *effectKey);
int BLPcalcKoukaMagic(void);
void LISsetDifficultMax(int maxDifficulty);

/* The managers be::begin finds, and the be itself. */
extern beSystem *g_beSystem;
extern beMessenger *g_beMessenger;
extern beMatCtrl *g_matCtrl;
extern beDemoManager *g_beDemoManager;
extern be *g_be;

/* The last FIGHTCALC damage reply: damage, attribute index and rank flag. */
extern int g_damageResult;
extern int g_attackZokusei;
extern int g_damageFlag;

/* Result strings the string getters return. */
extern char g_mdlPosStrBuffer[64];
extern char g_mdlRotStrBuffer[64];
extern char g_playerDataStrBuffer[64];
extern char g_playerPosStrBuffer[64];

}


/* The Lua functions `be` hands the binding, with the argument codes of each. */
/* 116 functions share 107 names: overloads bind under one. The other two names of the table, Bec and be, are used by no function. */
const int LUA_API_FUNCTION_COUNT = 116;

const char *g_luaApiFunctionNames[109] = {
    "MATsetRun", "sd", "MDLisLive", "BLPcalcKoukaMagic",
    "BLTisPlayerBullet", "MDLisCallName", "BLPgetAttackDownTime", "MDLsetSeq",
    "BLTgetDamageValue", "SYSctlPlayer", "SYSisGetShinkaDigimon", "MDLdspDamageP",
    "MDLgetPosStr", "SYSgetArea", "MDLgetRecNo", "SYSctlCardFolder",
    "MDLgetMHp", "BLTgetBindTime", "SYSgetLightMode", "BLTgetDamageRank",
    "SYSgetIsPackOnly", "MDLisSeqName", "MDLsetDMGTurn", "DMrun",
    "BLPgetPoisonTime", "Bec", "CFLsetName", "LISsetDifficultMax",
    "SYSgetRandom", "BLTgetShootRamNo", "COUNTERset", "MATisPlayer",
    "MsgBox", "MATisRidePlayer", "MDLsetSD", "PLAYERgetPosStr",
    "PLAYERgetDataStr", "MDLgetBulletName", "TXTgetCallNo", "MDLgetRotStr",
    "MATgetPlayerMatStat", "SYSsetDifficulty", "BLPgetSleepTime", "BLTgetStunTime",
    "MDLgetInfoName", "MDLgetRamNo", "BLPgetBindTime", "MDLaddHp",
    "BLPgetStunTime", "SYSisJoinPlayer", "BLTisCritical", "MDLgetBulletBoxNo",
    "BLPgetDamageRank", "BLPgetAttackZokusei", "DMchkSD", "BLPisHitCheck",
    "SYSgetPlayerName", "SYSgetPlayerLevel", "BLPgetDamageValue", "BLTgetAttributeStr",
    "BLTcalcEXPUp", "BLTcalcSkillUp", "SYSgetCountry", "BLTgetPowerDownTime",
    "SYSgetDifficulty", "BLTisHitCheck", "FLGflip", "BLTgetSleepTime",
    "SYSgetPlayerDigimon", "BLTgetPoisonTime", "MDLisStatus", "SYSctlDeviceFolder",
    "SYSgetGateStageName", "DMswtEnd", "MDLgetKyoriSquare", "MDLsetWorldPosTarget",
    "ShutDown", "MDLdspDamage", "SYSctlDiskFolder", "MATisRideOffPlayer",
    "PLAYERgetPos", "MDLgetBulletKind", "MATisAllPlayer", "MATgetPlayerNo",
    "SYSctlBit", "DMmsgBox", "FLGisOn", "SYSgetGateStageNo",
    "SYSgetPlayerNinzu", "SYSctlFlagFolder", "CFLclear", "DMswtSD",
    "MDLgetHp", "CFLgetFolderName", "be", "SYSgetCameraMode",
    "BLPgetPowerDownTime", "DMsetSD", "DMgetCount", "FLGset",
    "MDLdspExp", "DMsetLua", "DMcase", "COUNTERget",
    "SYSgetTarget", "SYSsetGateStage", "SYSctlShinka", "BLTgetAttackDownTime",
    "SYSgetWeaponName",
};

/* A function's code words, as igLuaGlue::Method::createMethods reads them: its place in the names, its number of
 * arguments and its case in LuaAPI_Dispatch; then the type of its result and of each argument. */
#define LUA_FUNCTION(name, argumentCount, id) ((name) << 13 | (argumentCount) << 8 | (id))
enum LuaTypeCode {
    kLuaInt = igLuaGlue::kInt,
    kLuaLong = igLuaGlue::kLong,
    kLuaBool = igLuaGlue::kBool,
    kLuaFloat = igLuaGlue::kFloat,
    kLuaString = igLuaGlue::kString,
    kLuaVoid = igLuaGlue::kVoid,
    kLuaStatic = igLuaGlue::Type::kStatic << 7
};

const unsigned int g_luaApiFunctionCodes[400] = {
    /* bool SYSisJoinPlayer(int) */
    LUA_FUNCTION(49, 1, 0), kLuaStatic | kLuaBool, kLuaInt,
    /* const char *SYSgetPlayerName(int) */
    LUA_FUNCTION(56, 1, 1), kLuaStatic | kLuaString, kLuaInt,
    /* int SYSgetPlayerNinzu() */
    LUA_FUNCTION(88, 0, 2), kLuaStatic | kLuaInt,
    /* const char *SYSgetWeaponName(int, int) */
    LUA_FUNCTION(108, 2, 3), kLuaStatic | kLuaString, kLuaInt, kLuaInt,
    /* int SYSgetRandom(int) */
    LUA_FUNCTION(28, 1, 4), kLuaStatic | kLuaInt, kLuaInt,
    /* int SYSgetDifficulty() */
    LUA_FUNCTION(64, 0, 5), kLuaStatic | kLuaInt,
    /* void SYSsetDifficulty(int) */
    LUA_FUNCTION(41, 1, 6), kLuaStatic | kLuaVoid, kLuaInt,
    /* int SYSgetCameraMode() */
    LUA_FUNCTION(95, 0, 7), kLuaStatic | kLuaInt,
    /* int SYSgetLightMode() */
    LUA_FUNCTION(18, 0, 8), kLuaStatic | kLuaInt,
    /* int SYSgetArea() */
    LUA_FUNCTION(13, 0, 9), kLuaStatic | kLuaInt,
    /* int SYSgetCountry() */
    LUA_FUNCTION(62, 0, 10), kLuaStatic | kLuaInt,
    /* int SYSgetTarget() */
    LUA_FUNCTION(104, 0, 11), kLuaStatic | kLuaInt,
    /* int SYSgetIsPackOnly() */
    LUA_FUNCTION(20, 0, 12), kLuaStatic | kLuaInt,
    /* void SYSsetGateStage(const char *, int) */
    LUA_FUNCTION(105, 2, 13), kLuaStatic | kLuaVoid, kLuaString, kLuaInt,
    /* const char *SYSgetGateStageName() */
    LUA_FUNCTION(72, 0, 14), kLuaStatic | kLuaString,
    /* int SYSgetGateStageNo() */
    LUA_FUNCTION(87, 0, 15), kLuaStatic | kLuaInt,
    /* bool SYSctlDeviceFolder(const char *, int, const char *, int, int, int) */
    LUA_FUNCTION(71, 6, 16), kLuaStatic | kLuaBool, kLuaString, kLuaInt, kLuaString, kLuaInt, kLuaInt, kLuaInt,
    /* bool SYSctlDiskFolder(const char *, int, int, int) */
    LUA_FUNCTION(78, 4, 17), kLuaStatic | kLuaBool, kLuaString, kLuaInt, kLuaInt, kLuaInt,
    /* bool SYSctlFlagFolder(const char *, int) */
    LUA_FUNCTION(89, 2, 18), kLuaStatic | kLuaBool, kLuaString, kLuaInt,
    /* int SYSgetPlayerLevel(int) */
    LUA_FUNCTION(57, 1, 19), kLuaStatic | kLuaInt, kLuaInt,
    /* int SYSgetPlayerDigimon(int) */
    LUA_FUNCTION(68, 1, 20), kLuaStatic | kLuaInt, kLuaInt,
    /* bool SYSisGetShinkaDigimon(int, int) */
    LUA_FUNCTION(10, 2, 21), kLuaStatic | kLuaBool, kLuaInt, kLuaInt,
    /* int SYSctlCardFolder(const char *, int) */
    LUA_FUNCTION(15, 2, 22), kLuaStatic | kLuaInt, kLuaString, kLuaInt,
    /* int SYSctlBit(const char *, int, int) */
    LUA_FUNCTION(84, 3, 23), kLuaStatic | kLuaInt, kLuaString, kLuaInt, kLuaInt,
    /* int SYSctlShinka(const char *, int, int) */
    LUA_FUNCTION(106, 3, 24), kLuaStatic | kLuaInt, kLuaString, kLuaInt, kLuaInt,
    /* int SYSctlPlayer(const char *, const char *, int, int) */
    LUA_FUNCTION(9, 4, 25), kLuaStatic | kLuaInt, kLuaString, kLuaString, kLuaInt, kLuaInt,
    /* void CFLclear() */
    LUA_FUNCTION(90, 0, 26), kLuaStatic | kLuaVoid,
    /* void CFLsetName(const char *) */
    LUA_FUNCTION(26, 1, 27), kLuaStatic | kLuaVoid, kLuaString,
    /* const char *CFLgetFolderName() */
    LUA_FUNCTION(93, 0, 28), kLuaStatic | kLuaString,
    /* void sd(const char *, const char *, int, const char *, const char *) */
    LUA_FUNCTION(1, 5, 29), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString, kLuaString,
    /* void sd(const char *, const char *, int, const char *) */
    LUA_FUNCTION(1, 4, 30), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString,
    /* void sd(const char *, const char *, int, const char *, const char *, long) */
    LUA_FUNCTION(1, 6, 31), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString, kLuaString, kLuaLong,
    /* void sd(const char *, const char *, int, const char *, long) */
    LUA_FUNCTION(1, 5, 32), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString, kLuaLong,
    /* bool MATisPlayer() */
    LUA_FUNCTION(31, 0, 33), kLuaStatic | kLuaBool,
    /* bool MATisAllPlayer() */
    LUA_FUNCTION(82, 0, 34), kLuaStatic | kLuaBool,
    /* int MATgetPlayerNo() */
    LUA_FUNCTION(83, 0, 35), kLuaStatic | kLuaInt,
    /* int MATisRidePlayer(int) */
    LUA_FUNCTION(33, 1, 36), kLuaStatic | kLuaInt, kLuaInt,
    /* int MATisRideOffPlayer(int) */
    LUA_FUNCTION(79, 1, 37), kLuaStatic | kLuaInt, kLuaInt,
    /* int MATgetPlayerMatStat(int) */
    LUA_FUNCTION(40, 1, 38), kLuaStatic | kLuaInt, kLuaInt,
    /* void MATsetRun(bool) */
    LUA_FUNCTION(0, 1, 39), kLuaStatic | kLuaVoid, kLuaBool,
    /* void DMsetSD(const char *, const char *, int, const char *, const char *, long) */
    LUA_FUNCTION(97, 6, 40), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString, kLuaString, kLuaLong,
    /* void DMsetSD(const char *, const char *, int, const char *, const char *) */
    LUA_FUNCTION(97, 5, 41), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString, kLuaString,
    /* void DMsetSD(const char *, const char *, int, const char *, long) */
    LUA_FUNCTION(97, 5, 42), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString, kLuaLong,
    /* void DMsetSD(const char *, const char *, int, const char *) */
    LUA_FUNCTION(97, 4, 43), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString,
    /* void DMchkSD(const char *, const char *, int, const char *, const char *, const char *) */
    LUA_FUNCTION(54, 6, 44), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString, kLuaString, kLuaString,
    /* void DMchkSD(const char *, const char *, int, const char *, const char *) */
    LUA_FUNCTION(54, 5, 45), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString, kLuaString,
    /* void DMswtSD(const char *, const char *, int, const char *, const char *) */
    LUA_FUNCTION(91, 5, 46), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString, kLuaString,
    /* void DMswtSD(const char *, const char *, int, const char *) */
    LUA_FUNCTION(91, 4, 47), kLuaStatic | kLuaVoid, kLuaString, kLuaString, kLuaInt, kLuaString,
    /* void DMswtEnd() */
    LUA_FUNCTION(73, 0, 48), kLuaStatic | kLuaVoid,
    /* void DMcase(int) */
    LUA_FUNCTION(102, 1, 49), kLuaStatic | kLuaVoid, kLuaInt,
    /* void DMsetLua(const char *) */
    LUA_FUNCTION(101, 1, 50), kLuaStatic | kLuaVoid, kLuaString,
    /* void DMmsgBox(const char *, int) */
    LUA_FUNCTION(85, 2, 51), kLuaStatic | kLuaVoid, kLuaString, kLuaInt,
    /* void DMrun() */
    LUA_FUNCTION(23, 0, 52), kLuaStatic | kLuaVoid,
    /* int DMgetCount() */
    LUA_FUNCTION(98, 0, 53), kLuaStatic | kLuaInt,
    /* bool FLGisOn(int) */
    LUA_FUNCTION(86, 1, 54), kLuaStatic | kLuaBool, kLuaInt,
    /* void FLGset(int, bool) */
    LUA_FUNCTION(99, 2, 55), kLuaStatic | kLuaVoid, kLuaInt, kLuaBool,
    /* void FLGflip(int) */
    LUA_FUNCTION(66, 1, 56), kLuaStatic | kLuaVoid, kLuaInt,
    /* void COUNTERset(int, int) */
    LUA_FUNCTION(30, 2, 57), kLuaStatic | kLuaVoid, kLuaInt, kLuaInt,
    /* int COUNTERget(int) */
    LUA_FUNCTION(103, 1, 58), kLuaStatic | kLuaInt, kLuaInt,
    /* const char *MDLgetInfoName() */
    LUA_FUNCTION(44, 0, 59), kLuaStatic | kLuaString,
    /* int MDLgetRamNo() */
    LUA_FUNCTION(45, 0, 60), kLuaStatic | kLuaInt,
    /* int MDLgetRecNo() */
    LUA_FUNCTION(14, 0, 61), kLuaStatic | kLuaInt,
    /* int MDLgetMHp() */
    LUA_FUNCTION(16, 0, 62), kLuaStatic | kLuaInt,
    /* int MDLgetHp() */
    LUA_FUNCTION(92, 0, 63), kLuaStatic | kLuaInt,
    /* const char *MDLgetPosStr(float, float, float) */
    LUA_FUNCTION(12, 3, 64), kLuaStatic | kLuaString, kLuaFloat, kLuaFloat, kLuaFloat,
    /* const char *MDLgetRotStr(float, float, float) */
    LUA_FUNCTION(39, 3, 65), kLuaStatic | kLuaString, kLuaFloat, kLuaFloat, kLuaFloat,
    /* void MDLaddHp(int) */
    LUA_FUNCTION(47, 1, 66), kLuaStatic | kLuaVoid, kLuaInt,
    /* void MDLsetSeq(const char *) */
    LUA_FUNCTION(7, 1, 67), kLuaStatic | kLuaVoid, kLuaString,
    /* void MDLsetSD(const char *, const char *) */
    LUA_FUNCTION(34, 2, 68), kLuaStatic | kLuaVoid, kLuaString, kLuaString,
    /* bool MDLisLive(const char *, int) */
    LUA_FUNCTION(2, 2, 69), kLuaStatic | kLuaBool, kLuaString, kLuaInt,
    /* int MDLgetBulletKind() */
    LUA_FUNCTION(81, 0, 70), kLuaStatic | kLuaInt,
    /* const char *MDLgetBulletName() */
    LUA_FUNCTION(37, 0, 71), kLuaStatic | kLuaString,
    /* int MDLgetBulletBoxNo() */
    LUA_FUNCTION(51, 0, 72), kLuaStatic | kLuaInt,
    /* void MDLdspDamage(int) */
    LUA_FUNCTION(77, 1, 73), kLuaStatic | kLuaVoid, kLuaInt,
    /* void MDLdspDamageP(int) */
    LUA_FUNCTION(11, 1, 74), kLuaStatic | kLuaVoid, kLuaInt,
    /* void MDLdspExp(int) */
    LUA_FUNCTION(100, 1, 75), kLuaStatic | kLuaVoid, kLuaInt,
    /* void MDLsetDMGTurn(int) */
    LUA_FUNCTION(22, 1, 76), kLuaStatic | kLuaVoid, kLuaInt,
    /* bool MDLisCallName(const char *) */
    LUA_FUNCTION(5, 1, 77), kLuaStatic | kLuaBool, kLuaString,
    /* void MDLsetWorldPosTarget(float, float, float) */
    LUA_FUNCTION(75, 3, 78), kLuaStatic | kLuaVoid, kLuaFloat, kLuaFloat, kLuaFloat,
    /* void MDLsetWorldPosTarget(const char *) */
    LUA_FUNCTION(75, 1, 79), kLuaStatic | kLuaVoid, kLuaString,
    /* float MDLgetKyoriSquare(float, float, float) */
    LUA_FUNCTION(74, 3, 80), kLuaStatic | kLuaFloat, kLuaFloat, kLuaFloat, kLuaFloat,
    /* bool MDLisSeqName(const char *) */
    LUA_FUNCTION(21, 1, 81), kLuaStatic | kLuaBool, kLuaString,
    /* bool MDLisStatus(const char *, int, const char *) */
    LUA_FUNCTION(70, 3, 82), kLuaStatic | kLuaBool, kLuaString, kLuaInt, kLuaString,
    /* bool BLTisPlayerBullet() */
    LUA_FUNCTION(4, 0, 83), kLuaStatic | kLuaBool,
    /* int BLTgetShootRamNo() */
    LUA_FUNCTION(29, 0, 84), kLuaStatic | kLuaInt,
    /* bool BLTisHitCheck() */
    LUA_FUNCTION(65, 0, 85), kLuaStatic | kLuaBool,
    /* int BLTgetDamageValue(bool) */
    LUA_FUNCTION(8, 1, 86), kLuaStatic | kLuaInt, kLuaBool,
    /* int BLTgetDamageRank(int, bool) */
    LUA_FUNCTION(19, 2, 87), kLuaStatic | kLuaInt, kLuaInt, kLuaBool,
    /* bool BLTisCritical() */
    LUA_FUNCTION(50, 0, 88), kLuaStatic | kLuaBool,
    /* int BLTgetStunTime(int, bool) */
    LUA_FUNCTION(43, 2, 89), kLuaStatic | kLuaInt, kLuaInt, kLuaBool,
    /* int BLTgetPoisonTime(const char *) */
    LUA_FUNCTION(69, 1, 90), kLuaStatic | kLuaInt, kLuaString,
    /* int BLTgetSleepTime() */
    LUA_FUNCTION(67, 0, 91), kLuaStatic | kLuaInt,
    /* int BLTgetBindTime() */
    LUA_FUNCTION(17, 0, 92), kLuaStatic | kLuaInt,
    /* int BLTgetAttackDownTime(const char *) */
    LUA_FUNCTION(107, 1, 93), kLuaStatic | kLuaInt, kLuaString,
    /* int BLTgetPowerDownTime(const char *) */
    LUA_FUNCTION(63, 1, 94), kLuaStatic | kLuaInt, kLuaString,
    /* void BLTcalcSkillUp(bool, bool) */
    LUA_FUNCTION(61, 2, 95), kLuaStatic | kLuaVoid, kLuaBool, kLuaBool,
    /* int BLTcalcEXPUp() */
    LUA_FUNCTION(60, 0, 96), kLuaStatic | kLuaInt,
    /* const char *BLTgetAttributeStr() */
    LUA_FUNCTION(59, 0, 97), kLuaStatic | kLuaString,
    /* bool BLPisHitCheck() */
    LUA_FUNCTION(55, 0, 98), kLuaStatic | kLuaBool,
    /* int BLPgetDamageValue() */
    LUA_FUNCTION(58, 0, 99), kLuaStatic | kLuaInt,
    /* const char *BLPgetAttackZokusei() */
    LUA_FUNCTION(53, 0, 100), kLuaStatic | kLuaString,
    /* int BLPgetDamageRank(int, int) */
    LUA_FUNCTION(52, 2, 101), kLuaStatic | kLuaInt, kLuaInt, kLuaInt,
    /* int BLPgetStunTime(int, int) */
    LUA_FUNCTION(48, 2, 102), kLuaStatic | kLuaInt, kLuaInt, kLuaInt,
    /* int BLPgetPoisonTime(const char *) */
    LUA_FUNCTION(24, 1, 103), kLuaStatic | kLuaInt, kLuaString,
    /* int BLPgetSleepTime() */
    LUA_FUNCTION(42, 0, 104), kLuaStatic | kLuaInt,
    /* int BLPgetBindTime() */
    LUA_FUNCTION(46, 0, 105), kLuaStatic | kLuaInt,
    /* int BLPgetAttackDownTime(const char *) */
    LUA_FUNCTION(6, 1, 106), kLuaStatic | kLuaInt, kLuaString,
    /* int BLPgetPowerDownTime(const char *) */
    LUA_FUNCTION(96, 1, 107), kLuaStatic | kLuaInt, kLuaString,
    /* int BLPcalcKoukaMagic() */
    LUA_FUNCTION(3, 0, 108), kLuaStatic | kLuaInt,
    /* int TXTgetCallNo() */
    LUA_FUNCTION(38, 0, 109), kLuaStatic | kLuaInt,
    /* int PLAYERgetPos() */
    LUA_FUNCTION(80, 0, 110), kLuaStatic | kLuaInt,
    /* const char *PLAYERgetDataStr(int, int, float) */
    LUA_FUNCTION(36, 3, 111), kLuaStatic | kLuaString, kLuaInt, kLuaInt, kLuaFloat,
    /* const char *PLAYERgetPosStr(int, float, float, float) */
    LUA_FUNCTION(35, 4, 112), kLuaStatic | kLuaString, kLuaInt, kLuaFloat, kLuaFloat, kLuaFloat,
    /* void LISsetDifficultMax(int) */
    LUA_FUNCTION(27, 1, 113), kLuaStatic | kLuaVoid, kLuaInt,
    /* void MsgBox(const char *, int) */
    LUA_FUNCTION(32, 2, 114), kLuaStatic | kLuaVoid, kLuaString, kLuaInt,
    /* void ShutDown() */
    LUA_FUNCTION(76, 0, 115), kLuaStatic | kLuaVoid,
    0
};

int LuaAPI_Dispatch(lua_State *L) {
    igLuaGlue::Method *method = (igLuaGlue::Method *)lua_touserdata(L, -1);
    igLuaGlue::Value *args;
    if (method->_numArgs) args = (igLuaGlue::Value *)lua_touserdata(L, -2); else args = 0;
    switch (method->_id) {
    case 0:
        lua_pushnumber(L, (unsigned int)SYSisJoinPlayer(args[0]._int)); return 1;
    case 1:
        method->_return.toLua(L, SYSgetPlayerName(args[0]._int)); return 1;
    case 2:
        lua_pushnumber(L, SYSgetPlayerNinzu()); return 1;
    case 3:
        method->_return.toLua(L, SYSgetWeaponName(args[0]._int, args[1]._int)); return 1;
    case 4:
        lua_pushnumber(L, (int)SYSgetRandom(args[0]._int)); return 1;
    case 5:
        lua_pushnumber(L, SYSgetDifficulty()); return 1;
    case 6:
        SYSsetDifficulty(args[0]._int); return 0;
    case 7:
        lua_pushnumber(L, SYSgetCameraMode()); return 1;
    case 8:
        lua_pushnumber(L, SYSgetLightMode()); return 1;
    case 9:
        lua_pushnumber(L, SYSgetArea()); return 1;
    case 10:
        lua_pushnumber(L, SYSgetCountry()); return 1;
    case 11:
        lua_pushnumber(L, SYSgetTarget()); return 1;
    case 12:
        lua_pushnumber(L, SYSgetIsPackOnly()); return 1;
    case 13:
        SYSsetGateStage(args[0]._string, args[1]._int); return 0;
    case 14:
        method->_return.toLua(L, SYSgetGateStageName()); return 1;
    case 15:
        lua_pushnumber(L, SYSgetGateStageNo()); return 1;
    case 16:
        lua_pushnumber(L, (unsigned int)SYSctlDeviceFolder(args[0]._string, args[1]._int, args[2]._string, args[3]._int, args[4]._int, args[5]._int)); return 1;
    case 17:
        lua_pushnumber(L, (unsigned int)SYSctlDiskFolder(args[0]._string, args[1]._int, args[2]._int, args[3]._int)); return 1;
    case 18:
        lua_pushnumber(L, (unsigned int)SYSctlFlagFolder(args[0]._string, args[1]._int)); return 1;
    case 19:
        lua_pushnumber(L, SYSgetPlayerLevel(args[0]._int)); return 1;
    case 20:
        lua_pushnumber(L, SYSgetPlayerDigimon(args[0]._int)); return 1;
    case 21:
        lua_pushnumber(L, (unsigned int)SYSisGetShinkaDigimon(args[0]._int, args[1]._int)); return 1;
    case 22:
        lua_pushnumber(L, SYSctlCardFolder(args[0]._string, args[1]._int)); return 1;
    case 23:
        lua_pushnumber(L, SYSctlBit(args[0]._string, args[1]._int, args[2]._int)); return 1;
    case 24:
        lua_pushnumber(L, SYSctlShinka(args[0]._string, args[1]._int, args[2]._int)); return 1;
    case 25:
        lua_pushnumber(L, SYSctlPlayer(args[0]._string, args[1]._string, args[2]._int, args[3]._int)); return 1;
    case 26:
        CFLclear(); return 0;
    case 27:
        CFLsetName(args[0]._string); return 0;
    case 28:
        method->_return.toLua(L, CFLgetFolderName()); return 1;
    case 29:
        sd_29(args[0]._string, args[1]._string, args[2]._int, args[3]._string, args[4]._string); return 0;
    case 30:
        sd_30(args[0]._string, args[1]._string, args[2]._int, args[3]._string); return 0;
    case 31:
        sd_31(args[0]._string, args[1]._string, args[2]._int, args[3]._string, args[4]._string, args[5]._long); return 0;
    case 32:
        sd_32(args[0]._string, args[1]._string, args[2]._int, args[3]._string, args[4]._long); return 0;
    case 33:
        lua_pushnumber(L, (unsigned int)MATisPlayer()); return 1;
    case 34:
        lua_pushnumber(L, (unsigned int)MATisAllPlayer()); return 1;
    case 35:
        lua_pushnumber(L, MATgetPlayerNo()); return 1;
    case 36:
        lua_pushnumber(L, (int)MATisRidePlayer(args[0]._int)); return 1;
    case 37:
        lua_pushnumber(L, (int)MATisRideOffPlayer(args[0]._int)); return 1;
    case 38:
        lua_pushnumber(L, MATgetPlayerMatStat(args[0]._int)); return 1;
    case 39:
        MATsetRun(args[0]._bool); return 0;
    case 40:
        DMsetSD_40(args[0]._string, args[1]._string, args[2]._int, args[3]._string, args[4]._string, args[5]._long); return 0;
    case 41:
        DMsetSD_41(args[0]._string, args[1]._string, args[2]._int, args[3]._string, args[4]._string); return 0;
    case 42:
        DMsetSD_42(args[0]._string, args[1]._string, args[2]._int, args[3]._string, args[4]._long); return 0;
    case 43:
        DMsetSD_43(args[0]._string, args[1]._string, args[2]._int, args[3]._string); return 0;
    case 44:
        DMchkSD_44(args[0]._string, args[1]._string, args[2]._int, args[3]._string, args[4]._string, args[5]._string); return 0;
    case 45:
        DMchkSD_45(args[0]._string, args[1]._string, args[2]._int, args[3]._string, args[4]._string); return 0;
    case 46:
        DMswtSD_46(args[0]._string, args[1]._string, args[2]._int, args[3]._string, args[4]._string); return 0;
    case 47:
        DMswtSD_47(args[0]._string, args[1]._string, args[2]._int, args[3]._string); return 0;
    case 48:
        DMswtEnd(); return 0;
    case 49:
        DMcase(args[0]._int); return 0;
    case 50:
        DMsetLua(args[0]._string); return 0;
    case 51:
        DMmsgBox(args[0]._string, args[1]._int); return 0;
    case 52:
        DMrun(); return 0;
    case 53:
        lua_pushnumber(L, DMgetCount()); return 1;
    case 54:
        lua_pushnumber(L, (unsigned int)FLGisOn(args[0]._int)); return 1;
    case 55:
        FLGset(args[0]._int, args[1]._bool); return 0;
    case 56:
        FLGflip(args[0]._int); return 0;
    case 57:
        COUNTERset(args[0]._int, args[1]._int); return 0;
    case 58:
        lua_pushnumber(L, COUNTERget(args[0]._int)); return 1;
    case 59:
        method->_return.toLua(L, MDLgetInfoName()); return 1;
    case 60:
        lua_pushnumber(L, MDLgetRamNo()); return 1;
    case 61:
        lua_pushnumber(L, MDLgetRecNo()); return 1;
    case 62:
        lua_pushnumber(L, MDLgetMHp()); return 1;
    case 63:
        lua_pushnumber(L, MDLgetHp()); return 1;
    case 64:
        method->_return.toLua(L, MDLgetPosStr(args[0]._float, args[1]._float, args[2]._float)); return 1;
    case 65:
        method->_return.toLua(L, MDLgetRotStr(args[0]._float, args[1]._float, args[2]._float)); return 1;
    case 66:
        MDLaddHp(args[0]._int); return 0;
    case 67:
        MDLsetSeq(args[0]._string); return 0;
    case 68:
        MDLsetSD(args[0]._string, args[1]._string); return 0;
    case 69:
        lua_pushnumber(L, (unsigned int)MDLisLive(args[0]._string, args[1]._int)); return 1;
    case 70:
        lua_pushnumber(L, MDLgetBulletKind()); return 1;
    case 71:
        method->_return.toLua(L, MDLgetBulletName()); return 1;
    case 72:
        lua_pushnumber(L, MDLgetBulletBoxNo()); return 1;
    case 73:
        MDLdspDamage(args[0]._int); return 0;
    case 74:
        MDLdspDamageP(args[0]._int); return 0;
    case 75:
        MDLdspExp(args[0]._int); return 0;
    case 76:
        MDLsetDMGTurn(args[0]._int); return 0;
    case 77:
        lua_pushnumber(L, (unsigned int)MDLisCallName(args[0]._string)); return 1;
    case 78:
        MDLsetWorldPosTarget_78(args[0]._float, args[1]._float, args[2]._float); return 0;
    case 79:
        MDLsetWorldPosTarget_79(args[0]._string); return 0;
    case 80:
        lua_pushnumber(L, MDLgetKyoriSquare(args[0]._float, args[1]._float, args[2]._float)); return 1;
    case 81:
        lua_pushnumber(L, (unsigned int)MDLisSeqName(args[0]._string)); return 1;
    case 82:
        lua_pushnumber(L, (unsigned int)MDLisStatus(args[0]._string, args[1]._int, args[2]._string)); return 1;
    case 83:
        lua_pushnumber(L, (unsigned int)BLTisPlayerBullet()); return 1;
    case 84:
        lua_pushnumber(L, BLTgetShootRamNo()); return 1;
    case 85:
        lua_pushnumber(L, (unsigned int)BLTisHitCheck()); return 1;
    case 86:
        lua_pushnumber(L, BLTgetDamageValue(args[0]._bool)); return 1;
    case 87:
        lua_pushnumber(L, BLTgetDamageRank(args[0]._int, args[1]._bool)); return 1;
    case 88:
        lua_pushnumber(L, (unsigned int)BLTisCritical()); return 1;
    case 89:
        lua_pushnumber(L, BLTgetStunTime(args[0]._int, args[1]._bool)); return 1;
    case 90:
        lua_pushnumber(L, BLTgetPoisonTime(args[0]._string)); return 1;
    case 91:
        lua_pushnumber(L, BLTgetSleepTime()); return 1;
    case 92:
        lua_pushnumber(L, BLTgetBindTime()); return 1;
    case 93:
        lua_pushnumber(L, BLTgetAttackDownTime(args[0]._string)); return 1;
    case 94:
        lua_pushnumber(L, BLTgetPowerDownTime(args[0]._string)); return 1;
    case 95:
        BLTcalcSkillUp(args[0]._bool, args[1]._bool); return 0;
    case 96:
        lua_pushnumber(L, BLTcalcEXPUp()); return 1;
    case 97:
        method->_return.toLua(L, BLTgetAttributeStr()); return 1;
    case 98:
        lua_pushnumber(L, (unsigned int)BLPisHitCheck()); return 1;
    case 99:
        lua_pushnumber(L, BLPgetDamageValue()); return 1;
    case 100:
        method->_return.toLua(L, BLPgetAttackZokusei()); return 1;
    case 101:
        lua_pushnumber(L, BLPgetDamageRank(args[0]._int, args[1]._int)); return 1;
    case 102:
        lua_pushnumber(L, BLPgetStunTime(args[0]._int, args[1]._int)); return 1;
    case 103:
        lua_pushnumber(L, BLPgetPoisonTime(args[0]._string)); return 1;
    case 104:
        lua_pushnumber(L, BLPgetSleepTime()); return 1;
    case 105:
        lua_pushnumber(L, BLPgetBindTime()); return 1;
    case 106:
        lua_pushnumber(L, BLPgetAttackDownTime(args[0]._string)); return 1;
    case 107:
        lua_pushnumber(L, BLPgetPowerDownTime(args[0]._string)); return 1;
    case 108:
        lua_pushnumber(L, BLPcalcKoukaMagic()); return 1;
    case 109:
        lua_pushnumber(L, TXTgetCallNo()); return 1;
    case 110:
        lua_pushnumber(L, PLAYERgetPos()); return 1;
    case 111:
        method->_return.toLua(L, PLAYERgetDataStr(args[0]._int, args[1]._int, args[2]._float)); return 1;
    case 112:
        method->_return.toLua(L, PLAYERgetPosStr(args[0]._int, args[1]._float, args[2]._float, args[3]._float)); return 1;
    case 113:
        LISsetDifficultMax(args[0]._int); return 0;
    case 114:
        MsgBox(args[0]._string, args[1]._int); return 0;
    case 115:
        ShutDown(); return 0;
    default:
        igLuaState::reportError("Can't find method %s::%s", method->_class._name, method->_name);
        return 0;
    }
}

namespace Gap {
namespace Bec {

beLuaWrapper::beLuaWrapper() : Class("be", "igInfoManager") {
}
}
}

/* The start-up hook's factory for the `be` class. */
igLuaGlue::Class *beLuaWrapper_Create(void) {
    be::arkRegister();
    return new (igLuaGlue::_MemPool) Gap::Bec::beLuaWrapper;
}

Gap::BecLuaWrapper::BecLuaWrapper() : Class("Bec", 0) {
}

/* The start-up hook's factory for the `Bec` class. */
igLuaGlue::Class *BecLuaWrapper_Create(void) {
    return new (igLuaGlue::_MemPool) Gap::BecLuaWrapper;
}

/* The glue creates the `be` and `Bec` classes when it starts. */
static igLuaGlue::Registrar beLuaRegistrar(beLuaWrapper_Create);
static igLuaGlue::Registrar BecLuaRegistrar(BecLuaWrapper_Create);

/* The managers be::begin finds, then the model, hit and damage state the queries below read. */
beSystem *g_beSystem;
beMessenger *g_beMessenger;
beMatCtrl *g_matCtrl;
beDemoManager *g_beDemoManager;
be *g_be;
beBaseInfoRam *g_mdlEntity;
int g_mdlRamNo;
igMatrix44f *g_mdlMatrix;
int g_mdlMaxHp;
int g_mdlHp;
int g_mdlRecNo;
const char *g_mdlInfoName;
int g_mdlBulletKind;
int g_mdlBulletBoxNo;
const char *g_hitterInfoName;
int g_bltShootRamNo;
int g_hitterRecNo;
unsigned char g_mdlDmgTurn[4];
const char *g_mdlCallName;
float *g_mdlWorldPosTarget;
int g_txtCallNo;
char g_mdlPosStrBuffer[64];
char g_mdlRotStrBuffer[64];
char g_playerDataStrBuffer[64];
char g_playerPosStrBuffer[64];
int g_damageResult;
int g_attackZokusei;
int g_damageFlag;

/* The game's per-library class registration; this file registers no reflected class. */
void LuaAPI_RegisterClasses(void)
{
}

namespace Gap {
namespace Bec {

void beLuaWrapper::registerMethods() {
    igLuaGlue::Method::createMethods(*this, 0, LuaAPI_Dispatch, g_luaApiFunctionNames,
                                     LUA_API_FUNCTION_COUNT, g_luaApiFunctionCodes);
}

/* A manager that wants a turn in every frame asks the insight for it here, and gives it back in the second function. be has nothing
 * to do in a frame: it only answers the scripts. */
void be::registerToInsight()
{
}

void be::unRegisterFromInsight()
{
}

/* Finds the managers the script functions talk to and records itself as the game's be. */
void be::begin() {
    g_beSystem = (beSystem *)_insight->getManagerByType(beSystem::getClassMeta());
    g_beMessenger = (beMessenger *)_insight->getManagerByType(beMessenger::getClassMeta());
    g_matCtrl = (beMatCtrl *)_insight->getManagerByType(beMatCtrl::getClassMeta());
    beDemoManager *demoManager = (beDemoManager *)_insight->getManagerByType(beDemoManager::getClassMeta());
    g_be = this;
    g_beDemoManager = demoManager;
}

void be::end()
{
}

/* Keeps no info the insight core offers. */
bool be::appendInfo(igInfo *info) {
    return 0;
}

/* Empties the be's string list. */
void be::removeAllInfos() {
    g_be->_stringRefList->removeAll();
    g_be->_stringRefList->setCapacity(0);
}

void be::update()
{
}
}
}

/* Asks GAMERAM for a property record: the shared one (PLAYER_SLOT_COMMON) or a player's. */
const char *g_getRecordCommands[5] = {"GETCOMMON", "GETPLAYER1", "GETPLAYER2", "GETPLAYER3", "GETPLAYER4"};

beDataObjList *bePlayer_GetStruct(int slot) {
    g_beMessenger->sendNamed("GAMERAM", 0, 0, g_getRecordCommands[slot]);
    return (beDataObjList *)g_beMessenger->getObject(0);
}

bool SYSisJoinPlayer(int playerIndex) {
    return bePlayer_GetStruct(playerIndex + 1)->searchBool("ISUSE")->_data;
}

const char *SYSgetPlayerName(int playerIndex) {
    return bePlayer_GetStruct(playerIndex + 1)->searchString("DIGIMONNAME")->_data;
}

/* The name of a player's power-socket weapon, or 0 past the end of the list. */
const char *SYSgetWeaponName(int playerIndex, int slot) {
    igStringRefList *list = bePlayer_GetStruct(playerIndex + 1)->searchStringList("POWERSOCKETNAME")->_data;
    if (list->getCount() <= slot) {
        return 0;
    }
    return list->get(slot);
}

/* NINZU: "number of people", the joined-player count. */
int SYSgetPlayerNinzu(void) {
    return bePlayer_GetStruct(PLAYER_SLOT_COMMON)->searchInt("NINZU")->_data;
}

int SYSgetDifficulty(void) {
    return bePlayer_GetStruct(PLAYER_SLOT_COMMON)->searchInt("DIFFICULTY")->_data;
}

void SYSsetDifficulty(int difficulty) {
    bePlayer_GetStruct(PLAYER_SLOT_COMMON)->searchInt("DIFFICULTY")->_data = difficulty;
}

/* The record the players share. */
static inline beDataObjList *commonRecord()
{
    g_beMessenger->sendGroup("GAMERAM", "GETCOMMON");
    return (beDataObjList *)g_beMessenger->getObject(0);
}

int SYSgetCameraMode(void) {
    return commonRecord()->searchInt("CAMERAMODE")->_data;
}

int SYSgetLightMode(void) {
    return commonRecord()->searchInt("LIGHTMODE")->_data;
}

int SYSgetArea(void)
{
    return Gap::Bec::g_area;
}

int SYSgetCountry(void)
{
    return Gap::Bec::g_country;
}

/* Which console the game runs on; the PS2 is 1. Two scripts ask for 3, and explain the buttons with another message there. */
int SYSgetTarget(void)
{
    return 1;
}

int SYSgetIsPackOnly(void)
{
    return 1;
}

/* The game's only random-number entry point: getNumber() % range. */
unsigned int SYSgetRandom(unsigned int range) {
    return g_beSystem->_random->getNumber() % range;
}

/* Records the gate stage; a null name stores the empty string. */
void SYSsetGateStage(const char *stageName, int stageNo) {
    beDataObjList *common = commonRecord();
    common->searchInt("GATESTAGENO")->_data = stageNo;
    if (stageName == 0) {
        common->searchString("GATESTAGENAME")->setData("");
        return;
    }
    common->searchString("GATESTAGENAME")->setData(stageName);
}

const char *SYSgetGateStageName(void) {
    return commonRecord()->searchString("GATESTAGENAME")->_data;
}

int SYSgetGateStageNo(void) {
    return commonRecord()->searchInt("GATESTAGENO")->_data;
}

/* The four functions below ask the game RAM for something a player owns or change it (message CTRLITEM): devices, disks, key items and
 * bits. The commands are SET, CLR, IS, ISMAX, ISEQUIP, GET and ADD; not every kind knows all. The message always has the same form: the
 * kind, the command, an item database (devices only), then the player, the item, a device's upgrade, and a device's pockets or an
 * amount. A request for bits has its amount in the item's place; what a kind does not use is 0. */
bool SYSctlDeviceFolder(const char *command, int playerIndex, const char *database, int itemNo, int upgrade, int pockets) {
    g_beMessenger->selectGroup("GAMERAM");
    g_beMessenger->appendString("DEVICE");
    g_beMessenger->appendString(command);
    g_beMessenger->appendString(database);
    g_beMessenger->appendInt(playerIndex);
    g_beMessenger->appendInt(itemNo);
    g_beMessenger->appendInt(upgrade);
    g_beMessenger->appendInt(pockets);
    g_beMessenger->dispatchSelected("CTRLITEM");
    return g_beMessenger->getBool(0);
}

bool SYSctlDiskFolder(const char *command, int playerIndex, int diskNo, int amount) {
    g_beMessenger->selectGroup("GAMERAM");
    g_beMessenger->appendString("DISK");
    g_beMessenger->appendString(command);
    g_beMessenger->appendString("");
    g_beMessenger->appendInt(playerIndex);
    g_beMessenger->appendInt(diskNo);
    g_beMessenger->appendInt(0);
    g_beMessenger->appendInt(amount);
    g_beMessenger->dispatchSelected("CTRLITEM");
    return g_beMessenger->getBool(0);
}

/* For scripts: one of the twelve key items, which the party has or has not. `command` is "SET", "CLR" or "IS"; the answer is
 * whether it could be done, or for IS whether they have it. The empty string and the zeros stand for the item's table, the
 * player and the values that CTRLITEM needs for other folders only. */
bool SYSctlFlagFolder(const char *command, int keyItemNo) {
    g_beMessenger->selectGroup("GAMERAM");
    g_beMessenger->appendString("FLAG");
    g_beMessenger->appendString(command);
    g_beMessenger->appendString("");
    g_beMessenger->appendInt(0);
    g_beMessenger->appendInt(keyItemNo);
    g_beMessenger->appendInt(0);
    g_beMessenger->appendInt(0);
    g_beMessenger->dispatchSelected("CTRLITEM");
    return g_beMessenger->getBool(0);
}

/* For scripts: a player's bits, the money. `command` is "SET", "ADD" (a negative amount takes some away) or "GET"; only GET has
 * an answer, the bits the player has. */
int SYSctlBit(const char *command, int playerIndex, int amount) {
    g_beMessenger->selectGroup("GAMERAM");
    g_beMessenger->appendString("BIT");
    g_beMessenger->appendString(command);
    g_beMessenger->appendString("");
    g_beMessenger->appendInt(playerIndex);
    g_beMessenger->appendInt(amount);
    g_beMessenger->appendInt(0);
    g_beMessenger->appendInt(0);
    g_beMessenger->dispatchSelected("CTRLITEM");
    return g_beMessenger->getInt(0);
}

int SYSgetPlayerLevel(int playerIndex) {
    return bePlayer_GetStruct(playerIndex + 1)->searchInt("LEVEL")->_data;
}

int SYSgetPlayerDigimon(int playerIndex) {
    return bePlayer_GetStruct(playerIndex + 1)->searchInt("DIGIMONNO")->_data;
}

/* SHINKA: "evolution". Whether the player has obtained the species (BASE_ISUSE). */
bool SYSisGetShinkaDigimon(int playerIndex, int species)
{
    igBoolList *obtained = bePlayer_GetStruct(playerIndex + 1)->searchBoolList("BASE_ISUSE")->_data;
    return obtained->get(species);
}

/* The first player's card list: KAZU counts the cards held, SET and CLR take or give back the
 * card at `index` and report whether it changed. */
int SYSctlCardFolder(const char *command, int index) {
    igBoolList *cards = bePlayer_GetStruct(PLAYER_SLOT_FIRST)->searchBoolList("CARDLIST")->_data;
    if (strcmp(command, "KAZU") == 0) {
        int count = cards->getCount();
        int total = 0;
        for (int i = 0; i < count; i++) {
            if (cards->get(i) == true) total++;
        }
        return total;
    }
    if (strcmp(command, "SET") == 0) {
        if (cards->get(index)) return 0;
        cards->set(index, true);
        return 1;
    }
    if (strcmp(command, "CLR") == 0) {
        if (!cards->get(index)) return 0;
        cards->set(index, false);
        return 1;
    }
    return 0;
}

/* A player's evolution species: GETEXP and GETLEVEL read its experience and level (-1 when not
 * obtained), SETSHINKA marks it obtained and reports whether it was new. */
int SYSctlShinka(const char *command, int playerIndex, int species) {
    int result;
    bool obtained = bePlayer_GetStruct(playerIndex + 1)->searchBoolList("BASE_ISUSE")->_data->get(species);
    if (strcmp(command, "GETEXP") == 0) {
        if (obtained) result = bePlayer_GetStruct(playerIndex + 1)->searchIntList("BASE_EXP")->_data->get(species);
        else result = -1;
    } else if (strcmp(command, "GETLEVEL") == 0) {
        if (obtained) result = bePlayer_GetStruct(playerIndex + 1)->searchIntList("BASE_LEVEL")->_data->get(species);
        else result = -1;
    } else if (strcmp(command, "SETSHINKA") == 0) {
        if (obtained) result = 0;
        else {
            igBoolList *obtainedList = bePlayer_GetStruct(playerIndex + 1)->searchBoolList("BASE_ISUSE")->_data;
            obtainedList->set(species, true);
            result = 1;
        }
    } else result = 0;
    return result;
}

/* GAMERAM CTRLPLAYER request: a property, a command, a player and a value. */
int SYSctlPlayer(const char *property, const char *command, int playerIndex, int value) {
    g_beMessenger->selectGroup("GAMERAM");
    g_beMessenger->appendString(property);
    g_beMessenger->appendString(command);
    g_beMessenger->appendInt(playerIndex);
    g_beMessenger->appendInt(value);
    g_beMessenger->dispatchSelected("CTRLPLAYER");
    return g_beMessenger->getInt(0);
}

/* CFL: the system's list of files read for the stage. */
void CFLclear(void) {
    g_beSystem->_readFileList->removeAll();
    g_beSystem->_readFileList->setCapacity(0);
}

/* Adds a name to the read-file list unless it is already there. */
void CFLsetName(const char *name) {
    igStringRefList *list;
    int count;
    bool found = false;
    list = g_beSystem->_readFileList;
    count = list->getCount();
    for (int i = 0; i < count; i++) {
        igStringRef entry = list->get(i);
        if (strcmp(entry, name) == 0) {
            found = true;
            break;
        }
    }
    if (found == false) list->append(name);
}

const char *CFLgetFolderName(void) {
    return g_beSystem->_stageName;
}

/* Appends sd's argument string to the selected message. The string is '/'-separated; a part of
 * the form X<...> is a typed value (I<int>, L<long>, V<vector>, F<float>), any other part a
 * string. */
void Lua_sd_OptionalArg(const char *args) {
    char *parts[12];
    char buffer[1024];
    igVec3f parsed;
    float floatValue;
    char *out;
    char *part;
    int character;
    int intValue;
    bool negative;
    int k;
    long long longValue;
    int partCount;
    int i;
    igStringObj *text;
    char **cursor;
    char *in;

    if (*args != 0) {
        in = (char *)args;
        if (strlen(in) > sizeof(buffer)) {
            in[sizeof(buffer) - 1] = 0;
        }
        /* A bug of the original: nothing keeps the parts within the 12 there is room for, and a text of exactly 1024 characters ends past the
         * buffer. */
        partCount = 0;
        out = buffer;
        parts[partCount++] = out;
        cursor = &parts[0];
        for (;;) {
            character = *in;
            if (character == 0) {
                *out = 0;
                break;
            }
            if (character == '/') {
                *out = 0;
                in++;
                out++;
                parts[partCount++] = out;
            } else {
                *out = character;
                in++;
                out++;
            }
        }
        for (i = 0; i < partCount; i++, cursor++) {
                part = *cursor;
                if (part[1] != '<') {  /* A bug of the original: for an empty last part this reads past its end. */
                    g_beMessenger->appendString(part);
                } else {
                    switch (part[0]) {
                    case 'I':
                        intValue = 0;
                        negative = false;
                        k = 2;
                        if (part[2] == '-') {
                            negative = true;
                            k++;
                        }
                        while (part[k] != '>') {
                            intValue *= 10;
                            intValue += part[k] - '0';
                            k++;
                        }
                        if (negative) intValue = -intValue;
                        g_beMessenger->appendInt(intValue);
                        break;
                    case 'L':
                        longValue = 0;
                        k = 2;
                        while (part[k] != '>') {
                            longValue *= 10;
                            longValue += part[k] - '0';
                            k++;
                        }
                        g_beMessenger->appendLong(longValue);
                        break;
                    case 'V':
                        igConvertString(part + 1, parsed);
                        g_beMessenger->appendVec3(igVec3f(parsed));
                        break;
                    case 'F':
                        text = g_beSystem->_globalStrObj.p;
                        text->set(part + 2);
                        text->removeSub(text->getLength() - 1, 1);
                        text->asFloat(floatValue);
                        g_beMessenger->appendFloat(floatValue);
                        break;
                    default:
                        break;
                    }
                }
        }
    }
}

/* sd: send a message to the receivers a group, info name and ram number select, with an
 * optional argument string (Lua_sd_OptionalArg) and, for the delayed forms, a delay. */
void sd_29(const char *group, const char *infoName, int ramNo, const char *message, const char *args) {
    g_beMessenger->selectReceivers(group, infoName, ramNo);
    if (args != 0) {
        Lua_sd_OptionalArg(args);
    }
    g_beMessenger->dispatchSelected(message);
}

void sd_30(const char *group, const char *infoName, int ramNo, const char *message) {
    g_beMessenger->sendNamed(group, infoName, ramNo, message);
}

void sd_31(const char *group, const char *infoName, int ramNo, const char *message, const char *args, long long delay) {
    g_beMessenger->prepareDelayedSelection(group, infoName, ramNo);
    if (args != 0) {
        Lua_sd_OptionalArg(args);
    }
    g_beMessenger->enqueueSelected(message, delay);
}

void sd_32(const char *group, const char *infoName, int ramNo, const char *message, long long delay) {
    g_beMessenger->sendDelayedNamed(group, infoName, ramNo, message, delay);
}

bool MATisPlayer(void) { return g_matCtrl->isPlayer(); }

bool MATisAllPlayer(void) { return g_matCtrl->isAllPlayer(); }

int MATgetPlayerNo(void) { return g_matCtrl->getPlayerNo(); }

bool MATisRidePlayer(int player) { return g_matCtrl->isRidePlayer(player); }

bool MATisRideOffPlayer(int player) { return g_matCtrl->isRideOffPlayer(player); }

int MATgetPlayerMatStat(int player) { return g_matCtrl->getPlayerMatStat(player); }

void MATsetRun(bool run) { g_matCtrl->setRun(run); }

/* DM: queue messages on the demo manager's build data; DMrun hands the queue over to play. */
void DMsetSD_40(const char *group, const char *infoName, int ramNo, const char *message, const char *param, long long sendTime) {
    g_beDemoManager->addKeepMes(DEMO_MES_SEND, group, infoName, ramNo, message, param, sendTime);
}

void DMsetSD_41(const char *group, const char *infoName, int ramNo, const char *message, const char *param) {
    g_beDemoManager->addKeepMes(DEMO_MES_SEND, group, infoName, ramNo, message, param, 0);
}

void DMsetSD_42(const char *group, const char *infoName, int ramNo, const char *message, long long sendTime) {
    g_beDemoManager->addKeepMes(DEMO_MES_SEND, group, infoName, ramNo, message, 0, sendTime);
}

void DMsetSD_43(const char *group, const char *infoName, int ramNo, const char *message)
{
    g_beDemoManager->addKeepMes(DEMO_MES_SEND, group, infoName, ramNo, message, 0, 0);
}

/* A wait: the message is sent again every update while its bool reply meets the condition ("!=0" and
 * "==1" wait out a true reply, "==0" and "!=1" a false one). */
void DMchkSD_44(const char *group, const char *infoName, int ramNo, const char *message, const char *param, const char *condition) {
    if (strcmp("!=0", condition) == 0 || strcmp("==1", condition) == 0) {
        g_beDemoManager->addKeepMes(DEMO_MES_SEND_UNTIL_FALSE, group, infoName, ramNo, message, param, 0);
    } else if (strcmp("==0", condition) == 0 || strcmp("!=1", condition) == 0) {
        g_beDemoManager->addKeepMes(DEMO_MES_SEND_UNTIL_TRUE, group, infoName, ramNo, message, param, 0);
    }
}

void DMchkSD_45(const char *group, const char *infoName, int ramNo, const char *message, const char *condition) {
    if (strcmp("!=0", condition) == 0 || strcmp("==1", condition) == 0) {
        g_beDemoManager->addKeepMes(DEMO_MES_SEND_UNTIL_FALSE, group, infoName, ramNo, message, 0, 0);
    } else if (strcmp("==0", condition) == 0 || strcmp("!=1", condition) == 0) {
        g_beDemoManager->addKeepMes(DEMO_MES_SEND_UNTIL_TRUE, group, infoName, ramNo, message, 0, 0);
    }
}

void DMsetLua(const char *chunk)
{
    g_beDemoManager->setLua(chunk);
}

void DMmsgBox(const char *text, int ramNo) {
    g_beDemoManager->msgBox(text, ramNo);
}

void DMswtSD_46(const char *group, const char *infoName, int ramNo, const char *message, const char *param) {
    g_beDemoManager->switchSD(group, infoName, ramNo, message, param);
}

void DMswtSD_47(const char *group, const char *infoName, int ramNo, const char *message) {
    g_beDemoManager->switchSD(group, infoName, ramNo, message, 0);
}

void DMswtEnd(void)
{
    g_beDemoManager->switchEnd();
}

void DMcase(int ramNo)
{
    g_beDemoManager->Case(ramNo);
}

void DMrun(void)
{
    g_beDemoManager->run();
}

/* The number of queued demos; with none queued, -1 while the SUBWND window runs, else 0. */
int DMgetCount(void) {
    int count = g_beDemoManager->_activeDataList->getCount();
    if (count != 0) { return count; }
    g_beMessenger->sendNamed("SUBWND", 0, 0, "ISRUN");
    if (g_beMessenger->getBoolCount() == 0) { return 0; }
    count = g_beMessenger->getBool(0) != 0;
    return -count;
}

/* The same record, asked for the way the FLG and COUNTER functions do. */
static inline beDataObjList *flagRecord()
{
    g_beMessenger->sendNamed("GAMERAM", 0, 0, "GETCOMMON");
    return (beDataObjList *)g_beMessenger->getObject(0);
}

/* FLG / COUNTER: the shared record's FLAG bool list and COUNTER int list. */
bool FLGisOn(int flagNo) {
    beDataObjList *common = flagRecord();
    if (flagNo == FLAG_PLAYERS_JOINED) {
        return SYSgetPlayerNinzu() != 0;
    }
    igBoolList *flags = common->searchBoolList("FLAG")->_data;
    return flags->get(flagNo);
}

void FLGset(int flagNo, bool on) {
    igBoolList *flags = flagRecord()->searchBoolList("FLAG")->_data;
    flags->set(flagNo, on);
}

void FLGflip(int flagNo) {
    beDataObjList *common = flagRecord();
    if (common->searchBoolList("FLAG")->_data->get(flagNo)) {
        common->searchBoolList("FLAG")->_data->set(flagNo, false);
    } else {
        common->searchBoolList("FLAG")->_data->set(flagNo, true);
    }
}

void COUNTERset(int counterNo, int value) {
    flagRecord()->searchIntList("COUNTER")->_data.p->set(counterNo, value);
}

int COUNTERget(int counterNo)
{
    return flagRecord()->searchIntList("COUNTER")->_data->get(counterNo);
}

/* The model whose script is running, as beModelCtrl::callLua noted it: its row among the models of its name, and that name. */
int MDLgetRamNo(void)
{
    return g_mdlRamNo;
}

const char *MDLgetInfoName(void)
{
    return g_mdlInfoName;
}

/* The model's position moved by a local offset, as "V<x,y,z>". */
char *MDLgetPosStr(float x, float y, float z) {
    igVec3f offset;
    igVec3f position;

    igMatrix44f matrix;
    matrix = *g_mdlMatrix;
    offset[0] = x;
    offset[1] = y;
    offset[2] = z;
    matrix.preTranslation(offset);
    matrix.getTranslation(position);
    sprintf(g_mdlPosStrBuffer, "V<%f,%f,%f>", position[0], position[1], position[2]);
    return g_mdlPosStrBuffer;
}

/* A rotation as "V<x,y,z>": `y` turned by the model's heading, in degrees. */
char *MDLgetRotStr(float x, float y, float z) {
    igVec3f forward;
    igMatrix44f matrix;
    matrix = *g_mdlMatrix;
    forward.transformVector(g_vec3ZAxis, matrix);
    float heading = atan2f(forward[0], forward[2]);
    sprintf(g_mdlRotStrBuffer, "V<%f,%f,%f>", x, IG_DEGREES_PER_RADIAN * heading + y, z);
    return g_mdlRotStrBuffer;
}

int MDLgetMHp(void)
{
    return g_mdlMaxHp;
}

int MDLgetHp(void)
{
    return g_mdlHp;
}

void MDLaddHp(int amount) {
    g_mdlHp += amount;
    if (g_mdlHp < 0) {
        g_mdlHp = 0;
    }
}

void MDLsetSeq(const char *sequence)
{
    g_beMessenger->sendNamed("MODELCTRL", g_mdlInfoName, g_mdlRamNo, sequence);
}

/* Sends a message to the model whose script is running, with its arguments written in a text as sd_29 reads it: "I<3>/F<0.5>". */
void MDLsetSD(const char *message, const char *args)
{
    sd_29("MODELCTRL", g_mdlInfoName, g_mdlRamNo, message, args);
}

/* Whether any of the named models still runs. */
bool MDLisLive(const char *infoName, int ramNo) {
    g_beMessenger->sendNamed("MODELCTRL", infoName, ramNo, "ISRUN");
    int count = g_beMessenger->getBoolCount();
    bool live = false;
    for (int i = 0; i < count; i++) {
        if (g_beMessenger->getBool(i)) {
            live = true;
            break;
        }
    }
    return live;
}

int MDLgetBulletKind(void)
{
    return g_mdlBulletKind;
}

const char *g_bulletKindNames[9] = {"PCWA", "PCCA", "PCSA", "PCMA", "PCBA", "PCTK", "ENAT", "PCMK", "ENSP"};

const char *MDLgetBulletName(void) {
    return g_bulletKindNames[g_mdlBulletKind / BULLET_KIND_GROUP_SIZE - 1];
}

int MDLgetBulletBoxNo(void)
{
    return g_mdlBulletBoxNo;
}

FloatingNumberStyleData g_floatingNumberStyles[5] = {
    {"i_dmgnum", "dmgnm0", {"SQ_DMGNM01", "SQ_DMGNM02", "SQ_DMGNM03", "SQ_DMGNM04", "SQ_DMGNM05"}},
    {"i_expnum", "expnm0", {"SQ_EXPNM01", "SQ_EXPNM02", "SQ_EXPNM03", "SQ_EXPNM04", "SQ_EXPNM04"}},
    {"i_healnum", "healnm0", {"SQ_HEALNM01", "SQ_HEALNM02", "SQ_HEALNM03", "SQ_HEALNM04", "SQ_HEALNM05"}},
    {"i_pcdmgnum", "dmgnm1", {"SQ_DMGNM01", "SQ_DMGNM02", "SQ_DMGNM03", "SQ_DMGNM04", "SQ_DMGNM05"}},
    {"i_bitnum", "bitnum0", {"SQ_BITNM01", "SQ_BITNM02", "SQ_BITNM03", "SQ_BITNM04", "SQ_BITNM04"}},
};

/* Pops a number up at the model: a free floating-number model plays the sequence for the digit
 * count at the model's position, and its number control shows the value (capped at 99999). */
void FloatingNumber_Spawn(int value, int style) {
    const char *modelInfoName = g_floatingNumberStyles[style].modelInfoName;
    const char *numberInfoName = g_floatingNumberStyles[style].numberInfoName;
    g_beMessenger->sendNamed("MODELCTRL", modelInfoName, ANY_RAM, "FIND_SPACE");
    if (g_beMessenger->getObjectCount() != 0) {
        beBaseInfoRam *number = (beBaseInfoRam *)g_beMessenger->getObject(0);
        int digits;
        if (value < 10) digits = 0;
        else if (value < 100) digits = 1;
        else if (value < 1000) digits = 2;
        else if (value < 10000) digits = 3;
        else if (value < 100000) digits = 4;
        else { digits = 4; value = 99999; }
        const char *sequence = g_floatingNumberStyles[style].digitSequences[digits];
        g_beMessenger->selectReceivers("MODELCTRL", modelInfoName, number->_ramNo);
        g_beMessenger->appendString(sequence);
        igVec3f position;
        g_mdlMatrix->getTranslation(position);
        g_beMessenger->appendVec3(igVec3f(position));
        g_beMessenger->dispatchSelected("GENERATE");
        g_beMessenger->selectReceivers("NUMBERCTRL", numberInfoName, number->_ramNo);
        g_beMessenger->appendInt(value);
        g_beMessenger->dispatchSelected("SETVALUE");
    }
}

void MDLdspDamage(int damage)
{
    FloatingNumber_Spawn(damage, FLOATING_NUMBER_DAMAGE);
}

void MDLdspDamageP(int damage)
{
    FloatingNumber_Spawn(damage, FLOATING_NUMBER_PLAYER_DAMAGE);
}

void MDLdspExp(int exp)
{
    FloatingNumber_Spawn(exp, FLOATING_NUMBER_EXP);
}

/* Whether a model that was hit turns towards the hit when its script is through. callLua switches it on, and the scripts only ever
 * switch it off. */
void MDLsetDMGTurn(int isOn) {
    g_mdlDmgTurn[0] = isOn == 1;
}

static inline bool isZero(int value) { return value == 0; }

/* Whether the model was called by `name`; with no call name, whether `name` is null. */
bool MDLisCallName(const char *name) {
    const char *callName = g_mdlCallName;
    if (callName == 0) return name == 0;
    return isZero(strcmp(callName, name));
}

void MDLsetWorldPosTarget_78(float x, float y, float z) {
    float *target = g_mdlWorldPosTarget;
    if (target != 0) {
        target[0] = x;
        target[1] = y;
        target[2] = z;
    }
}

/* The same from a "V<x,y,z>" string. */
void MDLsetWorldPosTarget_79(const char *text) {
    igVec3f parsed;
    float x, y, z;
    float *target;

    if (g_mdlWorldPosTarget != 0) {
        /* A bug of the original: the result is not tested, so parsed stays unset where the text does not match. */
        igConvertString(text, parsed, "V<%f,%f,%f>");
        x = parsed.vec[0]; z = parsed.vec[2]; y = parsed.vec[1];
        target = g_mdlWorldPosTarget;
        target[0] = x;
        target[1] = y;
        target[2] = z;
    }
}

/* KYORI: "distance". The squared distance from the model to a point. */
float MDLgetKyoriSquare(float x, float y, float z) {
    igVec3f position;
    g_mdlMatrix->getTranslation(position);
    float dy = position[1] - y;
    float dx = position[0] - x;
    float dz = position[2] - z;
    return dx * dx + dy * dy + dz * dz;
}

int MDLgetRecNo(void)
{
    return g_mdlRecNo;
}

/* Whether the model's current sequence is `sequence`; creates the model's data list if it has none. */
bool MDLisSeqName(const char *sequence) {
    beBaseInfoRam *model = g_mdlEntity;
    beModelCtrlInfoRamData *data = (beModelCtrlInfoRamData *)model->getData("ONE");
    return strcmp(data->_work->_seqCodeName, sequence) == 0;
}

/* Asks the named model whether it is in a status (CHECKSTATUS); false without exactly one reply. */
bool MDLisStatus(const char *infoName, int ramNo, const char *status) {
    g_beMessenger->selectReceivers("MODELCTRL", infoName, ramNo);
    g_beMessenger->appendString(status);
    g_beMessenger->dispatchSelected("CHECKSTATUS");
    if (g_beMessenger->getBoolCount() == 1) {
        return g_beMessenger->getBool(0);
    }
    return false;
}

int PLAYERgetPos(void) {
    g_beMessenger->sendGroup("PLAYERPOINT", "GETGENERATEPOS");
    return g_beMessenger->getInt(0);
}

/* A player point's position and heading, as "V<x,y,z>/V<0,heading,0>" with `yaw` added. */
char *PLAYERgetDataStr(int point, int index, float yaw) {
    float heading;
    igVec3f forward;
    igVec3f position;
    g_beMessenger->selectGroup("PLAYERPOINT");
    g_beMessenger->appendInt(point);
    g_beMessenger->appendInt(index);
    g_beMessenger->dispatchSelected("GETMATRIXDIRECT");
    igMatrix44f matrix = g_beMessenger->getMatrix(0);
    matrix.getTranslation(position);
    forward.transformVector(g_vec3ZAxis, matrix);
    heading = atan2f(forward[0], forward[2]);
    sprintf(g_playerDataStrBuffer, "V<%f,%f,%f>/V<0,%f,0>", position[0], position[1], position[2], IG_DEGREES_PER_RADIAN * heading + yaw);
    return g_playerDataStrBuffer;
}

/* A player model's position moved by a local offset, as "V<x,y,z>"; 0 when it has no matrix. */
char *PLAYERgetPosStr(int ramNo, float x, float y, float z) {
    igVec3f offset;
    igVec3f position;

    g_beMessenger->sendNamed("PLAYER", 0, ramNo, "GETMATRIX");
    if (g_beMessenger->getMatrixCount() != 0) {
        igMatrix44f matrix = g_beMessenger->getMatrix(0);
        offset[0] = x;
        offset[1] = y;
        offset[2] = z;
        matrix.preTranslation(offset);
        matrix.getTranslation(position);
        sprintf(g_playerPosStrBuffer, "V<%f,%f,%f>", position[0], position[1], position[2]);
        return g_playerPosStrBuffer;
    }
    return 0;
}

/* A message for the developers: the scripts call it where something is wrong, such as a text that does not exist. In this version it
 * shows nothing. */
void MsgBox(const char *, int)
{
}

/* Ends the game loop: no next stage. */
void ShutDown(void) {
    beSystem *system = g_beSystem;
    system->_isShutDown = true;
    system->_isStageLoop = false;
    system->_nextStage = 
0;
}

int TXTgetCallNo(void)
{
    return g_txtCallNo;
}

/* True below 1000, for 10000..59999 and for 80000..89999. The cached code is signed and not range-
 * checked, so a negative code also counts. */
bool BLTisPlayerBullet(void) {
    if (g_mdlBulletKind < BULLET_KIND_GROUP_SIZE) {
        if (g_mdlBulletKind < PLAYER_BULLET_WEAPON_END) {
            return true;
        }
    } else if (g_mdlBulletKind < PLAYER_BULLET_RANGE_A_END) {
        return true;
    } else if (g_mdlBulletKind >= PLAYER_BULLET_RANGE_B_BEGIN && g_mdlBulletKind < PLAYER_BULLET_RANGE_B_END) {
        return true;
    }
    return false;
}

/* In a script that runs because of a hit: the row of the model that fired the bullet. For a player's bullet that is his number. */
int BLTgetShootRamNo(void)
{
    return g_bltShootRamNo;
}

/* BLT: a player bullet hitting the cached model; BLP: an enemy bullet hitting the player. Each
 * asks FIGHTCALC through GAMERAM. */

/* Starts a question to FIGHTCALC; its arguments follow. */
static inline void askFight(const char *command)
{
    g_beMessenger->selectGroup("GAMERAM");
    g_beMessenger->appendString(command);
}

/* Asks it, and gives the answer's first number. */
static inline int fightAnswer()
{
    g_beMessenger->dispatchSelected("FIGHTCALC");
    return g_beMessenger->getInt(0);
}

/* The work of the enemy `infoName` names; null without a name or an answer. */
static inline igObject *enemyWork(const char *const &infoName, const int &ramNo)
{
    igObject *work = 0;
    if (infoName != 0) {
        g_beMessenger->sendNamed("ENEMY", infoName, ramNo, "GETPEBASEWORK");
        if (g_beMessenger->getObjectCount() != 0) {
            work = g_beMessenger->getObject(1);
        }
    }
    return work;
}

/* Whether the cached player attack hits (P2EISHITCHECK). When the model has an info name, the
 * named ENEMY's base work (GETPEBASEWORK reply, object 1) goes with it. */
bool BLTisHitCheck(void) {
    igObject *baseWork = enemyWork(g_mdlInfoName, g_mdlRamNo);
    askFight("P2EISHITCHECK");
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    g_beMessenger->appendObject(baseWork);
    g_beMessenger->dispatchSelected("FIGHTCALC");
    return g_beMessenger->getBool(0);
}

bool BLTisCritical(void) {
    askFight("P2EISCRITICAL");
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    g_beMessenger->dispatchSelected("FIGHTCALC");
    return g_beMessenger->getBool(0);
}

/* P2EDAMAGE with the script's critical flag. The reply's three integers (damage, attribute
 * index, rank flag) are cached for BLTgetDamageRank and BLTgetAttributeStr, and the damage is
 * returned. */
int BLTgetDamageValue(bool critical) {
    igObject *baseWork = enemyWork(g_mdlInfoName, g_mdlRamNo);
    askFight("P2EDAMAGE");
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    g_beMessenger->appendInt(critical);
    g_beMessenger->appendObject(baseWork);
    g_beMessenger->dispatchSelected("FIGHTCALC");
    g_damageResult = g_beMessenger->getInt(0);
    g_attackZokusei = g_beMessenger->getInt(1);
    g_damageFlag = g_beMessenger->getInt(2);
    return g_damageResult;
}

/* Damage rank 0..3 of the last BLTgetDamageValue result. `currentHp` is what the script passes
 * (BLTgetDamageRank(MDLgetHp(), ...)); a nonpositive value is rank 3. Otherwise the damage / max-
 * HP fraction picks rank 2 above one half, rank 1 above one quarter, else 0. A rank of 0 or 1 is
 * raised by one when the cached rank flag is 1 (rank 0 only), when the hit is critical, or for
 * attack groups 2 and 3. */
int BLTgetDamageRank(int currentHp, bool isCritical) {
    if (currentHp <= 0) {
        return 3;
    }
    int rank = 0;
    float damageFraction = (float)g_damageResult / (float)g_mdlMaxHp;
    if (!(damageFraction <= DAMAGE_RANK2_FRACTION)) {
        rank = 2;
    } else if (!(damageFraction <= DAMAGE_RANK1_FRACTION)) {
        rank = 1;
    }
    if (rank == 0 && g_damageFlag == 1) {
        return rank + 1;
    }
    if (rank == 0 || rank == 1) {
        if (isCritical) {
            return rank + 1;
        }
        int group = g_mdlBulletKind / BULLET_KIND_GROUP_SIZE;
        if (group == BULLET_KIND_RANK_BONUS_GROUP_A || group == BULLET_KIND_RANK_BONUS_GROUP_B) {
            rank += 1;
        }
    }
    return rank;
}

const char *g_attributeNames[5] = {"common", "fire", "ice", "thunder", "dark"};

/* Name of the cached damage attribute; none (-1) and any index of 4 or more give "common". Scripts build
 * the "SQ_LDMG/<attribute>" sequence label from it. */
const char *BLTgetAttributeStr(void)
{
    if (g_attackZokusei >= 4)
        return g_attributeNames[0];
    return g_attributeNames[g_attackZokusei + 1];
}

int BLTgetStunTime(int damage, bool isCritical) {
    askFight("P2ESTUNTIME");
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    g_beMessenger->appendInt(g_mdlMaxHp);
    g_beMessenger->appendInt(damage);
    g_beMessenger->appendInt(isCritical);
    return fightAnswer();
}

/* The five BLTget*Time helpers share one shape: only a technique attack (group 4) of the matching
 * sub-kind carries the status effect; otherwise 0 without messaging. Then the matching P2E*TIME
 * command is sent to FIGHTCALC with the cached arguments and its first integer is the duration.
 * Poison, attack-down and power-down also pass the script's `effectKey` string. */

int BLTgetPoisonTime(const char *effectKey) {
    if (g_mdlBulletKind / BULLET_KIND_GROUP_SIZE != BULLET_KIND_TECHNIQUE_GROUP) {
        return 0;
    }
    if (g_mdlBulletKind % BULLET_KIND_GROUP_SIZE != BULLET_SUBKIND_POISON) {
        return 0;
    }
    askFight("P2EPOISONTIME");
    g_beMessenger->appendString(effectKey);
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

int BLTgetSleepTime(void) {
    if (g_mdlBulletKind / BULLET_KIND_GROUP_SIZE != BULLET_KIND_TECHNIQUE_GROUP) {
        return 0;
    }
    if (g_mdlBulletKind % BULLET_KIND_GROUP_SIZE != BULLET_SUBKIND_SLEEP) {
        return 0;
    }
    askFight("P2ESLEEPTIME");
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

int BLTgetBindTime(void) {
    if (g_mdlBulletKind / BULLET_KIND_GROUP_SIZE != BULLET_KIND_TECHNIQUE_GROUP) {
        return 0;
    }
    if (g_mdlBulletKind % BULLET_KIND_GROUP_SIZE != BULLET_SUBKIND_BIND) {
        return 0;
    }
    askFight("P2EBINDTIME");
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

int BLTgetAttackDownTime(const char *effectKey) {
    if (g_mdlBulletKind / BULLET_KIND_GROUP_SIZE != BULLET_KIND_TECHNIQUE_GROUP) {
        return 0;
    }
    if (g_mdlBulletKind % BULLET_KIND_GROUP_SIZE != BULLET_SUBKIND_ATTACK_DOWN) {
        return 0;
    }
    askFight("P2EATKDWNTIME");
    g_beMessenger->appendString(effectKey);
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

int BLTgetPowerDownTime(const char *effectKey) {
    if (g_mdlBulletKind / BULLET_KIND_GROUP_SIZE != BULLET_KIND_TECHNIQUE_GROUP) {
        return 0;
    }
    if (g_mdlBulletKind % BULLET_KIND_GROUP_SIZE != BULLET_SUBKIND_POWER_DOWN) {
        return 0;
    }
    askFight("P2EPOWDWNTIME");
    g_beMessenger->appendString(effectKey);
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

void BLTcalcSkillUp(bool landed, bool isCritical) {
    askFight("P2ESKILLUP");
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    g_beMessenger->appendInt(landed);
    g_beMessenger->appendInt(isCritical);
    g_beMessenger->dispatchSelected("FIGHTCALC");
}

int BLTcalcEXPUp(void) {
    askFight("P2EEXPUP");
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlRecNo);
    return fightAnswer();
}

/* Whether the bullet of an enemy that has just touched a player hits him (the enemy's side of BLTisHitCheck). */
bool BLPisHitCheck(void) {
    askFight("E2PISHITCHECK");
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_hitterRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    g_beMessenger->dispatchSelected("FIGHTCALC");
    return g_beMessenger->getBool(0);
}

/* E2PDAMAGE, the enemy-to-player counterpart of BLTgetDamageValue: the hitter's base work goes
 * with it, and the reply is cached the same way. */
int BLPgetDamageValue(void) {
    igObject *baseWork = enemyWork(g_hitterInfoName, g_bltShootRamNo);
    askFight("E2PDAMAGE");
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_hitterRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    g_beMessenger->appendObject(baseWork);
    g_beMessenger->dispatchSelected("FIGHTCALC");
    g_damageResult = g_beMessenger->getInt(0);
    g_attackZokusei = g_beMessenger->getInt(1);
    g_damageFlag = g_beMessenger->getInt(2);
    return g_damageResult;
}

/* ZOKUSEI: "attribute". Asks FIGHTCALC for the attack's attribute and returns its name. */
const char *BLPgetAttackZokusei(void) {
    askFight("GETPATKZOKUSEI");
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    g_beMessenger->dispatchSelected("FIGHTCALC");
    g_attackZokusei = g_beMessenger->getInt(0);
    return BLTgetAttributeStr();
}

/* E2PDAMAGERANK. The reply's rank is raised from 0 to 1 when the cached rank flag from the last
 * E2PDAMAGE is 1. The two integers are the script's arguments, appended unchanged. */
int BLPgetDamageRank(int hpLeft, int damage) {
    askFight("E2PDAMAGERANK");
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    g_beMessenger->appendInt(hpLeft);
    g_beMessenger->appendInt(damage);
    g_beMessenger->appendObject(g_mdlEntity);
    g_beMessenger->dispatchSelected("FIGHTCALC");
    int rank = g_beMessenger->getInt(0);
    if (rank == 0 && g_damageFlag == 1) {
        rank++;
    }
    return rank;
}

/* How long a player is stunned by the hit: FIGHTCALC's E2PSTUNTIME. */
int BLPgetStunTime(int damage, int hitKind) {
    igObject *baseWork = enemyWork(g_hitterInfoName, g_bltShootRamNo);
    askFight("E2PSTUNTIME");
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_hitterRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    g_beMessenger->appendInt(damage);
    g_beMessenger->appendInt(hitKind);
    g_beMessenger->appendObject(baseWork);
    return fightAnswer();
}

int BLPgetPoisonTime(const char *effectKey) {
    askFight("E2PPOISONTIME");
    g_beMessenger->appendString(effectKey);
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

int BLPgetSleepTime(void) {
    askFight("E2PSLEEPTIME");
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_hitterRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

int BLPgetBindTime(void) {
    askFight("E2PBINDTIME");
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_hitterRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

int BLPgetAttackDownTime(const char *effectKey) {
    askFight("E2PATKDWNTIME");
    g_beMessenger->appendString(effectKey);
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_hitterRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

int BLPgetPowerDownTime(const char *effectKey) {
    askFight("E2PPOWDWNTIME");
    g_beMessenger->appendString(effectKey);
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_hitterRecNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

/* Called when a technique for the party, a bullet in the game's eyes, hits a player. If he cast it himself it is carried out, for him
 * and, if it is one for all, for the players near him; the answer is then 1. KOUKA: "effect". */
int BLPcalcKoukaMagic(void) {
    askFight("P2PKOUKAMAGIC");
    g_beMessenger->appendInt(g_mdlRamNo);
    g_beMessenger->appendInt(g_bltShootRamNo);
    g_beMessenger->appendInt(g_mdlBulletKind);
    return fightAnswer();
}

void LISsetDifficultMax(int maxDifficulty) {
    g_beMessenger->selectReceivers("LOADINTF2", 0, 0);
    g_beMessenger->appendInt(maxDifficulty);
    g_beMessenger->dispatchSelected("SETDIFFICULTMAX");
}
