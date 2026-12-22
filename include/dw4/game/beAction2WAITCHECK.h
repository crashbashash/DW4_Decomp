#ifndef DW4_GAME_BEACTION2WAITCHECK_H
#define DW4_GAME_BEACTION2WAITCHECK_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Step of an action: waits for a time, for the animation or for the joints before the next step. 16 bytes. */
class beAction2WAITCHECK : public igNamedObject {
public:
    float _waitTime;                               /* +12 */
    IG_OBJECT_DEFINE(beAction2WAITCHECK)
private:
    static igMetaField *k_waitTime;
};
}
}

#endif
