#ifndef DW4_GAME_BEPARTICLECTRL2_H
#define DW4_GAME_BEPARTICLECTRL2_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Starts and ends the particle effects of a stage. 32 bytes. */
class beParticleCtrl2 : public beBaseInfoManager {
public:
    enum Message { GENERATE, ISRUN, SQ_ERAS, GETSEQNAMELIST, ONCTRL, OFCTRL, ONFREEZE, OFFREEZE };
    IG_OBJECT_DEFINE(beParticleCtrl2)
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
