#ifndef DW4_GAME_BEACTION2JOINTSET_H
#define DW4_GAME_BEACTION2JOINTSET_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* Step of an action: runs the joints' own movement between two times. 24 bytes. */
class beAction2JOINTSET : public igNamedObject {
public:
    float _startTime;                              /* +12 */
    float _endTime;                                /* +16 */
    igStringRef _loopMode;                         /* +20 */
    IG_OBJECT_DEFINE(beAction2JOINTSET)
private:
    static igMetaField *k_startTime;
public:
    static igMetaField *k_endTime;
    static igMetaField *k_loopMode;
};
}
}

#endif
