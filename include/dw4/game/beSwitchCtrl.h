#ifndef DW4_GAME_BESWITCHCTRL_H
#define DW4_GAME_BESWITCHCTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Shows or hides parts of a stage at the message ALLON or ALLOF. 32 bytes. */
class beSwitchCtrl : public beBaseInfoManager {
public:
    enum MsgAction { ALLON, ALLOF };
    IG_OBJECT_DEFINE(beSwitchCtrl)
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessageText(beBaseInfoRam *ram, const char *message);
    static igMetaEnum *getMsgActionMetaEnum();
private:
    static igMetaEnum *MsgAction_Meta;
};
}
}

#endif
