#ifndef DW4_GAME_BEMODELCTRLWCHECK_H
#define DW4_GAME_BEMODELCTRLWCHECK_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: waits until a movement, a turn or the action is over. 12 bytes. */
class beModelCtrlWCHECK : public igNamedObject {
public:
    IG_OBJECT_DEFINE(beModelCtrlWCHECK)
};
}
}

#endif
