#ifndef DW4_GAME_BELIGHTCTRL_H
#define DW4_GAME_BELIGHTCTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* 32 bytes */
class beLightCtrl : public beBaseInfoManager {
public:
    enum MsgAction { SETCOLOR };
    IG_OBJECT_DEFINE(beLightCtrl)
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
