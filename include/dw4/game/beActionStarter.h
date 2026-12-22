#ifndef DW4_GAME_BEACTIONSTARTER_H
#define DW4_GAME_BEACTIONSTARTER_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Adds effects to actions: when a figure begins an action, it tells the figure's model which effects to start with
 * it. 32 bytes. */
class beActionStarter : public beBaseInfoManager {
public:
    IG_OBJECT_DEFINE(beActionStarter)
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
};
}
}

#endif
