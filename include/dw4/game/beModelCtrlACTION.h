#ifndef DW4_GAME_BEMODELCTRLACTION_H
#define DW4_GAME_BEMODELCTRLACTION_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: plays an action. 12 bytes. */
class beModelCtrlACTION : public igNamedObject {
public:
    IG_OBJECT_DEFINE(beModelCtrlACTION)
};
}
}

#endif
