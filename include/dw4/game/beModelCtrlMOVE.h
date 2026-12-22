#ifndef DW4_GAME_BEMODELCTRLMOVE_H
#define DW4_GAME_BEMODELCTRLMOVE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: walks, stops, pushes, jumps or falls. 20 bytes. */
class beModelCtrlMOVE : public igNamedObject {
public:
    float _value;                                  /* +12 */
    float _frame;                                  /* +16 */
    IG_OBJECT_DEFINE(beModelCtrlMOVE)
private:
    static igMetaField *k_value;
public:
    static igMetaField *k_frame;
};
}
}

#endif
