#ifndef DW4_GAME_BEMODELCTRL_H
#define DW4_GAME_BEMODELCTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Runs everything that moves in a stage or on the screen: walks it, plays its sequences and tests its hits. The
 * base of players, enemies and things. 44 bytes. */
class beModelCtrl : public beBaseInfoManager {
public:
    enum MsgAction { GENERATE, GENERATE_NDSP, REMOVE, GETINFONAME, GETINFONAME_RUN, SETMATRIX, CHKBULLET, SETLABEL, SETEFFECT, SETSOUND, GETMATRIX, GETMATRIX_ALL, GETMATRIX_ACTIVE, GETTRCDATA, GETHP, SETHP, GETRECNO, ACTION1, ONCTRL, OFCTRL, ONFREEZE, OFFREEZE, SETLODHIGH, RESETLODHIGH, MOVETRANS, SETCONVEYOR, SETQUICKSAND, SETSLIPPEDFLOOR, ISRUN, ISSEQNAME, ONHITBULLETBOX, OFHITBULLETBOX, GETSEQNAMELIST };
    beLua *_luaManager;                            /* +32 */
    beTargetObj *_targetObj;                       /* +36 */
    bool _isDebugHitBox;                           /* +40 */
    char _pad41[3];
    IG_ABSTRACT_OBJECT_DEFINE(beModelCtrl)
    static igMetaField *k_luaManager;
    static igMetaField *k_targetObj;
    static igMetaField *k_isDebugHitBox;
    virtual bool appendInfo(igInfo *info);
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessageText(beBaseInfoRam *ram, const char *message);
    virtual bool isKind(const char *kind) = 0;
    virtual void onGenerate(beBaseInfoRam *ram) = 0;
    virtual void registerReceiver(beBaseInfoRam *ram);
    virtual void updateControl(beBaseInfoRam *ram);
    virtual void onWaitCheck(beBaseInfoRam *ram);
    virtual void onControlOff(beBaseInfoRam *ram);
    virtual void onFreeze(beBaseInfoRam *ram);
    virtual void onRemove(beBaseInfoRam *ram);
    virtual void onErase(beBaseInfoRam *ram);
    virtual void onSequenceChange(beBaseInfoRam *ram);
    virtual void onAction1(beBaseInfoRam *ram);
    virtual void onUpdateRam(beBaseInfoRam *ram);
    virtual bool onPreMessage(beBaseInfoRam *ram, const char *message);
    void drawDebugHitBox(igNode *node, igAABox *box, float *color);
    void runCommands(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work);
    void callLua(beBaseInfoRam *ram, const char *function, const char *callName, const char *infoName, int bulletKind, int bulletBoxNo, const char *hitterName, int hitterRamNo, int hitterRecNo);
    void generateFromParent(beBaseInfoRam *ram);
    void generate(beBaseInfoRam *ram);
private:
    void updateMapAI(void *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlInfoDataAIM *aim);
public:
    void updateHomingAI(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlInfoDataAIH *homing);
    bool runCtrl(beModelCtrlInfoWork *work, beModelCtrlCTRL *command);
    void updateKeyCtrl(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work);
    bool runAction(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlACTION *command);
    void checkWallAndFloor(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work);
    bool queryMove(beBaseInfoRam *ram, beModelCtrlInfoWork *work, unsigned int query);
    void applyMoves(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work);
    bool runMove(beBaseInfoRam *ram, beModelCtrlInfoWork *work, igObject *command);
    bool runPdMove(beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlPDMOVE *command);
    void setSeqLabel(beBaseInfoRam *ram, beModelCtrlInfoWork *work, const char *seqName, const char *labelName);
    bool runLabelCtrl(beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlLABELCTRL *command);
    bool runLuaCall(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlLUACALL *command);
    bool runAiMap(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlAIMAP *command);
    bool runMsgBox(beModelCtrlInfo *info, beModelCtrlInfoWork *work, beModelCtrlMSGBOX *command);
    bool runJump(beBaseInfoRam *ram, beModelCtrlJUMP *command);
    bool startWaitCheck(beModelCtrlInfoWork *work, beModelCtrlWCHECK *command);
    void updateWaitCheck(beModelCtrlInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work);
    bool runHitBox(beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlHITBOX *command);
    bool runMuteki(beBaseInfoRam *ram, beModelCtrlInfoWork *work, beModelCtrlMUTEKI *command);
    void updateMuteki(beBaseInfoRam *ram, beModelCtrlInfoWork *work);
    void updateDirection(beBaseInfo *info, beBaseInfoRam *ram, beModelCtrlInfoWork *work, bool force);
    int findSeqLabel(beModelCtrlInfoWork *work);
    void updateBound(beModelCtrlNode2 *node, igAABox *box);
    static igMetaEnum *getMsgActionMetaEnum();
private:
    static igMetaEnum *MsgAction_Meta;
};
}
}

#endif
