#ifndef DW4_GAME_BETIMERDATA_H
#define DW4_GAME_BETIMERDATA_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* One timer: its time, what resets it and the script to run. 32 bytes. */
class beTimerData : public igObject {
public:
    long long _startTime;                          /* +8 */
    igStringRef _resetCondition;                   /* +16 */
    igStringRef _callLuaFile;                      /* +20 */
    long long _downTimer;                          /* +24 */
    IG_OBJECT_DEFINE(beTimerData)
private:
    static igMetaField *k_startTime;
public:
    static igMetaField *k_resetCondition;
    static igMetaField *k_callLuaFile;
    static igMetaField *k_downTimer;
};
}
}

#endif
