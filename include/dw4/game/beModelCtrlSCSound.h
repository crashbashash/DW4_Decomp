#ifndef DW4_GAME_BEMODELCTRLSCSOUND_H
#define DW4_GAME_BEMODELCTRLSCSOUND_H

#include "dw4/game/beModelCtrlSubComBase.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* A sound that belongs to a sequence. 32 bytes. */
class beModelCtrlSCSound : public beModelCtrlSubComBase {
public:
    igStringRef _sndName;                          /* +20 */
    long long _sndHandle;                          /* +24 */
    IG_OBJECT_DEFINE(beModelCtrlSCSound)
    static igMetaField *k_sndName;
    static igMetaField *k_sndHandle;
    virtual bool start(beBaseInfoRam *ram, int frames);
    virtual void stop(beBaseInfoRam *ram);
    inline void setSndName(const char *sndNameParam) { _sndName = sndNameParam; }
};
}
}

#endif
