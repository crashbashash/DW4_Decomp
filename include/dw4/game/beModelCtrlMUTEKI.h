#ifndef DW4_GAME_BEMODELCTRLMUTEKI_H
#define DW4_GAME_BEMODELCTRLMUTEKI_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"

namespace Gap {
namespace Bec {
/* Command of a sequence: makes the model invulnerable for some frames, or switches its wall and floor tests.
 * 16 bytes. */
class beModelCtrlMUTEKI : public igNamedObject {
public:
    float _frame;                                  /* +12 */
    IG_OBJECT_DEFINE(beModelCtrlMUTEKI)
private:
    static igMetaField *k_frame;
};
}
}

#endif
