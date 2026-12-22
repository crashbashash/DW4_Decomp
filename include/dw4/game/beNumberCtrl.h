#ifndef DW4_GAME_BENUMBERCTRL_H
#define DW4_GAME_BENUMBERCTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Shows numbers of the display, such as HP, MP and level, and counts them up or down to their value. 32 bytes. */
class beNumberCtrl : public beBaseInfoManager {
public:
    enum Message { GETVALUE, SETVALUE, SETVALUEDIRECT, ADDVALUE };
    IG_OBJECT_DEFINE(beNumberCtrl)
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
private:
    int calcChangeNum(int difference);
    void displayNumber(beNumberCtrlInfoRam *ram, int number, int reserved);
public:
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
