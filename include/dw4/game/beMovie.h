#ifndef DW4_GAME_BEMOVIE_H
#define DW4_GAME_BEMOVIE_H

#include "dw4/game/beBaseInfoManager.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/movie/igMovieManager.h"

namespace Gap {
namespace Bec {
/* Plays the movies of a stage and lets Start or cross end them. 40 bytes. */
class beMovie : public beBaseInfoManager {
public:
    enum Message { STOP, PLAY, PAUSE, ISPLAY };
    igSmartPointer<igMovieManager> _movie;         /* +32 */
    igStringRef _playingName;                      /* +36 */
    IG_OBJECT_DEFINE(beMovie)
    static igMetaField *k_movie;
    static igMetaField *k_playingName;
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
