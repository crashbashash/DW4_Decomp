#ifndef DW4_GAME_BESEDATA_H
#define DW4_GAME_BESEDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

namespace Gap {
namespace Bec {
/* One sound that belongs to an action, and after how many frames it comes. 20 bytes. */
class beSeData : public igNamedObject {
public:
    igStringRef _sound;                            /* +12 */
    short _delay;                                  /* +16 */
    char _pad18[2];
    IG_OBJECT_DEFINE(beSeData)
private:
    static igMetaField *k_sound;
public:
    static igMetaField *k_delay;
};
}
}

#endif
