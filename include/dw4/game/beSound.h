#ifndef DW4_GAME_BESOUND_H
#define DW4_GAME_BESOUND_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/game/beCri.h"
#include "dw4/game/bePlaySEList.h"

namespace Gap {
namespace Bec {
/* Plays the sounds that scripts and models ask for by name: music, ambience and effects. 44 bytes. */
class beSound : public beBaseInfoManager {
public:
    /* beSoundData::_type and beCriHandle::_type: what a cue is, and which cues beCri::stopGroup stops (ONESHOT and LOOP stop
     * both). Only LOOP falls silent while the game is frozen. The names are the original's, from the GameCube program. */
    enum Type { TYPENONE, BGM, ENV, ONESHOT, LOOP, ALL };
    enum Message { MODENONE, STOP, PLAY, PLAYatPAUSE, PAUSEOFF, VOLUMECTL, BGMSTOP, ENVSTOP, SESTOP, GETWORDLIST, VOLUMECTL2, FXCTL, ISREADY, ISBGMREADY, ISENVREADY, ISALLREADY, GETCURRENTBGM, SNDFVOLUME, OFFREEZE, ONFREEZE, MAKEBINLIST, ISDONETRANS, FREESFPDATA };
    igSmartPointer<beCri> _cri;                    /* +32 */
    igStringRef _currentBGM;                       /* +36 */
    igSmartPointer<bePlaySEList> _playSEs;         /* +40 */
    IG_OBJECT_DEFINE(beSound)
    static igMetaField *k_cri;
    static igMetaField *k_currentBGM;
    static igMetaField *k_playSEs;
    virtual void onAddRam(beBaseInfoRam *ram);
    virtual igMetaObject *getInfoMeta();
    virtual void updateRam(beBaseInfoRam *ram);
    virtual void prepare();
    virtual bool onMessage(beBaseInfoRam *ram, beMessengerWork *work);
private:
    int findData(beBaseInfoRam *ram, const char *name);
public:
    static igMetaEnum *getMessageMetaEnum();
private:
    static igMetaEnum *Message_Meta;
};
}
}

#endif
