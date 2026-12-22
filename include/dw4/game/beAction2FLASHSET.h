#ifndef DW4_GAME_BEACTION2FLASHSET_H
#define DW4_GAME_BEACTION2FLASHSET_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Step of an action: the model flashes for four frames. 12 bytes. */
class beAction2FLASHSET : public igNamedObject {
public:
    IG_OBJECT_DEFINE(beAction2FLASHSET)
};
}
}

#endif
