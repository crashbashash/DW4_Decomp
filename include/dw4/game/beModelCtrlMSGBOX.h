#ifndef DW4_GAME_BEMODELCTRLMSGBOX_H
#define DW4_GAME_BEMODELCTRLMSGBOX_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence that does nothing in this version. 12 bytes. */
class beModelCtrlMSGBOX : public igNamedObject {
public:
    IG_OBJECT_DEFINE(beModelCtrlMSGBOX)
};
}
}

#endif
