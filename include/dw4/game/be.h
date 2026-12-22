#ifndef DW4_GAME_BE_H
#define DW4_GAME_BE_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRefList.h"

namespace Gap {
namespace Bec {
/* What the scripts call as `be:...`: it finds the other managers their functions talk to. 20 bytes. */
class be : public igInfoManager {
public:
    igSmartPointer<igStringRefList> _stringRefList; /* +16 */
    IG_OBJECT_DEFINE(be)
    static igMetaField *k_stringRefList;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
};
}
}

/* What a number that rises from a model shows; the rows of be.cpp's g_floatingNumberStyles. */
enum FloatingNumberStyle {
    FLOATING_NUMBER_DAMAGE,
    FLOATING_NUMBER_EXP,
    FLOATING_NUMBER_HEAL,
    FLOATING_NUMBER_PLAYER_DAMAGE,
    FLOATING_NUMBER_BIT
};

extern "C" {

void FloatingNumber_Spawn(int value, int style); /* a FloatingNumberStyle */
void Lua_sd_OptionalArg(const char *args);
void SYSsetGateStage(const char *stageName, int stageNo);

/* The model the running MDL / BLT / BLP script is about, cached by beModelCtrl before it calls
 * the script, and the hitter of the bullet that struck it. */
extern beBaseInfoRam *g_mdlEntity;
extern int g_mdlRamNo;
extern struct igMatrix44f *g_mdlMatrix;
extern int g_mdlMaxHp;
extern int g_mdlHp;
extern int g_mdlRecNo;
extern const char *g_mdlInfoName;
extern int g_mdlBulletKind;
extern int g_mdlBulletBoxNo;
extern const char *g_hitterInfoName;
extern int g_bltShootRamNo;
extern int g_hitterRecNo;
extern unsigned char g_mdlDmgTurn[4];
extern const char *g_mdlCallName;
extern float *g_mdlWorldPosTarget;
extern int g_txtCallNo;

}

#endif
