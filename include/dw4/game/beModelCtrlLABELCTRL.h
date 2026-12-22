#ifndef DW4_GAME_BEMODELCTRLLABELCTRL_H
#define DW4_GAME_BEMODELCTRLLABELCTRL_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: another sequence starts at this label next time. 16 bytes. */
class beModelCtrlLABELCTRL : public igNamedObject {
public:
    igStringRef _seqName;                          /* +12 */
    IG_OBJECT_DEFINE(beModelCtrlLABELCTRL)
private:
    static igMetaField *k_seqName;
};
}
}

#endif
