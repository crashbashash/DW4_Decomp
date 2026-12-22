#ifndef DW4_GAME_BEGENERATER_H
#define DW4_GAME_BEGENERATER_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Makes the enemies of a stage appear, wave by wave, and drops their loot when they are beaten. 40 bytes. */
class beGenerater : public beBaseInfoManager {
public:
    enum MsgAction { START, STOP, STOPREVERS, RESET, RESTART, PERFECTDROP, ONFREEZE, OFFREEZE };
    beLua *_luaManager;                            /* +32 */
    bool _isPerfectDrop;                           /* +36 */
    char _pad37[3];
    IG_OBJECT_DEFINE(beGenerater)
    static igMetaField *k_luaManager;
    static igMetaField *k_isPerfectDrop;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessageText(beBaseInfoRam *ram, const char *message);
    int spawnEnemies(beBaseInfoRam *ram, int count);
private:
    void dropItemsForDead(beBaseInfoRam *ram, bool lastWave);
public:
    static igMetaEnum *getMsgActionMetaEnum();
private:
    static igMetaEnum *MsgAction_Meta;
};
}
}

#endif
