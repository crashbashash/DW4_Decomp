#ifndef DW4_GAME_BEMODELCTRLMOVEEX_H
#define DW4_GAME_BEMODELCTRLMOVEEX_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: a movement or turn spelled out, with its axis, side, speed and time. 36 bytes. */
class beModelCtrlMOVEEX : public igNamedObject {
public:
    float _value;                                  /* +12 */
    float _frame;                                  /* +16 */
    float _playTime;                               /* +20 */
    bool _isSeqStop;                               /* +24 */
    char _pad25[3];
    float _stopValue;                              /* +28 */
    float _stopFrame;                              /* +32 */
    IG_OBJECT_DEFINE(beModelCtrlMOVEEX)
private:
    static igMetaField *k_value;
public:
    static igMetaField *k_frame;
    static igMetaField *k_playTime;
    static igMetaField *k_isSeqStop;
    static igMetaField *k_stopValue;
    static igMetaField *k_stopFrame;
};
}
}

#endif
