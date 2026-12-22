#ifndef DW4_GAME_BEWEAPONSEQDATA_H
#define DW4_GAME_BEWEAPONSEQDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* A sequence of the figure that starts at another label while this weapon is held. 16 bytes. */
class beWeaponSeqData : public igNamedObject {
public:
    igStringRef _label;                            /* +12 */
    IG_OBJECT_DEFINE(beWeaponSeqData)
private:
    static igMetaField *k_label;
};
}
}

#endif
