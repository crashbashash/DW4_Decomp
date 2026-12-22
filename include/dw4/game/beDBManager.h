#ifndef DW4_GAME_BEDBMANAGER_H
#define DW4_GAME_BEDBMANAGER_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Hands out the databases by name (weapons, enemies, techniques and so on). 32 bytes. */
class beDBManager : public beBaseInfoManager {
public:
    enum MsgAction { GETDATABASE };
    IG_OBJECT_DEFINE(beDBManager)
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
