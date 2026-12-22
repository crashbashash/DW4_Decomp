#ifndef DW4_GAME_BEHITLANDDELIV_H
#define DW4_GAME_BEHITLANDDELIV_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Keeps moving models out of the walls and on the floor. 32 bytes. */
class beHitLandDeliv : public beBaseInfoManager {
public:
    enum Message { HITWALL, HITWALLFULL, HITFLOORCHECK, HITFLOORADJUST, HITFLOOR };
    IG_OBJECT_DEFINE(beHitLandDeliv)
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessageText(beBaseInfoRam *ram, const char *message);
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
