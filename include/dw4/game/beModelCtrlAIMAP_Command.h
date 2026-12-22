#ifndef DW4_GAME_BEMODELCTRLAIMAP_COMMAND_H
#define DW4_GAME_BEMODELCTRLAIMAP_COMMAND_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: the enemy behaves by another AI map from here on. 12 bytes. */
class beModelCtrlAIMAP : public igNamedObject {
public:
    IG_OBJECT_DEFINE(beModelCtrlAIMAP)
};
}
}

#endif
