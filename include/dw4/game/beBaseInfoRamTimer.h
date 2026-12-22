#ifndef DW4_GAME_BEBASEINFORAMTIMER_H
#define DW4_GAME_BEBASEINFORAMTIMER_H

#include "dw4/game/beBaseInfoData.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A named timer of one copy, which can run slower or stand still. 64 bytes. */
class beBaseInfoRamTimer : public beBaseInfoData {
public:
    float _timeScale;                              /* +16 */
    char _pad20[4];
    long long _timeBias;                           /* +24 */
    long long _endTime;                            /* +32 */
    long long _svWorldTime;                        /* +40 */
    long long _svBeforTime;                        /* +48 */
    float _keikaFrame;                             /* +56 */
    char _pad60[4];
    IG_OBJECT_DEFINE(beBaseInfoRamTimer)
    static igMetaField *k_timeScale;
    static igMetaField *k_timeBias;
    static igMetaField *k_endTime;
    static igMetaField *k_svWorldTime;
    static igMetaField *k_svBeforTime;
    static igMetaField *k_keikaFrame;
    inline void setAnimationTime(long long newLocalTime, long long currentAbsoluteTime) {
        float currentTimeFloat = (float)(unsigned int)(currentAbsoluteTime >> 18);
        currentTimeFloat *= _timeScale;
        long long currentTimeLong = (long long)currentTimeFloat;
        currentTimeLong <<= 18;
        _timeBias = newLocalTime - currentTimeLong;
    }
};
}
}

#endif
