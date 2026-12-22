#ifndef DW4_GAME_NDMW_BENDMWSAVECTRL_H
#define DW4_GAME_NDMW_BENDMWSAVECTRL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/bePadManager.h"

namespace Gap {
namespace Bec {
/* Runs the save screens of all players, then sends the game on. 36 bytes. */
class beNDMWSaveCtrl : public beBaseInfoManager {
public:
    enum Message { GENERATE, GENERATE_PS, CLOSE_WIN, GETCOMMON };
    igSmartPointer<bePadManager> _padManager;      /* +32 */
    IG_OBJECT_DEFINE(beNDMWSaveCtrl)
    static igMetaField *k_padManager;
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
