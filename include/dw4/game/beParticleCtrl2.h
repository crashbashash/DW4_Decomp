#ifndef DW4_GAME_BEPARTICLECTRL2_H
#define DW4_GAME_BEPARTICLECTRL2_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Plays particle effects: puts each at a model's node, lets it follow the node, and ends it when its time is up.
 * 32 bytes. */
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
