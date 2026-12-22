#ifndef DW4_GAME_BEACTIONSTARTERDATA_H
#define DW4_GAME_BEACTIONSTARTERDATA_H

#include "dw4/core/igNamedObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* One effect that belongs to an action: which sequence of the other model, after how many frames and where.
 * 36 bytes. */
class beActionStarterData : public igNamedObject {
public:
    igStringRef _message;                          /* +12 */
    int _delay;                                    /* +16 */
    igVec3f _offset;                               /* +20 */
    bool _isSeqDead;                               /* +32 */
    bool _isPositionLock;                          /* +33 */
    char _pad34[2];
    IG_OBJECT_DEFINE(beActionStarterData)
private:
    static igMetaField *k_message;
public:
    static igMetaField *k_delay;
    static igMetaField *k_offset;
    static igMetaField *k_isSeqDead;
    static igMetaField *k_isPositionLock;
};
}
}

#endif
