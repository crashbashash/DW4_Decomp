#ifndef DW4_GAME_BECRIAUDIO_H
#define DW4_GAME_BECRIAUDIO_H

#include "dw4/core/igObject.h"
#include "dw4/audio/igAdxAudio.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beCriSndf.h"
#include "dw4/game/soundTypes.h"

namespace Gap {
namespace Bec {
/* 24 bytes */
class beCriAudio : public igObject {
public:
    igSmartPointer<igAdxAudio> _adxt;              /* +8 */
    igSmartPointer<beCriSndf> _sndf;               /* +12 */
    CriAudioType _audioType;                       /* +16 */
    int _errVolume;                                /* +20 */
    IG_OBJECT_DEFINE(beCriAudio)
    static igMetaField *k_adxt;
    static igMetaField *k_sndf;
    static igMetaField *k_audioType;
    static igMetaField *k_errVolume;
    bool setup(int channels);
    void shutdown();
    bool playFile(const char *name);
    int playMemory(void *data, int size);
    bool playSfp(int requestId, long long sequence);
    void stop();
    void setVolume(int volume);
    int getStatus();
    void pause(bool pause);
    int isPaused();
    void suspend();
    void resume();
private:
    void reportError(int code, char *where);
};
}
}

#endif
