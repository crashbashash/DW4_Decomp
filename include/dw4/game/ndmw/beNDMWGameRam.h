#ifndef DW4_GAME_NDMW_BENDMWGAMERAM_H
#define DW4_GAME_NDMW_BENDMWGAMERAM_H

#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/beMessenger.h"
#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beDataBase.h"
#include "dw4/game/beDataObjList.h"
#include "dw4/game/beDataObjListList.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/game/ndmw/playerLists.h"

class igVec3f;
namespace Gap {
namespace Bec {
/* Has the players' characters and the state of the story, and does the arithmetic of the fight. 76 bytes. */
class beNDMWGameRam : public beBaseInfoManager {
public:
    enum FightCom { E2PISHITCHECK, P2EISHITCHECK, P2EISCRITICAL, E2PDAMAGE, E2PDAMAGERANK, P2EDAMAGE, P2EEXPUP, E2PSTUNTIME, E2PPOISONTIME, E2PSLEEPTIME, E2PBINDTIME, E2PATKDWNTIME, E2PPOWDWNTIME, P2ESKILLUP, P2ESTUNTIME, P2EPOISONTIME, P2ESLEEPTIME, P2EBINDTIME, P2EATKDWNTIME, P2EPOWDWNTIME, P2PKOUKAMAGIC, GETPATKZOKUSEI };
    enum Message { GETCOMMON, GETPLAYER, GETPLAYER1, GETPLAYER2, GETPLAYER3, GETPLAYER4, GAMEDATAINIT, GAMESTART, GAMEREMOVE, ADDHP, ADDMP, RECALCPLAYER, BASE2CURRENT, CURRENT2BASE, WEAPONEQUIPCHECK, WEAPONEQUIPSTRONG, DEADRESTART, CTRLITEM, FIGHTCALC, DISPFIGHTDATA, BKCHIPBITEXP, CTRLPLAYER };
    igSmartPointer<beDataBase> _dBShinka;          /* +32 */
    igSmartPointer<beDataBase> _dBPcTech;          /* +36 */
    igSmartPointer<beDataBase> _dBWeapon;          /* +40 */
    igSmartPointer<beDataBase> _dBArmor1;          /* +44 */
    igSmartPointer<beDataBase> _dBArmor2;          /* +48 */
    igSmartPointer<beDataBase> _dBAbChip;          /* +52 */
    igSmartPointer<beDataBase> _dBEnemy;           /* +56 */
    igSmartPointer<beDataBase> _dBEneatk;          /* +60 */
    igSmartPointer<beDataObjList> _commonDataList; /* +64 */
    igSmartPointer<beDataObjListList> _playerDataListList; /* +68 */
    bool _isDispFightData;                         /* +72 */
    char _pad73[3];
    IG_OBJECT_DEFINE(beNDMWGameRam)
    static igMetaField *k_dBShinka;
    static igMetaField *k_dBPcTech;
    static igMetaField *k_dBWeapon;
    static igMetaField *k_dBArmor1;
    static igMetaField *k_dBArmor2;
    static igMetaField *k_dBAbChip;
    static igMetaField *k_dBEnemy;
    static igMetaField *k_dBEneatk;
    static igMetaField *k_commonDataList;
    static igMetaField *k_playerDataListList;
    static igMetaField *k_isDispFightData;
    static igMetaEnum *getFightComMetaEnum();
private:
    static igMetaEnum *FightCom_Meta;
public:
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
public:
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    inline virtual igMetaObject *getInfoMeta() { return 0; }
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    inline beDataBase *getDBShinka();
    inline beDataBase *getDBPcTech();
    inline beDataBase *getDBEnemy();
    inline beDataBase *getDBEneatk();
    bool changeHp(int playerNo, int delta, int absolute);
    void changeMp(int playerNo, int delta);
    int calcMaxPoints(int playerNo, int species, bool isHp);
    int calcAttribute(int playerNo, int species, Attribute attribute);
private:
    void buildDataList(beDataObjList *list, const struct DataLayoutEntry *layout);
public:
    void resetPlayer(int playerNo);
    int findSpecies(const char *modelName);
    void selectSpecies(int playerNo, int species);
    void storeSpecies(int playerNo);
    void giveInitialWeapons(int playerNo);
    void equipWeapon(int playerNo, bool strongest);
    bool hasUsableWeapon(int playerNo, int species);
    void joinPlayer(int playerNo, const char *modelName);
    void joinPlayerWithName(int playerNo, const char *modelName, igStringRef name);
    void joinPlayerWithUnicodeName(int playerNo, const char *modelName, igSmartPointer<igObject> name);
    void leavePlayer(int playerNo);
    void addPowerSocketBonus(beDataObjList *player, int *total, const char *name, bool withRevision);
    void addPowerPocketBonus(beDataObjList *player, int *total, const char *name);
    void addMainSlotBonus(beDataObjList *player, int *total, const char *name, bool withRevision);
    void addMainPocketBonus(beDataObjList *player, int *total, const char *name);
    void addSubSlotBonus(beDataObjList *player, int *total, const char *name, bool withAbility);
    void recomputeStats(int playerNo, bool withEquipment);
    void findTechniqueRow(beDataObjList *player, int baseNo, int *row);
    igSmartPointer<igIntList> collectNearbyNonzeroHp(const char *group, int excluded, const igVec3f *center);
};
}
}

extern "C" {
void beNDMWGameRam_igObjectList_Remove(void *list, int index);
}

/* The techniques a player casts on the party, by base number; the rows after it are the higher ranks. P2PKOUKAMAGIC takes
 * them; -TECHNIQUE_RAISE raises without a technique, at its lowest rank. */
enum PartyTechnique {
    TECHNIQUE_HEAL = 40,
    TECHNIQUE_HEAL_ALL = 45,
    TECHNIQUE_RAISE = 50,
    TECHNIQUE_CURE = 55,
    TECHNIQUE_CURE_ALL = 60,
    TECHNIQUE_SPEED_UP = 65,
    TECHNIQUE_REFRACT = 75,
    TECHNIQUE_POWER_UP = 80
};

/* The database tables, asked for the first time they are needed. */
namespace Gap {
namespace Bec {

inline beDataBase *beNDMWGameRam::getDBShinka()
{
    if (_dBShinka == 0) {
        _messenger->sendNamed("DATABASE", "shinka", 0, "GETDATABASE");
        _dBShinka = (beDataBase *)_messenger->getObject(0);
    }
    return _dBShinka;
}

inline beDataBase *beNDMWGameRam::getDBPcTech()
{
    if (_dBPcTech == 0) {
        _messenger->sendNamed("DATABASE", "pcTech", 0, "GETDATABASE");
        _dBPcTech = (beDataBase *)_messenger->getObject(0);
    }
    return _dBPcTech;
}

inline beDataBase *beNDMWGameRam::getDBEnemy()
{
    if (_dBEnemy == 0) {
        _messenger->sendNamed("DATABASE", "enemy", 0, "GETDATABASE");
        _dBEnemy = (beDataBase *)_messenger->getObject(0);
    }
    return _dBEnemy;
}

inline beDataBase *beNDMWGameRam::getDBEneatk()
{
    if (_dBEneatk == 0) {
        _messenger->sendNamed("DATABASE", "eneatk", 0, "GETDATABASE");
        _dBEneatk = (beDataBase *)_messenger->getObject(0);
    }
    return _dBEneatk;
}

}
}

#endif
