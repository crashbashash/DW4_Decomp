#ifndef DW4_GAME_BESECTL_H
#define DW4_GAME_BESECTL_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Adds sounds to actions: when a figure begins an action, it starts the sounds that belong to it. 36 bytes. */
class beSeCtl : public beBaseInfoManager {
public:
    beSound *_sndMng;                              /* +32 */
    IG_OBJECT_DEFINE(beSeCtl)
    static igMetaField *k_sndMng;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
};
}
}

#endif
