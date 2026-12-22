#ifndef DW4_GAME_BEMODELCTRLLUACALL_H
#define DW4_GAME_BEMODELCTRLLUACALL_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: runs a script now, or keeps it for when the model hits something, a wall or the floor.
 * 16 bytes. */
class beModelCtrlLUACALL : public igNamedObject {
public:
    igStringRef _modeName;                         /* +12 */
    IG_OBJECT_DEFINE(beModelCtrlLUACALL)
private:
    static igMetaField *k_modeName;
};
}
}

#endif
