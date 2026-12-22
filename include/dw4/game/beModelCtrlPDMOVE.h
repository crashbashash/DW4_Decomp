#ifndef DW4_GAME_BEMODELCTRLPDMOVE_H
#define DW4_GAME_BEMODELCTRLPDMOVE_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: how fast the model gets to walk and how fast it stops. 20 bytes. */
class beModelCtrlPDMOVE : public igNamedObject {
public:
    float _value;                                  /* +12 */
    float _frame;                                  /* +16 */
    IG_OBJECT_DEFINE(beModelCtrlPDMOVE)
private:
    static igMetaField *k_value;
public:
    static igMetaField *k_frame;
};
}
}

#endif
