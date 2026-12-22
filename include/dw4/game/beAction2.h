#ifndef DW4_GAME_BEACTION2_H
#define DW4_GAME_BEACTION2_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Plays the models' actions: animations with their blending, joints that turn, fades and flashes, step by step.
 * 32 bytes. */
class beAction2 : public beBaseInfoManager {
public:
    enum MsgAction { ISCOMEND, ISRUN, GETNAMELIST, GETAPPEARANCELIST, GETBONEMATRIX, ONFREEZE, OFFREEZE };
    IG_OBJECT_DEFINE(beAction2)
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessageText(beBaseInfoRam *ram, const char *message);
private:
    bool startFadeSet(beAction2InfoRam *ram, beAction2FADESET *component);
    bool startFlashSet(beAction2InfoRam *ram, beAction2FLASHSET *component);
    bool startJointSet(beAction2InfoRam *ram, beAction2JOINTSET *component);
    bool startMotionSet(beAction2InfoRam *ram, beAction2MOTIONSET *component);
    bool startWaitCheck(beAction2InfoRam *ram, beAction2WAITCHECK *component);
    void startComponents(beAction2InfoRam *ram);
    void updateFadeSet(beAction2InfoRam *ram);
    void updateFlashSet(beAction2InfoRam *ram);
    void updateJointSet(beAction2InfoRam *ram);
    void updateMotionSet(beAction2InfoRam *ram);
    void updateWaitCheck(beAction2InfoRam *ram);
public:
    static igMetaEnum *getMsgActionMetaEnum();
private:
    static igMetaEnum *MsgAction_Meta;
};
}
}

#endif
