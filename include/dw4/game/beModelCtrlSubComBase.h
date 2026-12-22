#ifndef DW4_GAME_BEMODELCTRLSUBCOMBASE_H
#define DW4_GAME_BEMODELCTRLSUBCOMBASE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* The base of a sequence's hit boxes, effects and sounds: each starts at its frame and then runs until it ends.
 * 20 bytes. */
class beModelCtrlSubComBase : public igObject {
public:
    bool _isOneSet;                                /* +8 */
    char _pad9[3];
    float _runFrame;                               /* +12 */
    float _startFrame;                             /* +16 */
    IG_OBJECT_DEFINE(beModelCtrlSubComBase)
private:
    static igMetaField *k_isOneSet;
public:
    static igMetaField *k_runFrame;
    static igMetaField *k_startFrame;
    virtual bool start(beBaseInfoRam *ram, int frames) = 0;
    inline virtual bool update(beBaseInfoRam *ram, int frames) { return true; }
    inline virtual void stop(beBaseInfoRam *ram) {}
    bool advance(beBaseInfoRam *ram);
};
}
}

#endif
