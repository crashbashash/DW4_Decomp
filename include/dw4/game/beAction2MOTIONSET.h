#ifndef DW4_GAME_BEACTION2MOTIONSET_H
#define DW4_GAME_BEACTION2MOTIONSET_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* Step of an action: plays an animation, blended with the one before. 24 bytes. */
class beAction2MOTIONSET : public igNamedObject {
public:
    igStringRef _hokanMode;                        /* +12 */
    float _hokanTime;                              /* +16 */
    igStringRef _loopMode;                         /* +20 */
    IG_OBJECT_DEFINE(beAction2MOTIONSET)
private:
    static igMetaField *k_hokanMode;
public:
    static igMetaField *k_hokanTime;
    static igMetaField *k_loopMode;
};
}
}

#endif
