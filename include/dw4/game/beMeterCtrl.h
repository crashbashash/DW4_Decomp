#ifndef DW4_GAME_BEMETERCTRL_H
#define DW4_GAME_BEMETERCTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Runs bars and numbers of the display, such as HP and MP, towards their value. 32 bytes. */
class beMeterCtrl : public beBaseInfoManager {
public:
    enum MsgAction { GETVALUE, SETVALUE, ADDVALUE, GETPERCENT, SETPERCENT, ADDPERCENT, SETMAXVALUE, SETMODELHP };
    IG_OBJECT_DEFINE(beMeterCtrl)
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessageText(beBaseInfoRam *ram, const char *message);
private:
    void setupMaxValue(beMeterCtrlOneData *data);
public:
    static igMetaEnum *getMsgActionMetaEnum();
private:
    static igMetaEnum *MsgAction_Meta;
};
}
}

#endif
