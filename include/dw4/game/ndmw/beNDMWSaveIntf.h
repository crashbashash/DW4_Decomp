#ifndef DW4_GAME_NDMW_BENDMWSAVEINTF_H
#define DW4_GAME_NDMW_BENDMWSAVEINTF_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/bePadManager.h"

namespace Gap {
namespace Bec {
/* The save screens of all players: builds a set for each player and runs it. 44 bytes. */
class beNDMWSaveIntf : public beBaseInfoManager {
public:
    enum Message { GENERATE, LINKCOMMON, ISENTRY, ISRDY, ONCTRL, OFFCTRL, SETSELECT_DATA };
    beSystem *_system_;                            /* +32 */
    igSmartPointer<bePadManager> _padManager;      /* +36 */
    int _kindHard;                                 /* +40 */
    IG_OBJECT_DEFINE(beNDMWSaveIntf)
    static igMetaField *k_padManager;
    static igMetaField *k_system;
    static igMetaField *k_kindHard;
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
