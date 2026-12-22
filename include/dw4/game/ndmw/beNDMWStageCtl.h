#ifndef DW4_GAME_NDMW_BENDMWSTAGECTL_H
#define DW4_GAME_NDMW_BENDMWSTAGECTL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Changes the stage at a script's word, switches the controllers off and on, and resets the game at Select and
 * Start. 40 bytes. */
class beNDMWStageCtl : public beBaseInfoManager {
public:
    enum Message { NEXTSTAGE, PADINPUT, ISRESETSTART };
    long long _resetTrgTime;                       /* +32 */
    IG_OBJECT_DEFINE(beNDMWStageCtl)
    static igMetaField *k_resetTrgTime;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
