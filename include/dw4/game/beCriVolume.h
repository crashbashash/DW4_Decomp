#ifndef DW4_GAME_BECRIVOLUME_H
#define DW4_GAME_BECRIVOLUME_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* A volume on its way from one value to another. 32 bytes. */
class beCriVolume : public igObject {
public:
    /* _isExec: whether a fade runs. Nothing uses UP and DOWN. The names are the original's, from the GameCube program. */
    enum CtlMode { STAY, UP, DOWN, FLEXIBLE };
    int _isExec;                                   /* +8 */
    int _max;                                      /* +12 */
    float _current;                                /* +16 */
    float _sta;                                    /* +20 */
    float _end;                                    /* +24 */
    float _unit;                                   /* +28 */
    IG_OBJECT_DEFINE(beCriVolume)
private:
    static igMetaField *k_isExec;
public:
    static igMetaField *k_max;
    static igMetaField *k_current;
    static igMetaField *k_sta;
    static igMetaField *k_end;
    static igMetaField *k_unit;
private:
    float stepFade();
public:
    int startFade(int baseVolume, float from, float to, float frames);
    int stepAdxLevel(int baseVolume);
    int stepSndfLevel(int baseVolume);
};
}
}

#endif
