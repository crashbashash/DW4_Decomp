#ifndef DW4_GAME_BEMODELCTRLLABEL_H
#define DW4_GAME_BEMODELCTRLLABEL_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: marks a place where it can start or has to stop. 12 bytes. */
class beModelCtrlLABEL : public igNamedObject {
public:
    IG_OBJECT_DEFINE(beModelCtrlLABEL)
};
}
}

#endif
