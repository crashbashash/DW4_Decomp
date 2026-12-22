#ifndef DW4_GAME_BEMODELCTRLCTRL_H
#define DW4_GAME_BEMODELCTRLCTRL_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: whether pad or AI may walk the model from here on, and whether it can fall. 12 bytes. */
class beModelCtrlCTRL : public igNamedObject {
public:
    IG_OBJECT_DEFINE(beModelCtrlCTRL)
};
}
}

#endif
