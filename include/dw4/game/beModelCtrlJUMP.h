#ifndef DW4_GAME_BEMODELCTRLJUMP_H
#define DW4_GAME_BEMODELCTRLJUMP_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: goes over to another sequence. 12 bytes. */
class beModelCtrlJUMP : public igNamedObject {
public:
    IG_OBJECT_DEFINE(beModelCtrlJUMP)
};
}
}

#endif
