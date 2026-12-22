#ifndef DW4_GAME_BEMODELCTRLMOVEOBJECT_H
#define DW4_GAME_BEMODELCTRLMOVEOBJECT_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* One movement of a model along an axis or around itself, which speeds up, keeps going or slows down. 44 bytes. */
class beModelCtrlMoveObject : public igObject {
public:
    bool _isRun;                                   /* +8 */
    char _pad9[3];
    float _endTime;                                /* +12 */
    int _mode;                                     /* +16 */
    float _value;                                  /* +20 */
    float _acc;                                    /* +24 */
    float _speed;                                  /* +28 */
    bool _isSeqStop;                               /* +32 */
    char _pad33[3];
    float _stopValue;                              /* +36 */
    float _stopFrame;                              /* +40 */
    IG_OBJECT_DEFINE(beModelCtrlMoveObject)
private:
    static igMetaField *k_isRun;
public:
    static igMetaField *k_endTime;
    static igMetaField *k_mode;
    static igMetaField *k_value;
    static igMetaField *k_acc;
    static igMetaField *k_speed;
    static igMetaField *k_isSeqStop;
    static igMetaField *k_stopValue;
    static igMetaField *k_stopFrame;
    void start(int mode, float value, float frames, float endTime);
    void stop();
    float step(float frames);
};
}
}

#endif
